#pragma once
#include <Arduino.h>

struct SensorData {
  float storageTemp;   // °C, température de stockage (DS18B20)
  bool  tempValid;     // false si capteur absent ou mesure invalide
  bool  doorOpen;      // true si la porte est ouverte (après anti-rebond)
  float ambientTemp;   // °C, température ambiante (DHT22)
  float humidity;      // % d'humidité relative (DHT22)
  bool  ambientValid;  // false si le DHT22 ne répond pas
};

void sensorsInit();
void sensorsUpdate();
const SensorData& sensorsGet();