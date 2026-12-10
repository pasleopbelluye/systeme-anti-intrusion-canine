// SPDX-License-Identifier: MIT
#pragma once
#include <Arduino.h>

class Presence {
 public:
  bool actualiser(bool entree, uint32_t maintenant) {
    if (entree != brute_) {
      brute_ = entree;
      changement_ = maintenant;
    }
    if (stable_ == brute_ || maintenant - changement_ < 200) return false;
    stable_ = brute_;
    return true;
  }
  bool detectee() const { return stable_; }

 private:
  bool brute_ = false;
  bool stable_ = false;
  uint32_t changement_ = 0;
};
