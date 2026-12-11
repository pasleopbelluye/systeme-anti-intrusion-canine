#if __has_include("BlynkSecrets.h")
#include "BlynkSecrets.h"
#else
#include "BlynkSecrets.example.h"
#endif
#include "BlynkCloud.h"

#define BLYNK_HEARTBEAT 15
#include <BlynkSimpleEsp32_SSL.h>
#include <esp_heap_caps.h>
#include <time.h>

namespace {
constexpr uint32_t CONNECT_INTERVAL_MS = 5000;
constexpr uint32_t CLOUD_LOGIN_TIMEOUT_MS = 8000;
constexpr uint32_t PRESENCE_EVENT_FRESH_MS = 5000;
constexpr uint32_t PRESENCE_NOTIFICATION_INTERVAL_MS = 15 * 60 * 1000;
constexpr uint32_t PUBLISH_INTERVAL_MS = 1200;
constexpr time_t MIN_VALID_TIME = 1704067200;

QueueHandle_t commands = nullptr;
QueueHandle_t stateMailbox = nullptr;
bool publishAll = true;
CloudState sent{};
bool sentPresenceNotification = false;
uint32_t lastPresenceNotificationAt = 0;

void enqueue(Control control, int value) {
  const CloudCommand command{control, value};
  if (xQueueSend(commands, &command, pdMS_TO_TICKS(100)) != pdPASS) {
    Serial.println("Blynk : commande en attente refusee, reessaie.");
  }
}

bool hasPresence(RadarStatus state) {
  return state == RadarStatus::Moving || state == RadarStatus::Still;
}

const char *radarLabel(RadarStatus state) {
  switch (state) {
    case RadarStatus::NoData: return "Radar : aucune trame recente";
    case RadarStatus::Clear: return "Radar : zone libre";
    case RadarStatus::Filtered: return "Radar : cible filtree";
    case RadarStatus::Confirming: return "Radar : confirmation";
    case RadarStatus::Moving: return "Radar : cible mobile";
    case RadarStatus::Still: return "Radar : cible immobile";
  }
  return "";
}

void sendState(const CloudState &state) {
  const bool all = publishAll;
  if (all || state.armed != sent.armed) Blynk.virtualWrite(V0, int(state.armed));
  if (all || state.volume != sent.volume) Blynk.virtualWrite(V1, state.volume);
  if (all || hasPresence(state.radar) != hasPresence(sent.radar)) {
    Blynk.virtualWrite(V7, int(hasPresence(state.radar)));
  }
  const uint8_t manualTrack = state.playingTrack <= 3 ? state.playingTrack : 0;
  const uint8_t previousManualTrack = sent.playingTrack <= 3 ? sent.playingTrack : 0;
  if (all || manualTrack != previousManualTrack) Blynk.virtualWrite(V8, manualTrack);
  if (all || state.distanceCm != sent.distanceCm) Blynk.virtualWrite(V9, state.distanceCm);
  if (all || state.repeatSeconds != sent.repeatSeconds) Blynk.virtualWrite(V10, state.repeatSeconds);
  if (all || state.movingThreshold != sent.movingThreshold) Blynk.virtualWrite(V11, state.movingThreshold);
  if (all || state.stillThreshold != sent.stillThreshold) Blynk.virtualWrite(V12, state.stillThreshold);
  if (all || state.radar != sent.radar || state.radarLink != sent.radarLink ||
      state.playerReady != sent.playerReady ||
      state.playerError != sent.playerError || state.sdFileCount != sent.sdFileCount ||
      state.playingTrack != sent.playingTrack) {
    char playerStatus[26];
    if (state.playerError) {
      snprintf(playerStatus, sizeof(playerStatus), "DFPlayer : erreur %d", state.playerError);
    } else {
      snprintf(playerStatus, sizeof(playerStatus), "DFPlayer : %s",
               state.playerReady ? "pret" : "indisponible");
    }
    const char *link = state.radarLink == RadarLink::Bluetooth ? " [BLE]"
        : state.radarLink == RadarLink::Uart ? " [UART]" : "";
    char cardStatus[24];
    if (state.sdFileCount == -2) snprintf(cardStatus, sizeof(cardStatus), "retiree");
    else if (state.sdFileCount < 0) snprintf(cardStatus, sizeof(cardStatus), "non verifiee");
    else snprintf(cardStatus, sizeof(cardStatus), "%d fichier(s)", int(state.sdFileCount));
    char status[128];
    snprintf(status, sizeof(status), "%s%s | %s | microSD : %s | SD : %u",
             radarLabel(state.radar), link, playerStatus, cardStatus, unsigned(state.playingTrack));
    Blynk.virtualWrite(V13, status);
  }
  if (all || strcmp(state.activity, sent.activity) != 0) {
    Blynk.virtualWrite(V14, state.activity);
  }
  const uint32_t now = millis();
  if (state.presenceEvent != sent.presenceEvent && now - state.presenceEventAt <= PRESENCE_EVENT_FRESH_MS &&
      (!sentPresenceNotification || now - lastPresenceNotificationAt >= PRESENCE_NOTIFICATION_INTERVAL_MS)) {
    Blynk.logEvent("presence_detectee", "Le radar de ChienBlynk a confirme une presence.");
    sentPresenceNotification = true;
    lastPresenceNotificationAt = now;
  }
  sent = state;
  publishAll = false;
}

void cloudTask(void *) {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Blynk.config(BLYNK_AUTH_TOKEN);
  Serial.println("Blynk : attente du Wi-Fi.");
  bool wifiWasConnected = false;
  uint32_t lastWifiAttemptAt = millis();
  uint32_t lastCloudAttemptAt = millis() - CONNECT_INTERVAL_MS;
  uint32_t lastPublishAt = millis() - PUBLISH_INTERVAL_MS;
  for (;;) {
    const uint32_t now = millis();
    if (WiFi.status() == WL_CONNECTED) {
      if (!wifiWasConnected) {
        wifiWasConnected = true;
        lastCloudAttemptAt = now - CONNECT_INTERVAL_MS;
        Serial.println("Blynk : Wi-Fi connecte.");
        if (time(nullptr) < MIN_VALID_TIME) {
          configTime(0, 0, "pool.ntp.org", "time.cloudflare.com");
        }
      }
      if (Blynk.connected()) {
        Blynk.run();
        if (Blynk.connected() && now - lastPublishAt >= PUBLISH_INTERVAL_MS) {
          CloudState snapshot;
          if (xQueuePeek(stateMailbox, &snapshot, 0) == pdPASS) sendState(snapshot);
          lastPublishAt = now;
        }
      } else if (now - lastCloudAttemptAt >= CONNECT_INTERVAL_MS) {
        lastCloudAttemptAt = now;
        if (time(nullptr) < MIN_VALID_TIME) {
          Serial.println("Blynk : attente de l'heure pour la connexion securisee.");
        } else {
          const uint32_t startedAt = millis();
          const size_t largestFree = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
          if (!Blynk.connect(CLOUD_LOGIN_TIMEOUT_MS)) {
            char tlsMessage[96]{};
            const int tlsError = _blynkWifiClient.lastError(tlsMessage, sizeof(tlsMessage));
            Serial.printf("Blynk : echec apres %lu ms | Wi-Fi %d dBm | bloc libre %u o | TLS %d%s%s%s\n",
                          static_cast<unsigned long>(millis() - startedAt), int(WiFi.RSSI()),
                          unsigned(largestFree), tlsError, tlsError ? " " : "",
                          tlsError ? tlsMessage : "", Blynk.isTokenInvalid() ? " | token refuse" : "");
          }
        }
      }
    } else {
      if (wifiWasConnected) {
        wifiWasConnected = false;
        Blynk.disconnect();
        Serial.println("Blynk : Wi-Fi perdu. Mode local actif.");
      }
      if (now - lastWifiAttemptAt >= CONNECT_INTERVAL_MS) {
        lastWifiAttemptAt = now;
        Serial.println("Blynk : nouvelle tentative Wi-Fi.");
        WiFi.reconnect();
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
}  // namespace

BLYNK_CONNECTED() {
  publishAll = true;
  Serial.println("Blynk : connecte.");
}

BLYNK_WRITE(V0) { enqueue(Control::Arm, param.asInt()); }
BLYNK_WRITE(V1) { enqueue(Control::Volume, param.asInt()); }
BLYNK_WRITE(V3) { if (param.asInt() == 1) enqueue(Control::Play, 1); }
BLYNK_WRITE(V4) { if (param.asInt() == 1) enqueue(Control::Play, 2); }
BLYNK_WRITE(V5) { if (param.asInt() == 1) enqueue(Control::Play, 3); }
BLYNK_WRITE(V6) { if (param.asInt() == 1) enqueue(Control::Stop, 0); }
BLYNK_WRITE(V9) { enqueue(Control::Distance, param.asInt()); }
BLYNK_WRITE(V10) { enqueue(Control::Repeat, param.asInt()); }
BLYNK_WRITE(V11) { enqueue(Control::MovingThreshold, param.asInt()); }
BLYNK_WRITE(V12) { enqueue(Control::StillThreshold, param.asInt()); }

void startCloud() {
  if (!BLYNK_AUTH_TOKEN[0] || !WIFI_SSID[0] ||
      strcmp(BLYNK_TEMPLATE_ID, "TMPL_A_REMPLACER") == 0) {
    Serial.println("Blynk : renseigne BlynkSecrets.h pour activer la connexion.");
    return;
  }
  commands = xQueueCreate(16, sizeof(CloudCommand));
  stateMailbox = xQueueCreate(1, sizeof(CloudState));
  if (commands && stateMailbox &&
      xTaskCreate(cloudTask, "Blynk", 12288, nullptr, 1, nullptr) == pdPASS) {
    return;
  }
  if (commands) vQueueDelete(commands);
  if (stateMailbox) vQueueDelete(stateMailbox);
  commands = nullptr;
  stateMailbox = nullptr;
  Serial.println("Blynk indisponible : pas assez de memoire. Mode local actif.");
}

bool nextCloudCommand(CloudCommand &command) {
  return commands && xQueueReceive(commands, &command, 0) == pdPASS;
}

void publishCloudState(const CloudState &state) {
  if (stateMailbox) xQueueOverwrite(stateMailbox, &state);
}
