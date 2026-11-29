#ifndef WIFISERVICE_H
#define WIFISERVICE_H
#pragma once

#include <WiFiManager.h>

void WifiServiceInit();
bool isWifiConnected();
void WifiServiceReconnect();

#endif 