#include "iot.h"


void setup() {
  PeopleCounterServiceInit();
  SafetyServiceInit();
  RoomControllerServiceInit();
  WifiServiceInit();

  if (isWifiConnected()){
    MqttServiceInit();
  }

  return;
}

void loop() {
  updatePeopleCounterService();
  updateSafetyService();
  updateRoomControlService(getPeopleCount() , isDangerDetected());
  WifiServiceReconnect();
  MqttServiceReconnect();

  delay(500);
  return;
}