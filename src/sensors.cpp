#include "sensors.h"
#include "config.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

static OneWire oneWire(PIN_DS18B20);
static DallasTemperature ds18b20(&oneWire);
static DHT dht(PIN_DHT, DHT22);

static SensorData data = { 0.0f, false, false, 0.0f, 0.0f, false };

// --- DS18B20 (lecture non bloquante) ---
static const uint32_t READ_PERIOD_MS = 1000;
static const uint32_t CONVERSION_MS  = 800;
static uint32_t lastRequestMs = 0;
static bool     waitingResult = false;

// --- Porte (anti-rebond) ---
static const uint32_t DEBOUNCE_MS = 50;
static bool     lastRawDoor  = false;
static uint32_t lastChangeMs = 0;

// --- DHT22 (une mesure toutes les 2 s, minimum imposé par le capteur) ---
static const uint32_t DHT_PERIOD_MS = 2000;
static uint32_t lastDhtMs = 0;

void sensorsInit() {
  ds18b20.begin();
  ds18b20.setWaitForConversion(false);
  ds18b20.requestTemperatures();
  lastRequestMs = millis();
  waitingResult = true;

  pinMode(PIN_DOOR, INPUT_PULLUP);
  lastRawDoor = (digitalRead(PIN_DOOR) == DOOR_OPEN_LEVEL);
  data.doorOpen = lastRawDoor;

  dht.begin();
  lastDhtMs = millis();
}

static void updateTemperature(uint32_t now) {
  if (!waitingResult && now - lastRequestMs >= READ_PERIOD_MS) {
    ds18b20.requestTemperatures();
    lastRequestMs = now;
    waitingResult = true;
  }
  else if (waitingResult && now - lastRequestMs >= CONVERSION_MS) {
    float t = ds18b20.getTempCByIndex(0);
    waitingResult = false;
       if (t == DEVICE_DISCONNECTED_C || t < TEMP_MIN_VALID || t > TEMP_MAX_VALID) {
      data.tempValid = false;           // capteur absent ou mesure incohérente
    } else {
      data.storageTemp = t;
      data.tempValid = true;
    }
  }
}

static void updateDoor(uint32_t now) {
  bool raw = (digitalRead(PIN_DOOR) == DOOR_OPEN_LEVEL);
  if (raw != lastRawDoor) {
    lastRawDoor = raw;
    lastChangeMs = now;
  }
  if (now - lastChangeMs >= DEBOUNCE_MS) {
    data.doorOpen = lastRawDoor;
  }
}

static void updateAmbient(uint32_t now) {
  if (now - lastDhtMs < DHT_PERIOD_MS) return;
  lastDhtMs = now;

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    data.ambientValid = false;          // lecture échouée
  } else {
    data.humidity = h;
    data.ambientTemp = t;
    data.ambientValid = true;
  }
}

void sensorsUpdate() {
  uint32_t now = millis();
  updateTemperature(now);
  updateDoor(now);
  updateAmbient(now);
}

const SensorData& sensorsGet() {
  return data;
}