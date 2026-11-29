#ifndef ROOMCONTROLLERSERVICE_H
#define ROOMCONTROLLERSERVICE_H

#pragma once

#include <Arduino.h>

#define LED    15 
#define FAN    7   
#define BUZZER 16

#define RELAY_ON  LOW
#define RELAY_OFF HIGH

void RoomControllerServiceInit();
void updateRoomControlService(uint16_t peopleCount, bool danger);
#endif