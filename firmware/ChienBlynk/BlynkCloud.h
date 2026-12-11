#pragma once

#include <stdint.h>

enum class Control {
  Arm, Volume, Play, Stop,
  Distance, Repeat, MovingThreshold, StillThreshold
};

struct CloudCommand {
  Control control;
  int value;
};

enum class RadarStatus { NoData, Clear, Filtered, Confirming, Moving, Still };
enum class RadarLink { None, Bluetooth, Uart };
constexpr unsigned ACTIVITY_CAPACITY = 225;

struct CloudState {
  bool armed;
  uint8_t volume;
  uint8_t playingTrack;
  uint16_t distanceCm;
  uint8_t repeatSeconds;
  uint8_t movingThreshold;
  uint8_t stillThreshold;
  RadarStatus radar;
  RadarLink radarLink;
  bool playerReady;
  int16_t sdFileCount;
  int playerError;
  uint32_t presenceEvent;
  uint32_t presenceEventAt;
  char activity[ACTIVITY_CAPACITY];
};

void startCloud();
bool nextCloudCommand(CloudCommand &command);
void publishCloudState(const CloudState &state);
