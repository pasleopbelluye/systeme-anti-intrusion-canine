#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>
#include <MyLD2410.h>
#include <Preferences.h>
#include <esp_random.h>
#include <stdarg.h>
#include <string.h>
#include "BlynkCloud.h"
#include "LocalBark.h"
#include "RadarBle.h"

// ESP32 DevKit classique (ESP32-WROOM).
constexpr int PLAYER_RX = 32;  // GPIO ESP32 qui recoit le TX du DFPlayer.
constexpr int PLAYER_TX = 33;  // GPIO ESP32 qui envoie vers le RX du DFPlayer.
constexpr int RADAR_RX = 27;  // GPIO ESP32 relie a TX du HLK-LD2410.
constexpr int RADAR_TX = 26;  // GPIO ESP32 relie a RX du HLK-LD2410.
constexpr uint32_t RADAR_BAUD = 256000;
constexpr uint32_t RADAR_MOVING_CONFIRM_MS = 400;
constexpr uint32_t RADAR_STILL_CONFIRM_MS = 2000;
constexpr uint32_t RADAR_REARM_MS = 3000;
constexpr uint32_t RADAR_STALE_MS = 1500;
constexpr uint32_t SETTINGS_SAVE_DELAY_MS = 2000;
constexpr uint32_t SNAPSHOT_INTERVAL_MS = 150;
constexpr uint32_t PLAYER_RETRY_MS = 5000;
constexpr uint32_t PLAYER_BOOT_MS = 1000;
constexpr uint32_t PLAYER_REPLY_TIMEOUT_MS = 300;
constexpr uint32_t VOLUME_SETTLE_MS = 250;
constexpr uint32_t PLAYER_STATUS_STABLE_MS = 1500;
constexpr uint32_t PLAYER_WARNING_INTERVAL_MS = 30000;
constexpr uint8_t PLAYER_MISSED_PROBE_LIMIT = 2;
constexpr uint8_t PLAYER_VOLUME_RESPONSE = 0x43;
constexpr uint8_t PLAYER_FILE_COUNT_RESPONSE = 0x48;
constexpr uint8_t FIRST_SCENE = 4;
constexpr uint8_t LAST_SCENE = 15;
constexpr uint32_t RADAR_PLAY_RETRY_MS = 1000;
constexpr uint8_t SCENE_LENGTH_SECONDS[] = {36, 42, 48, 54, 40, 56, 44, 53, 45, 58, 55, 69};
constexpr uint32_t SCENE_FINISH_GRACE_MS = 5000;
static_assert(sizeof(SCENE_LENGTH_SECONDS) == LAST_SCENE - FIRST_SCENE + 1);
constexpr int MAX_VOLUME = 30;

enum class RadarTarget { None, Moving, Still };
enum class VolumeSync { Idle, Pending, Settling };

struct Settings {
  uint16_t distanceCm = 250;
  uint8_t volume = 1;
  uint8_t legacyAutomaticTrack = 3;  // Preserve the saved settings layout.
  uint8_t repeatSeconds = 10;
  uint8_t movingThreshold = 45;
  uint8_t stillThreshold = 60;
  uint8_t armed = 1;
};

Settings settings;
Preferences preferences;
bool preferencesAvailable = false;
bool settingsDirty = false;
uint32_t settingsChangedAt = 0;
DFRobotDFPlayerMini player;
MyLD2410 radar(Serial1);
bool playerReady = false;
int lastReportedPlayerState = -1;
int lastReportedVolume = -1;
uint32_t playerStateChangedAt = 0;
uint32_t lastPlayerWarningAt = 0;
char activity[ACTIVITY_CAPACITY]{};
uint8_t playingTrack = 0;
bool automaticPlayback = false;
uint32_t playbackStartedAt = 0;
uint8_t lastAutomaticStart = 0;
uint8_t lastAutomaticFinish = 0;
int16_t sdFileCount = -1;
int playerError = 0;
uint32_t lastPlayerAttemptAt = 0;
uint8_t missedPlayerProbes = 0;
VolumeSync volumeSync = VolumeSync::Idle;
uint32_t volumeSyncAt = 0;
RadarLink radarLink = RadarLink::None;
RadarReading latestRadarReading{};
unsigned long radarFrameCount = 0;
bool radarArmed = true;
bool radarMuted = false;
bool presenceConfirmed = false;
bool presenceCandidate = false;
bool rawTargetDetected = false;
RadarTarget latestTarget = RadarTarget::None;
uint32_t presenceCandidateAt = 0;
uint32_t lastRadarFrameAt = 0;
uint32_t lastPresenceAt = 0;
uint32_t lastRadarPlayAt = 0;
uint32_t lastRadarAttemptAt = 0;
bool presenceReported = false;
uint32_t presenceEvent = 0;
uint32_t presenceEventAt = 0;
uint32_t lastSnapshotAt = 0;

void restoreSettings() {
  preferencesAvailable = preferences.begin("chien-blynk");
  if (!preferencesAvailable || preferences.getBytesLength("settings-v1") != sizeof(Settings)) {
    return;
  }
  Settings saved;
  if (preferences.getBytes("settings-v1", &saved, sizeof(saved)) == sizeof(saved) &&
      saved.distanceCm >= 50 && saved.distanceCm <= 600 && saved.volume <= MAX_VOLUME &&
      saved.repeatSeconds <= 120 &&
      saved.movingThreshold <= 100 && saved.stillThreshold <= 100 && saved.armed <= 1) {
    settings = saved;
  }
}

void markSettingsChanged() {
  settingsDirty = true;
  settingsChangedAt = millis();
}

void logActivity(const char *format, ...) {
  char message[56];
  va_list args;
  va_start(args, format);
  vsnprintf(message, sizeof(message), format, args);
  va_end(args);
  Serial.println(message);

  char line[74];
  const unsigned long seconds = millis() / 1000;
  snprintf(line, sizeof(line), "%02lu:%02lu  %s\n", seconds / 60, seconds % 60, message);
  const size_t lineLength = strlen(line);
  size_t used = strlen(activity);
  while (used + lineLength >= sizeof(activity)) {
    const size_t removed = size_t(strchr(activity, '\n') - activity) + 1;
    used -= removed;
    memmove(activity, activity + removed, used + 1);
  }
  memcpy(activity + used, line, lineLength + 1);
}

bool canReportPlayerWarning() {
  const uint32_t now = millis();
  if (now - lastPlayerWarningAt < PLAYER_WARNING_INTERVAL_MS) return false;
  lastPlayerWarningAt = now;
  return true;
}

void reportPlayerState() {
  if (lastReportedPlayerState == int(playerReady) ||
      millis() - playerStateChangedAt < PLAYER_STATUS_STABLE_MS) return;
  lastReportedPlayerState = int(playerReady);
  logActivity(playerReady ? "DFPlayer pret" : "DFPlayer ou microSD indisponible");
}

void finishPlayback() {
  playingTrack = 0;
  automaticPlayback = false;
}

uint8_t chooseAutomaticTrack() {
  uint8_t candidates[LAST_SCENE - FIRST_SCENE + 1];
  size_t count = 0;
  for (uint8_t track = FIRST_SCENE; track <= LAST_SCENE; ++track) {
    if (track != lastAutomaticStart && track != lastAutomaticFinish) candidates[count++] = track;
  }
  return candidates[esp_random() % count];
}

void stopPlayback() {
  finishPlayback();
  player.stop();
}

void scheduleVolume() {
  volumeSync = VolumeSync::Pending;
  volumeSyncAt = millis();
}

int readPlayerVolume() {
  const int actualVolume = player.readVolume();
  const uint8_t event = player.readType();
  if (event == DFPlayerFeedBack && player.readCommand() == PLAYER_VOLUME_RESPONSE) {
    return actualVolume;
  }
  handlePlayerEvent(event, player.read());
  return -1;
}

void serviceVolume() {
  const uint32_t now = millis();
  if (!playerReady || volumeSync == VolumeSync::Idle || now - volumeSyncAt < VOLUME_SETTLE_MS) return;

  if (volumeSync == VolumeSync::Pending) {
    player.volume(settings.volume);
    volumeSync = VolumeSync::Settling;
    volumeSyncAt = now;
    return;
  }

  volumeSync = VolumeSync::Idle;
  const int actualVolume = readPlayerVolume();
  if (actualVolume == settings.volume) {
    if (actualVolume != lastReportedVolume) logActivity("Volume confirme : %d/30", actualVolume);
    lastReportedVolume = actualVolume;
  } else if (canReportPlayerWarning()) {
    logActivity("Volume DFPlayer non confirme");
  }
}

bool playTrack(uint8_t track, bool automatic) {
  if (!playerReady) {
    if (!automatic) Serial.println("Lecture impossible : DFPlayer ou carte microSD indisponible.");
    return false;
  }
  if (volumeSync != VolumeSync::Idle) {
    if (!automatic) Serial.println("Reglage du volume en cours. Reessaie dans une seconde.");
    return false;
  }
  const int actualVolume = readPlayerVolume();
  if (actualVolume < 0) {
    if (!automatic || canReportPlayerWarning()) logActivity("Lecture bloquee : volume non confirme");
    return false;
  }
  if (actualVolume != settings.volume) {
    scheduleVolume();
    if (!automatic || canReportPlayerWarning()) logActivity("Volume corrige, relance la piste");
    return false;
  }
  if (automatic) {
    lastAutomaticStart = track;
    if (preferencesAvailable) {
      const uint16_t history = (uint16_t(lastAutomaticFinish) << 8) | lastAutomaticStart;
      preferences.putUShort("auto-last", history);
    }
  }
  player.playMp3Folder(track);
  playingTrack = track;
  automaticPlayback = automatic;
  playbackStartedAt = millis();
  playerError = 0;
  if (automatic) logActivity("Scene %02u lancee par le radar", unsigned(track - FIRST_SCENE + 1));
  else logActivity("Piste %u lancee", unsigned(track));
  return true;
}

void setVolume(int requested) {
  const uint8_t newVolume = constrain(requested, 0, MAX_VOLUME);
  if (settings.volume == newVolume) return;
  settings.volume = newVolume;
  if (playerReady) scheduleVolume();
  markSettingsChanged();
  Serial.printf("Volume demande : %u/%d\n", unsigned(newVolume), MAX_VOLUME);
}

void setArmed(bool armed) {
  if (settings.armed == armed) return;
  settings.armed = armed;
  radarArmed = true;
  radarMuted = false;
  if (!armed && automaticPlayback) stopPlayback();
  markSettingsChanged();
  logActivity(armed ? "Radar arme" : "Radar desarme");
}

void updatePresence(RadarTarget target) {
  const uint32_t now = millis();
  if (now - lastRadarFrameAt > 500) {
    presenceCandidate = false;
    presenceConfirmed = false;
  }
  lastRadarFrameAt = now;
  if (target != RadarTarget::None) {
    lastPresenceAt = now;
    if (!presenceCandidate) {
      presenceCandidate = true;
      presenceCandidateAt = now;
      return;
    }
    const uint32_t confirmation = target == RadarTarget::Moving
        ? RADAR_MOVING_CONFIRM_MS : RADAR_STILL_CONFIRM_MS;
    if (now - presenceCandidateAt >= confirmation) presenceConfirmed = true;
    if (settings.armed && presenceConfirmed && !presenceReported) {
      presenceReported = true;
      ++presenceEvent;
      presenceEventAt = now;
      logActivity("Radar : presence confirmee");
    }
    const bool repeatDue = settings.repeatSeconds > 0 &&
                           now - lastRadarPlayAt >= uint32_t(settings.repeatSeconds) * 1000;
    if (settings.armed && presenceConfirmed && (radarArmed || repeatDue) &&
        playerReady && volumeSync == VolumeSync::Idle && !radarMuted && playingTrack == 0 &&
        now - lastRadarAttemptAt >= RADAR_PLAY_RETRY_MS) {
      lastRadarAttemptAt = now;
      if (sdFileCount < LAST_SCENE) {
        if (canReportPlayerWarning()) logActivity("Banque aleatoire absente de la microSD");
      } else if (playTrack(chooseAutomaticTrack(), true)) {
        radarArmed = false;
        lastRadarPlayAt = now;
      }
    }
  } else {
    presenceCandidate = false;
    presenceConfirmed = false;
    if (now - lastPresenceAt >= RADAR_REARM_MS) {
      radarArmed = true;
      radarMuted = false;
      presenceReported = false;
    }
  }
}

bool inRadarZone(unsigned long distanceCm) {
  return distanceCm > 0 && distanceCm <= settings.distanceCm;
}

RadarTarget readTarget(const RadarReading &reading) {
  if ((reading.status & 1) && inRadarZone(reading.movingDistanceCm) &&
      reading.movingEnergy >= settings.movingThreshold) {
    return RadarTarget::Moving;
  }
  if ((reading.status & 2) && inRadarZone(reading.stillDistanceCm) &&
      reading.stillEnergy >= settings.stillThreshold) {
    return RadarTarget::Still;
  }
  return RadarTarget::None;
}

void acceptRadarReading(const RadarReading &reading, RadarLink link) {
  if (radarLink != link) {
    presenceCandidate = false;
    presenceConfirmed = false;
    radarLink = link;
    logActivity("Radar : mesures par %s", link == RadarLink::Bluetooth ? "BLE" : "UART");
  }
  latestRadarReading = reading;
  ++radarFrameCount;
  rawTargetDetected = (reading.status & 3) != 0;
  latestTarget = readTarget(reading);
  updatePresence(latestTarget);
}

void readRadar() {
  const bool uartData = radar.check() == MyLD2410::Response::DATA;
  RadarReading bleReading;
  // Keep draining UART while BLE is active so fallback uses fresh frames.
  if (nextBleRadarReading(bleReading) && millis() - bleReading.receivedAt <= RADAR_STALE_MS) {
    acceptRadarReading(bleReading, RadarLink::Bluetooth);
    return;
  }

  const uint32_t now = millis();
  if (radarLink == RadarLink::Bluetooth && now - lastRadarFrameAt <= RADAR_STALE_MS) return;
  if (uartData && radar.getStatus() <= 3) {
    const RadarReading uartReading{
        radar.getStatus(), uint16_t(radar.movingTargetDistance()), radar.movingTargetSignal(),
        uint16_t(radar.stationaryTargetDistance()), radar.stationaryTargetSignal(), now
    };
    acceptRadarReading(uartReading, RadarLink::Uart);
  } else if (radarLink != RadarLink::None && now - lastRadarFrameAt > RADAR_STALE_MS) {
    radarLink = RadarLink::None;
    presenceCandidate = false;
    presenceConfirmed = false;
    radarArmed = true;
    radarMuted = false;
    presenceReported = false;
    logActivity("Radar : aucune mesure recente");
  }
}

RadarStatus dashboardRadarState() {
  if (radarLink == RadarLink::None) return RadarStatus::NoData;
  if (latestTarget == RadarTarget::None) {
    return rawTargetDetected ? RadarStatus::Filtered : RadarStatus::Clear;
  }
  if (!presenceConfirmed) return RadarStatus::Confirming;
  return latestTarget == RadarTarget::Moving ? RadarStatus::Moving : RadarStatus::Still;
}

void sendSnapshot() {
  CloudState snapshot{
      bool(settings.armed), settings.volume, playingTrack,
      settings.distanceCm, settings.repeatSeconds, settings.movingThreshold,
      settings.stillThreshold, dashboardRadarState(), radarLink, playerReady, sdFileCount,
      playerError, presenceEvent, presenceEventAt, {}
  };
  memcpy(snapshot.activity, activity, sizeof(activity));
  publishCloudState(snapshot);
}

void stopOnCommand() {
  if (playingTrack != 0) logActivity("Lecture arretee");
  if (playerReady) stopPlayback();
  radarMuted = !radarArmed || presenceCandidate;
}

void applyCloudCommand(const CloudCommand &command) {
  switch (command.control) {
    case Control::Arm:
      if (command.value == 0 || command.value == 1) setArmed(command.value == 1);
      return;
    case Control::Volume:
      setVolume(command.value);
      return;
    case Control::Play:
      if (command.value >= 1 && command.value <= 3) playTrack(command.value, false);
      return;
    case Control::Stop:
      stopOnCommand();
      return;
    case Control::Distance:
      settings.distanceCm = constrain(command.value, 50, 600);
      break;
    case Control::Repeat:
      settings.repeatSeconds = constrain(command.value, 0, 120);
      break;
    case Control::MovingThreshold:
      settings.movingThreshold = constrain(command.value, 0, 100);
      break;
    case Control::StillThreshold:
      settings.stillThreshold = constrain(command.value, 0, 100);
      break;
  }
  markSettingsChanged();
}

void printRadarStatus() {
  if (radarLink == RadarLink::None) {
    Serial.println("HLK-LD2410 : aucune donnee recente, ni BLE ni UART.");
    return;
  }
  const char *link = radarLink == RadarLink::Bluetooth ? "BLE" : "UART";
  const RadarTarget target = readTarget(latestRadarReading);
  const char *status = target == RadarTarget::Moving ? "cible mobile retenue"
      : target == RadarTarget::Still ? "cible immobile retenue"
      : !rawTargetDetected ? "absence" : "cible filtree";
  Serial.printf("HLK-LD2410 %s : %lu trames, %s | mobile %u cm %u/100 | immobile %u cm %u/100\n",
                link, radarFrameCount, status, unsigned(latestRadarReading.movingDistanceCm),
                unsigned(latestRadarReading.movingEnergy), unsigned(latestRadarReading.stillDistanceCm),
                unsigned(latestRadarReading.stillEnergy));
}

void markPlayerUnavailable() {
  if (playerReady) playerStateChangedAt = millis();
  playerReady = false;
  sdFileCount = -1;
  volumeSync = VolumeSync::Idle;
  finishPlayback();
  missedPlayerProbes = 0;
  lastPlayerAttemptAt = millis();
}

void markPlayerReady() {
  if (!playerReady) playerStateChangedAt = millis();
  playerReady = true;
  playerError = 0;
  scheduleVolume();
}

void handlePlayerEvent(uint8_t event, int value) {
  if (event == DFPlayerCardRemoved) {
    markPlayerUnavailable();
    sdFileCount = -2;
    playerError = 0;
  } else if (event == DFPlayerCardOnline || event == DFPlayerCardInserted) {
    missedPlayerProbes = 0;
    if (!playerReady) {
      markPlayerReady();
      sdFileCount = -1;
      lastPlayerAttemptAt = millis() - (PLAYER_RETRY_MS - PLAYER_BOOT_MS);
    }
  } else if (event == DFPlayerError) {
    playerError = value;
    if (canReportPlayerWarning()) logActivity("DFPlayer : erreur %d", value);
    if (playerReady && (value == FileIndexOut || value == FileMismatch || value == Busy)) {
      finishPlayback();
    }
    if (value == Busy) markPlayerUnavailable();
  } else if (event == DFPlayerPlayFinished && playerReady && playingTrack != 0) {
    if (automaticPlayback &&
        millis() - playbackStartedAt + 2500 < uint32_t(SCENE_LENGTH_SECONDS[playingTrack - FIRST_SCENE]) * 1000) {
      return;
    }
    if (automaticPlayback) lastAutomaticFinish = playingTrack;
    finishPlayback();
    logActivity("Lecture terminee");
  }
}

void servicePlayer() {
  if (player.available()) {
    const uint8_t event = player.readType();
    handlePlayerEvent(event, player.read());
  }
  const uint32_t now = millis();
  if (automaticPlayback &&
      now - playbackStartedAt >= uint32_t(SCENE_LENGTH_SECONDS[playingTrack - FIRST_SCENE]) * 1000 +
                                 SCENE_FINISH_GRACE_MS) {
    lastAutomaticFinish = playingTrack;
    stopPlayback();
    logActivity("Scene terminee, arret de securite");
  }
  if (now - lastPlayerAttemptAt < PLAYER_RETRY_MS) return;

  lastPlayerAttemptAt = now;
  const int fileCount = player.readFileCounts();
  const uint8_t event = player.readType();
  const bool countReply = event == DFPlayerFeedBack && player.readCommand() == PLAYER_FILE_COUNT_RESPONSE;
  if (countReply && fileCount > 0) {
    sdFileCount = min(fileCount, int(INT16_MAX));
    missedPlayerProbes = 0;
    if (!playerReady) markPlayerReady();
  } else if (countReply && fileCount == 0) {
    markPlayerUnavailable();
    sdFileCount = 0;
  } else {
    // The library may receive a playback event before the count reply.
    handlePlayerEvent(event, player.read());
    if (event == TimeOut && playerReady && ++missedPlayerProbes >= PLAYER_MISSED_PROBE_LIMIT) {
      markPlayerUnavailable();
    }
  }
}

void setup() {
  Serial.begin(115200);
  lastPlayerWarningAt = millis() - PLAYER_WARNING_INTERVAL_MS;
  logActivity("ChienBlynk demarre");
  restoreSettings();
  logActivity(settings.armed ? "Radar arme au demarrage" : "Radar desarme au demarrage");
  Serial.println("Commandes locales : a pour armer, x pour desarmer.");
  if (preferencesAvailable) {
    const uint16_t history = preferences.getUShort("auto-last", 0);
    lastAutomaticStart = uint8_t(history);
    lastAutomaticFinish = uint8_t(history >> 8);
  }
  Serial1.setRxBufferSize(1024);
  Serial1.begin(RADAR_BAUD, SERIAL_8N1, RADAR_RX, RADAR_TX);
  Serial2.begin(9600, SERIAL_8N1, PLAYER_RX, PLAYER_TX);
  startCloud();
  startRadarBle();
  sendSnapshot();
  // The radar streams frames on its own. Neither module gates cloud startup.
  Serial.println("HLK-LD2410 : BLE prioritaire, UART sur GPIO27 et GPIO26. Tape d pour le diagnostic.");
  Serial.println("Tape t pour tester l'aboiement interne sur GPIO25.");
  // Playback commands do not need ACK frames. File-count queries still expect a reply.
  player.begin(Serial2, false, false);
  player.setTimeOut(PLAYER_REPLY_TIMEOUT_MS);
  lastPlayerAttemptAt = millis() - (PLAYER_RETRY_MS - PLAYER_BOOT_MS);
}

void loop() {
  servicePlayer();
  reportPlayerState();
  CloudCommand cloudCommand;
  if (nextCloudCommand(cloudCommand)) applyCloudCommand(cloudCommand);
  serviceVolume();
  readRadar();
  const uint32_t now = millis();
  if (now - lastSnapshotAt >= SNAPSHOT_INTERVAL_MS) {
    sendSnapshot();
    lastSnapshotAt = now;
  }
  if (settingsDirty && now - settingsChangedAt >= SETTINGS_SAVE_DELAY_MS) {
    if (preferencesAvailable &&
        preferences.putBytes("settings-v1", &settings, sizeof(settings)) != sizeof(settings)) {
      Serial.println("Impossible de sauvegarder les reglages.");
    }
    settingsDirty = false;
  }
  if (!Serial.available()) {
    delay(10);
    return;
  }
  const char command = Serial.read();
  if (command == 'd') {
    printRadarStatus();
  } else if (command == 'a' || command == 'x') {
    const bool armed = command == 'a';
    if (bool(settings.armed) == armed) {
      Serial.println(armed ? "Radar deja arme" : "Radar deja desarme");
    } else {
      setArmed(armed);
    }
  } else if (command == 't') {
    playLocalBark();
  } else if (command == 'r') {
    player.reset();
    markPlayerUnavailable();
    playerError = 0;
    lastPlayerAttemptAt -= PLAYER_RETRY_MS - PLAYER_BOOT_MS;
  } else if (command >= '1' && command <= '3') {
    playTrack(command - '0', false);
  } else if (command == '0') {
    stopOnCommand();
  } else if (command == '+' || command == '-') {
    const int step = command == '+' ? 1 : -1;
    setVolume(int(settings.volume) + step);
  }
}
