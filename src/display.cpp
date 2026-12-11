#include "display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

static const uint32_t REFRESH_MS = 500;
static const uint32_t PAGE_MS    = 3000;   // durée d'affichage de chaque page
static uint32_t lastRefreshMs = 0;

// Écrit un texte sur une ligne du LCD : complété par des espaces
// ou coupé pour faire exactement 16 caractères.
static void printLine(uint8_t row, const char* text) {
  char buf[LCD_COLS + 1];
  snprintf(buf, sizeof(buf), "%-16.16s", text);
  lcd.setCursor(0, row);
  lcd.print(buf);
}

void displayInit() {
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  printLine(0, "SCCS demarrage..");
}

void displayUpdate(const SensorData& s, const char* stateLabel) {
  uint32_t now = millis();
  if (now - lastRefreshMs < REFRESH_MS) return;   // non bloquant
  lastRefreshMs = now;

  char line[64];
  bool ambientPage = ((now / PAGE_MS) % 2) == 1;

  // Ligne 1 : stockage (page 0) ou ambiance (page 1)
  if (!ambientPage) {
    if (s.tempValid) snprintf(line, sizeof(line), "Temp: %.1f C", s.storageTemp);
    else             snprintf(line, sizeof(line), "Temp: --.- C");
  } else {
    if (s.ambientValid) snprintf(line, sizeof(line), "Amb:%.1fC H:%.0f%%", s.ambientTemp, s.humidity);
    else                snprintf(line, sizeof(line), "Amb: --.-C H: --");
  }
  printLine(0, line);

  // Ligne 2 : état du système
  snprintf(line, sizeof(line), "Etat: %s", stateLabel);
  printLine(1, line);
}