// SPDX-License-Identifier: MIT
#include <SAICLecteur.h>
#include <SAICRadio.h>
#include <freertos/queue.h>

#if __has_include("radio_privee.h")
#include "radio_privee.h"
#endif

struct Reception {
  uint32_t date;
  bool occupe;
};

Lecteur lecteur;
QueueHandle_t receptions = nullptr;
bool liaisonActive = false;
bool dernierePresence = false;
uint32_t dernierPaquet = 0;

#ifdef SAIC_RADIO_CONFIGUREE
void recevoir(const esp_now_recv_info_t *info, const uint8_t *donnees, int taille) {
  if (!info || memcmp(info->src_addr, RADIO.pair, sizeof(RADIO.pair)) ||
      taille != static_cast<int>(sizeof(TramePresence))) return;

  TramePresence trame;
  memcpy(&trame, donnees, sizeof(trame));
  if (!trame.valide()) return;
  const Reception message{millis(), trame.occupe != 0};
  xQueueOverwrite(receptions, &message);
}
#endif

void setup() {
  Serial.begin(115200);
  if (!preparerWifi()) return;
#ifdef SAIC_RADIO_CONFIGUREE
  delay(1000);
  lecteur.demarrer();
  receptions = xQueueCreate(1, sizeof(Reception));
  if (!receptions || !ouvrirRadio(RADIO) || esp_now_register_recv_cb(recevoir) != ESP_OK) {
    Serial.println("Reception ESP-NOW indisponible");
  }
#else
  Serial.println("Radio en attente : relever les deux MAC puis generer radio_privee.h");
#endif
}

void loop() {
#ifdef SAIC_RADIO_CONFIGUREE
  if (!lecteur.arme()) lecteur.arreter();

  Reception message;
  if (receptions && xQueueReceive(receptions, &message, 0) == pdTRUE &&
      millis() - message.date < DELAI_PERTE_RADIO) {
    // Une présence déjà active à la reconnexion ne déclenche pas la lecture.
    const bool liaisonContinue = liaisonActive && message.date - dernierPaquet < DELAI_PERTE_RADIO;
    if (!liaisonContinue) {
      lecteur.arreter();
      Serial.println("Liaison radio etablie : attendre une zone libre si elle est occupee");
    }
    if (!liaisonContinue || message.occupe != dernierePresence) {
      Serial.println(message.occupe ? "Radio recue : Presence" : "Radio recue : Zone libre");
    }
    if (liaisonContinue && message.occupe && !dernierePresence) lecteur.jouer();
    dernierePresence = message.occupe;
    dernierPaquet = message.date;
    liaisonActive = true;
  }

  if (liaisonActive && millis() - dernierPaquet >= DELAI_PERTE_RADIO) {
    liaisonActive = false;
    Serial.println("Liaison radio perdue : lecture arretee");
    lecteur.arreter();
  }
#endif
  delay(20);
}
