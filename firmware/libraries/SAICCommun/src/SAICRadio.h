// SPDX-License-Identifier: MIT
#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

struct ReglagesRadio {
  uint8_t canal;
  uint8_t pair[6];
  uint8_t pmk[16];
  uint8_t lmk[16];
};

constexpr uint32_t INTERVALLE_ETAT = 400;
constexpr uint32_t DELAI_PERTE_RADIO = 1800;

struct TramePresence {
  uint8_t projet[2] = {'S', 'A'};
  uint8_t version = 1;
  uint8_t occupe = 0;

  bool valide() const {
    return projet[0] == 'S' && projet[1] == 'A' && version == 1 && occupe <= 1;
  }
};

inline bool preparerWifi() {
  if (!WiFi.mode(WIFI_STA)) {
    Serial.println("Impossible de demarrer le Wi-Fi en mode station");
    return false;
  }
  Serial.printf("MAC station : %s\n", WiFi.macAddress().c_str());
  return true;
}

inline bool ouvrirRadio(const ReglagesRadio &config) {
  if (esp_wifi_set_channel(config.canal, WIFI_SECOND_CHAN_NONE) != ESP_OK) {
    Serial.println("Impossible de regler le canal Wi-Fi");
    return false;
  }
  if (esp_now_init() != ESP_OK || esp_now_set_pmk(config.pmk) != ESP_OK) {
    Serial.println("Impossible d'initialiser ESP-NOW");
    return false;
  }
  esp_now_peer_info_t pair{};
  memcpy(pair.peer_addr, config.pair, sizeof(pair.peer_addr));
  memcpy(pair.lmk, config.lmk, sizeof(pair.lmk));
  pair.channel = config.canal;
  pair.ifidx = WIFI_IF_STA;
  pair.encrypt = true;
  if (esp_now_add_peer(&pair) != ESP_OK) {
    Serial.println("Impossible d'ajouter la carte paire");
    return false;
  }
  Serial.printf("ESP-NOW chiffre, canal %u\n", static_cast<unsigned>(config.canal));
  return true;
}
