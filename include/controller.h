#pragma once
#include "sensors.h"

enum SystemState { STATE_INIT, STATE_NORMAL, STATE_COOLING, STATE_DOOR_OPEN, STATE_ALARM };
enum AlarmCause  { CAUSE_NONE, CAUSE_TEMP, CAUSE_DOOR, CAUSE_BOTH, CAUSE_SENSOR };

struct ControlOutputs {
  SystemState state;
  bool        cooling;   // refroidissement simulé actif
  bool        alarm;     // alarme active
  AlarmCause  cause;
};

void controllerUpdate(const SensorData& s);   // à appeler à chaque tour de loop()
const ControlOutputs& controllerGet();
const char* controllerLabel();                // texte court pour le LCD (10 car. max)