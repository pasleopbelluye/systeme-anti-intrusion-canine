#include "RadarBle.h"

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <freertos/stream_buffer.h>
#include <string.h>

#if __has_include("RadarSecrets.h")
#include "RadarSecrets.h"
#else
#include "RadarSecrets.example.h"
#endif

namespace {
static_assert(sizeof(RADAR_PASSWORD) == 7, "Le mot de passe BLE doit contenir 6 caracteres.");

constexpr uint32_t RECONNECT_MS = 5000;
constexpr uint32_t DATA_TIMEOUT_MS = 10000;
constexpr uint8_t DATA_HEADER[] = {0xF4, 0xF3, 0xF2, 0xF1};
constexpr uint8_t DATA_TAIL[] = {0xF8, 0xF7, 0xF6, 0xF5};
constexpr uint8_t COMMAND_HEADER[] = {0xFD, 0xFC, 0xFB, 0xFA};
constexpr uint8_t COMMAND_TAIL[] = {0x04, 0x03, 0x02, 0x01};

QueueHandle_t readings = nullptr;
StreamBufferHandle_t incoming = nullptr;
uint8_t frame[96];
size_t buffered = 0;
uint32_t lastDataAt = 0;
bool authRejected = false;

uint16_t littleEndian(const uint8_t *bytes) {
  return bytes[0] | (uint16_t(bytes[1]) << 8);
}

void onNotification(NimBLERemoteCharacteristic *, uint8_t *data, size_t length, bool) {
  xStreamBufferSend(incoming, data, length, 0);
}

void discardBytes(size_t count) {
  buffered -= count;
  memmove(frame, frame + count, buffered);
}

void parseFrames() {
  while (buffered >= 6) {
    const bool isData = memcmp(frame, DATA_HEADER, sizeof(DATA_HEADER)) == 0;
    const bool isCommand = memcmp(frame, COMMAND_HEADER, sizeof(COMMAND_HEADER)) == 0;
    if (!isData && !isCommand) {
      discardBytes(1);
      continue;
    }

    const size_t payloadLength = littleEndian(frame + 4);
    const size_t frameLength = 6 + payloadLength + 4;
    if (frameLength > sizeof(frame) || payloadLength < (isData ? 13 : 4)) {
      discardBytes(1);
      continue;
    }
    if (buffered < frameLength) return;

    const uint8_t *payload = frame + 6;
    const uint8_t *tail = isData ? DATA_TAIL : COMMAND_TAIL;
    if (memcmp(payload + payloadLength, tail, 4) != 0) {
      discardBytes(1);
      continue;
    }
    if (isData && (payload[0] == 1 || payload[0] == 2) && payload[1] == 0xAA && payload[2] <= 3) {
      lastDataAt = millis();
      const RadarReading reading{
          payload[2], littleEndian(payload + 3), payload[5],
          littleEndian(payload + 6), payload[8], lastDataAt
      };
      xQueueOverwrite(readings, &reading);
    } else if (isCommand && littleEndian(payload) == 0x01A8) {
      authRejected = littleEndian(payload + 2) != 0;
      Serial.println(authRejected ? "Radar BLE : mot de passe refuse."
                                  : "Radar BLE : mot de passe accepte.");
    }
    discardBytes(frameLength);
  }
}

bool connectRadar(NimBLEClient &client) {
  NimBLEScan *scan = NimBLEDevice::getScan();
  const NimBLEScanResults results = scan->getResults(4000, false);

  NimBLEAddress address;
  bool found = false;
  for (int i = 0; i < results.getCount(); ++i) {
    const NimBLEAdvertisedDevice *device = results.getDevice(i);
    const String name(device->getName().c_str());
    if (name != RADAR_BLE_NAME) continue;
    Serial.println("Radar BLE : module configure trouve.");
    address = device->getAddress();
    found = true;
    break;
  }
  scan->clearResults();
  if (!found || !client.connect(address)) return false;

  NimBLERemoteService *service = client.getService("FFF0");
  NimBLERemoteCharacteristic *notify = service ? service->getCharacteristic("FFF1") : nullptr;
  NimBLERemoteCharacteristic *write = service ? service->getCharacteristic("FFF2") : nullptr;
  if (!notify || !notify->canNotify() || !write || (!write->canWrite() && !write->canWriteNoResponse())) {
    Serial.println("Radar BLE : service de mesures introuvable.");
    return false;
  }

  if (!notify->subscribe(true, onNotification)) {
    Serial.println("Radar BLE : abonnement aux mesures impossible.");
    return false;
  }
  uint8_t auth[] = {0xFD, 0xFC, 0xFB, 0xFA, 0x08, 0x00, 0xA8, 0x00,
                    0, 0, 0, 0, 0, 0, 0x04, 0x03, 0x02, 0x01};
  memcpy(auth + 8, RADAR_PASSWORD, 6);
  return write->writeValue(auth, sizeof(auth), write->canWrite());
}

void radarTask(void *) {
  if (!NimBLEDevice::init("")) {
    Serial.println("Radar BLE : initialisation impossible.");
    vTaskDelete(nullptr);
    return;
  }
  NimBLEScan *scan = NimBLEDevice::getScan();
  scan->setActiveScan(true);
  scan->setInterval(160);
  scan->setWindow(40);
  NimBLEClient *client = NimBLEDevice::createClient();
  if (!client) {
    Serial.println("Radar BLE indisponible : creation du client impossible.");
    vTaskDelete(nullptr);
    return;
  }
  client->setConnectTimeout(7000);

  Serial.println("Radar BLE : recherche du module configure.");
  for (;;) {
    xStreamBufferReset(incoming);
    buffered = 0;
    if (connectRadar(*client)) {
      lastDataAt = millis();
      while (client->isConnected() && !authRejected && millis() - lastDataAt < DATA_TIMEOUT_MS) {
        buffered += xStreamBufferReceive(incoming, frame + buffered, sizeof(frame) - buffered,
                                         pdMS_TO_TICKS(40));
        parseFrames();
      }
      if (!authRejected) Serial.println("Radar BLE : liaison perdue ou sans mesures.");
    }
    if (client->isConnected()) {
      client->disconnect();
      while (client->isConnected()) vTaskDelay(pdMS_TO_TICKS(50));
    }
    if (authRejected) {
      vTaskDelete(nullptr);
      return;
    }
    vTaskDelay(pdMS_TO_TICKS(RECONNECT_MS));
  }
}
}  // namespace

void startRadarBle() {
  if (!RADAR_BLE_NAME[0]) {
    Serial.println("Radar BLE : renseigne RadarSecrets.h. Le radar filaire reste utilisable.");
    return;
  }
  readings = xQueueCreate(1, sizeof(RadarReading));
  incoming = xStreamBufferCreate(1024, 1);
  if (readings && incoming &&
      xTaskCreate(radarTask, "RadarBLE", 6144, nullptr, 1, nullptr) == pdPASS) return;

  if (readings) vQueueDelete(readings);
  if (incoming) vStreamBufferDelete(incoming);
  readings = nullptr;
  incoming = nullptr;
  Serial.println("Radar BLE indisponible : memoire insuffisante. Le radar filaire reste utilisable.");
}

bool nextBleRadarReading(RadarReading &reading) {
  return readings && xQueueReceive(readings, &reading, 0) == pdPASS;
}
