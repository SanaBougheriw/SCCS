#pragma once
#include "sensors.h"

void displayInit();
// Affiche la température et l'état ; rafraîchit au plus toutes les 500 ms
void displayUpdate(const SensorData& s, const char* stateLabel);