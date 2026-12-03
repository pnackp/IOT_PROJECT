#ifndef MQTTSERVICE_H
#define MQTTSERVICE_H
#pragma once

#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <WiFiClientSecure.h>

void MqttServiceInit();
bool isMqttConnected();
void MqttServiceReconnect();
void MqttPublish(int people_count, int mq2, int flame_value);

#endif
