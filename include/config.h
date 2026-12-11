#pragma once
#include <Arduino.h>

// --- Broches ---
constexpr uint8_t PIN_DS18B20   = 4;    // température de stockage
constexpr uint8_t PIN_SDA       = 21;   // I2C (LCD)
constexpr uint8_t PIN_SCL       = 22;   // I2C (LCD)
constexpr uint8_t PIN_DOOR      = 13;   // interrupteur de porte
constexpr uint8_t PIN_LED_OK    = 33;   // vert : fonctionnement normal
constexpr uint8_t PIN_LED_ALARM = 25;   // rouge : alarme
constexpr uint8_t PIN_LED_COOL  = 26;   // bleu : refroidissement actif
constexpr uint8_t PIN_BUZZER    = 27;
constexpr uint8_t PIN_DHT       = 16;   // DHT22 (température/humidité ambiantes)

// --- Porte ---
// Contact relié à la masse (LOW) = porte fermée ; HIGH = porte ouverte.
constexpr uint8_t DOOR_OPEN_LEVEL = HIGH;

// --- Seuils (paramètres du scénario choisi) ---
constexpr float    TEMP_ALARM_ON   = 8.0f;   // alarme si T > 8 °C
constexpr float    TEMP_ALARM_OFF  = 7.0f;   // fin d'alarme si T < 7 °C
constexpr float    TEMP_COOL_ON    = 6.0f;   // refroidissement si T > 6 °C
constexpr float    TEMP_COOL_OFF   = 4.0f;   // arrêt si T <= 4 °C
constexpr uint32_t DOOR_TIMEOUT_MS = 30000;  // porte ouverte > 30 s = alerte

// --- LCD I2C ---
constexpr uint8_t LCD_ADDR = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;
// --- Détection de capteur défaillant ---
constexpr float    TEMP_MIN_VALID  = -30.0f;  // en dessous : mesure incohérente
constexpr float    TEMP_MAX_VALID  =  60.0f;  // au-dessus : mesure incohérente
constexpr uint32_t SENSOR_FAULT_MS = 5000;    // durée sans mesure valide avant alarme