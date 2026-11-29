// SafetyService.cpp
#include "SafetyService.h"

static bool dangerActive = false;

void SafetyServiceInit() {
  pinMode(FLAME_IR, INPUT);
  pinMode(MQ2, INPUT);
  return;
}

void updateSafetyService() {
  int flameVal = analogRead(FLAME_IR);
  int mq2Val   = analogRead(MQ2);

  bool confirmedFire    = (flameVal < FLAME_THRESHOLD) && (mq2Val > MQ2_THRESHOLD);
  bool heavySmokeOrGas  = (mq2Val > MQ2_CRITICAL);
  bool closeFlame       = (flameVal < FLAME_CRITICAL);

  dangerActive = (confirmedFire || heavySmokeOrGas || closeFlame);
}

int GetFlameValue(){
  return analogRead(FLAME_IR);
}

int GetMq2Value(){
  return analogRead(MQ2);
}

bool isDangerDetected() {
  return dangerActive;
}