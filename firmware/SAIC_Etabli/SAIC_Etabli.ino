// SPDX-License-Identifier: MIT
#include <SAICPresence.h>
#include <SAICLecteur.h>

constexpr int BROCHE_RADAR = 27;
Presence presence;
Lecteur lecteur;
bool passageJoue = false;

void setup() {
  Serial.begin(115200);
  pinMode(BROCHE_RADAR, INPUT_PULLDOWN);
  delay(1000);
  lecteur.demarrer();
}

void loop() {
  if (presence.actualiser(digitalRead(BROCHE_RADAR) == HIGH, millis())) {
    Serial.println(presence.detectee() ? "Presence" : "Zone libre");
  }
  if (!presence.detectee()) passageJoue = false;

  if (!lecteur.arme()) {
    lecteur.arreter();
  } else if (presence.detectee() && !passageJoue) {
    lecteur.jouer();
    passageJoue = true;
  }
  delay(20);
}
