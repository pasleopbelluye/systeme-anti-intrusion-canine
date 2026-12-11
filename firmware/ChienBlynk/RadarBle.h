#pragma once

#include <stdint.h>

struct RadarReading {
  uint8_t status;
  uint16_t movingDistanceCm;
  uint8_t movingEnergy;
  uint16_t stillDistanceCm;
  uint8_t stillEnergy;
  uint32_t receivedAt;
};

void startRadarBle();
bool nextBleRadarReading(RadarReading &reading);
