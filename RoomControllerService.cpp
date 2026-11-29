#include "RoomControllerService.h"

void RoomControllerServiceInit() {
  pinMode(LED, OUTPUT);
  pinMode(FAN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(LED, RELAY_OFF);
  digitalWrite(FAN, RELAY_OFF);
  digitalWrite(BUZZER, LOW);
  return;
}

void updateRoomControlService(uint16_t peopleCount, bool danger) {
  digitalWrite(BUZZER, danger ? HIGH : LOW);

  uint8_t roomState = (peopleCount > 0 || danger) ? RELAY_ON : RELAY_OFF;
  digitalWrite(LED, roomState);
  digitalWrite(FAN, roomState);
  return;
}