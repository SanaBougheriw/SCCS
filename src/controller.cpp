#include "controller.h"
#include "config.h"

static ControlOutputs out = { STATE_INIT, false, false, CAUSE_NONE };

static bool     tempAlarm       = false;
static bool     doorAlarm       = false;
static bool     sensorFault     = false;
static bool     cooling         = false;
static bool     everValid       = false;
static bool     prevDoorOpen    = false;
static uint32_t doorOpenSinceMs = 0;
static bool     wasInvalid      = false;
static uint32_t invalidSinceMs  = 0;

void controllerUpdate(const SensorData& s) {
  uint32_t now = millis();

  // --- Température : hystérésis, ou détection de capteur défaillant ---
  if (s.tempValid) {
    everValid   = true;
    wasInvalid  = false;
    sensorFault = false;

    if (!tempAlarm && s.storageTemp > TEMP_ALARM_ON)        tempAlarm = true;
    else if (tempAlarm && s.storageTemp < TEMP_ALARM_OFF)   tempAlarm = false;

    if (!cooling && s.storageTemp > TEMP_COOL_ON)           cooling = true;
    else if (cooling && s.storageTemp <= TEMP_COOL_OFF)     cooling = false;
  } else {
    if (!wasInvalid) { wasInvalid = true; invalidSinceMs = now; }
    if (now - invalidSinceMs >= SENSOR_FAULT_MS) sensorFault = true;
  }

  // --- Porte : chronomètre non bloquant ---
  if (s.doorOpen && !prevDoorOpen) doorOpenSinceMs = now;
  prevDoorOpen = s.doorOpen;
  doorAlarm = s.doorOpen && (now - doorOpenSinceMs >= DOOR_TIMEOUT_MS);

  // --- Sorties ---
  out.cooling = cooling || sensorFault;       // sécurité : on refroidit si on ne sait plus mesurer
  out.alarm   = tempAlarm || doorAlarm || sensorFault;

  if (sensorFault)                out.cause = CAUSE_SENSOR;
  else if (tempAlarm && doorAlarm) out.cause = CAUSE_BOTH;
  else if (tempAlarm)             out.cause = CAUSE_TEMP;
  else if (doorAlarm)             out.cause = CAUSE_DOOR;
  else                            out.cause = CAUSE_NONE;

  // --- État du système (par ordre de priorité) ---
  if (out.alarm)         out.state = STATE_ALARM;
  else if (!everValid)   out.state = STATE_INIT;
  else if (s.doorOpen)   out.state = STATE_DOOR_OPEN;
  else if (out.cooling)  out.state = STATE_COOLING;
  else                   out.state = STATE_NORMAL;
}

const ControlOutputs& controllerGet() {
  return out;
}

const char* controllerLabel() {
  switch (out.state) {
    case STATE_INIT:      return "INIT";
    case STATE_NORMAL:    return "NORMAL";
    case STATE_COOLING:   return "REFROID.";
    case STATE_DOOR_OPEN: return "PORTE OUV.";
    case STATE_ALARM:
      if (out.cause == CAUSE_SENSOR) return "ALM CAPT.";
      if (out.cause == CAUSE_TEMP)   return "ALM TEMP";
      if (out.cause == CAUSE_DOOR)   return "ALM PORTE";
      return "ALM T+P";
  }
  return "?";
}