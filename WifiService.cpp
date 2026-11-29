#include "WifiService.h"

WiFiManager wifiManager;

void WifiServiceInit(){

  bool connected = wifiManager.autoConnect("Sensor_AP", "12345678"); 

  if (!connected) {
    ESP.restart(); 
  }

  return;
}

bool isWifiConnected() {
  return WiFi.status() == WL_CONNECTED;
}

void WifiServiceReconnect(){

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(500);
  }

  return;
}