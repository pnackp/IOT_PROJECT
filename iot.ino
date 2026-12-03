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

  if (isWifiConnected()){
    MqttPublish(getPeopleCount() , GetMq2Value() , GetFlameValue());
  }

  delay(500);
  return;
}