// PeopleCounterService.cpp
#include "PeopleCounterService.h"

static uint16_t userCounter = 0;
static uint8_t currentState = 0; // 0 = idle, 1 = walkin, 2 = walkout, 3 = waiting
static unsigned long stateStartTime = millis();

static float readDistanceCm(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 0.0f;
  }
  return duration / 58.8f;
}

void PeopleCounterServiceInit() {
  pinMode(TRIG_IN, OUTPUT);
  pinMode(TRIG_OUT, OUTPUT);
  pinMode(ECHO_IN, INPUT);
  pinMode(ECHO_OUT, INPUT);

  digitalWrite(TRIG_IN, LOW);
  digitalWrite(TRIG_OUT, LOW);
  return;
}

void updatePeopleCounterService() {

  float distIn = readDistanceCm(TRIG_IN, ECHO_IN);
  delay(35);
  float distOut = readDistanceCm(TRIG_OUT, ECHO_OUT);

  bool inDetected  = (distIn > 0.0f && distIn < DETECT_THRESHOLD_CM);
  bool outDetected = (distOut > 0.0f && distOut < DETECT_THRESHOLD_CM);

  if ((currentState == 1 || currentState == 2) && (millis() - stateStartTime > PASS_TIMEOUT_MS)) currentState = 0;

  switch (currentState) {
    case 0:
      if (inDetected && !outDetected) {
        currentState = 1;
        stateStartTime = millis();
      } else if (outDetected && !inDetected) {
        currentState = 2;
        stateStartTime = millis();
      }
      break;

    case 1:
      if (outDetected) {
        userCounter++;
        currentState = 3;
      }
      break;

    case 2:
      if (inDetected) {
        if (userCounter > 0) {
          userCounter--;
        }
        currentState = 3;
      }
      break;

    case 3:
      if (!inDetected && !outDetected) {
        currentState = 0;
      }
      break;
  }
}

uint16_t getPeopleCount() {
  return userCounter;
}