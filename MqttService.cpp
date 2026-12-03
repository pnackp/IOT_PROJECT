#include "MqttService.h"

const char* mqtt_server = "0e32e8159fa94935aee6fe0a5500e61c.s1.eu.hivemq.cloud";
const uint16_t mqtt_port = 8883;
const char* mqtt_topic = "Sensor/truck";

const char* mqtt_user = ""; 
const char* mqtt_pass = ""; 

WiFiClientSecure espClient;
PubSubClient client(espClient);

void MqttServiceInit(){
  espClient.setInsecure();
  client.setServer(mqtt_server, mqtt_port);
  return;
}

bool isMqttConnected() {
  return client.connected();
}

void MqttServiceReconnect(){
  if (!client.connected()) {
    client.connect("ESP32_Client", mqtt_user, mqtt_pass);
  } 
}

void MqttPublish(int people_count, int mq2, int flame_value) {

  if (!client.connected()) {
    MqttServiceReconnect();
  }

  JsonDocument doc;
  doc["people_count"] = people_count;
  doc["mq2"] = mq2;
  doc["flame_value"] = flame_value;

  char payload[128];
  serializeJson(doc, payload);

  // ส่งข้อมูลไปยัง Broker
  if (client.connected()) {
    client.publish(mqtt_topic, payload);
  }
}