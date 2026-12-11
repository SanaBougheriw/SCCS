#include <Arduino.h>
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"

static uint32_t lastPrintMs = 0;

void setup() {
  Serial.begin(115200);
  sensorsInit();
  alarmInit();
  displayInit();
}

void loop() {
  sensorsUpdate();
  controllerUpdate(sensorsGet());
  alarmUpdate(controllerGet());
  displayUpdate(sensorsGet(), controllerLabel());

  if (millis() - lastPrintMs >= 1000) {
    lastPrintMs = millis();
    const SensorData& s = sensorsGet();
    const ControlOutputs& o = controllerGet();
      Serial.printf("T=%.2f C | Amb=%.1f C %.0f%% | Porte=%s | Etat=%s | Refroid=%d | Alarme=%d\r\n",
                  s.storageTemp, s.ambientTemp, s.humidity,
                  s.doorOpen ? "OUVERTE" : "fermee",
                  controllerLabel(), o.cooling, o.alarm);
  }
}