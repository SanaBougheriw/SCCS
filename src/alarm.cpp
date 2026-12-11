#include "alarm.h"
#include "config.h"

static const uint8_t  BUZZ_CH   = 0;      // canal PWM (ESP32 Arduino 2.x)
static const uint16_t BUZZ_FREQ = 2000;   // Hz
static const uint32_t BEEP_MS   = 300;    // durée d'un bip / d'un silence

static uint16_t lastFreq = 0xFFFF;

static void buzzerTone(uint16_t freq) {
  if (freq == lastFreq) return;           // évite de reconfigurer à chaque tour
  lastFreq = freq;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BUZZER, freq);
#else
  ledcWriteTone(BUZZ_CH, freq);
#endif
}

void alarmInit() {
  pinMode(PIN_LED_OK, OUTPUT);
  pinMode(PIN_LED_ALARM, OUTPUT);
  pinMode(PIN_LED_COOL, OUTPUT);
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BUZZER, BUZZ_FREQ, 8);
#else
  ledcSetup(BUZZ_CH, BUZZ_FREQ, 8);
  ledcAttachPin(PIN_BUZZER, BUZZ_CH);
#endif
  buzzerTone(0);
}

void alarmUpdate(const ControlOutputs& o) {
  bool blink = ((millis() / BEEP_MS) % 2) == 0;   // alterne sans delay()

  digitalWrite(PIN_LED_ALARM, o.alarm ? HIGH : LOW);
  digitalWrite(PIN_LED_COOL,  o.cooling ? HIGH : LOW);

  // vert fixe = normal ; vert clignotant = porte ouverte
  bool greenOn = (o.state == STATE_NORMAL) || (o.state == STATE_DOOR_OPEN && blink);
  digitalWrite(PIN_LED_OK, greenOn ? HIGH : LOW);

  // buzzer : bips intermittents tant que l'alarme est active
  buzzerTone((o.alarm && blink) ? BUZZ_FREQ : 0);
}