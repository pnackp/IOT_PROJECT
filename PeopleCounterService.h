#ifndef PEROPLECOUNTERSERVICE_H
#define PEROPLECOUNTERSERVICE_H

#pragma once
#include <Arduino.h>

#define TRIG_IN  4   
#define TRIG_OUT 2
#define ECHO_IN  12
#define ECHO_OUT 14

#define DETECT_THRESHOLD_CM 50.0
#define PASS_TIMEOUT_MS 2500

void PeopleCounterServiceInit();
void updatePeopleCounterService();
uint16_t getPeopleCount();

#endif