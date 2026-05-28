#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

LiquidCrystal_I2C lcd(0x27, 20, 4);

void initLCD() {
  lcd.init();
  lcd.backlight();
}

void updateLCD(int soil) {

  lcd.setCursor(0, 0);
  lcd.print("Plant: ");
  lcd.print(plantName);

  lcd.setCursor(0, 1);
  lcd.print("Soil: ");
  lcd.print(soil);

  lcd.setCursor(0, 2);
  lcd.print("Pump: ");
  lcd.print(digitalRead(RELAY1) ? "ON " : "OFF");

  lcd.setCursor(0, 3);
  lcd.print("Light:");
  lcd.print(lightState ? "ON " : "OFF");
}