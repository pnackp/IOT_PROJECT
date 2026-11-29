// SafetyService.h
#pragma once
#include <Arduino.h>

#define FLAME_IR 5  
#define MQ2      6 

#define FLAME_THRESHOLD 1500
#define FLAME_CRITICAL  600  
#define MQ2_THRESHOLD  1800   
#define MQ2_CRITICAL   2600

void SafetyServiceInit();
void updateSafetyService();
bool isDangerDetected();

int GetFlameValue();
int GetMq2Value();
