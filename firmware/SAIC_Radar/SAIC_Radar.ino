// SPDX-License-Identifier: MIT
#include <SAICPresence.h>
#include <SAICRadio.h>

#if __has_include("radio_privee.h")
#include "radio_privee.h"
#endif

constexpr int BROCHE_RADAR = 27;
constexpr uint32_t ATTENTE_RADAR = 5000;
Presence presence;
bool radioPrete = false;
bool tentativeFaite = false;
bool dejaEmis = false;
bool etatEmis = false;
uint32_t debut = 0;
uint32_t dernierEnvoi = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BROCHE_RADAR, INPUT_PULLDOWN);
  if (!preparerWifi()) return;
#ifdef SAIC_RADIO_CONFIGUREE
  radioPrete = ouvrirRadio(RADIO);
#else
  Serial.println("Radio en attente : relever les deux MAC puis generer radio_privee.h");
#endif
  debut = millis();
}

void loop() {
  const uint32_t maintenant = millis();
  const bool changement = presence.actualiser(digitalRead(BROCHE_RADAR) == HIGH, maintenant);
  if (changement) Serial.println(presence.detectee() ? "Radar : Presence" : "Radar : Zone libre");

#ifdef SAIC_RADIO_CONFIGUREE
  if (radioPrete && maintenant - debut >= ATTENTE_RADAR &&
      (!tentativeFaite || changement || maintenant - dernierEnvoi >= INTERVALLE_ETAT)) {
    TramePresence trame;
    trame.occupe = presence.detectee();
    dernierEnvoi = maintenant;
    tentativeFaite = true;
    const auto *octets = reinterpret_cast<const uint8_t *>(&trame);
    if (esp_now_send(RADIO.pair, octets, sizeof(trame)) == ESP_OK) {
      if (!dejaEmis || etatEmis != presence.detectee()) {
        Serial.println(presence.detectee() ? "Radio : presence envoyee" : "Radio : zone libre envoyee");
      }
      etatEmis = presence.detectee();
      dejaEmis = true;
    } else {
      Serial.println("Radio : envoi refuse par le pilote ESP-NOW");
      dejaEmis = true;  // Prochain essai au rythme normal si l'état ne change pas.
    }
  }
#endif
  delay(20);
}
