// SPDX-License-Identifier: MIT
#pragma once
#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

constexpr int BROCHE_ARMEMENT = 26;

class Lecteur {
 public:
  void demarrer() {
    pinMode(BROCHE_ARMEMENT, INPUT_PULLUP);
    Serial1.begin(9600, SERIAL_8N1, 16, 17);
    pret_ = lecteur_.begin(Serial1);
    if (pret_) lecteur_.volume(8);
    Serial.println(pret_ ? "DFPlayer pret" : "DFPlayer absent : verifier 5 V, GND, RX/TX et microSD");
  }

  bool arme() const { return digitalRead(BROCHE_ARMEMENT) == LOW; }

  void jouer() {
    if (!pret_ || !arme()) return;
    lecteur_.playMp3Folder(piste_);
    Serial.printf("Lecture demandee : %04u.mp3\n", static_cast<unsigned>(piste_));
    piste_ = piste_ == 1 ? 2 : 1;
    lectureDemandee_ = true;
  }
  void arreter() {
    if (!lectureDemandee_) return;
    lecteur_.stop();
    lectureDemandee_ = false;
  }

 private:
  DFRobotDFPlayerMini lecteur_;
  bool pret_ = false;
  bool lectureDemandee_ = false;
  uint8_t piste_ = 1;
};
