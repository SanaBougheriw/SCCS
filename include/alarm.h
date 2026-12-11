#pragma once
#include "controller.h"

void alarmInit();
void alarmUpdate(const ControlOutputs& o);   // LED et buzzer, non bloquant