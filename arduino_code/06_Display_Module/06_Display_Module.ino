/*
  Module F: LCD Status Display Module
  ---------------------------------------
  Objective: Show temperature, light, fan and security status on a
  16x2 I2C LCD, cycling through simulated test states.

  Library required: "LiquidCrystal I2C" by Frank de Brabander.

  Wiring:
    LCD VCC -> 5V, LCD GND -> GND
    LCD SDA -> A4 (UNO) / SDA (ESP32)
    LCD SCL -> A5 (UNO) / SCL (ESP32)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

struct TestState {
  float temp;
  bool light;
  bool fan;
  const char* security;
};

TestState states[] = {
  {26.5, false, false, "SAFE"},
  {31.2, true, true, "SAFE"},
  {29.0, true, false, "ARMED"},
  {28.0, false, false, "INTRUDER!"}
};
int stateIndex = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Display Module");
  lcd.setCursor(0, 1);
  lcd.print("Test Starting");
  delay(1500);
  lcd.clear();
}

void loop() {
  TestState s = states[stateIndex];
  stateIndex = (stateIndex + 1) % 4;

  lcd.setCursor(0, 0);
  if (String(s.security) == "INTRUDER!") {
    lcd.print("INTRUDER ALERT! ");
  } else {
    lcd.print("T:");
    lcd.print(s.temp, 1);
    lcd.print("C L:");
    lcd.print(s.light ? "ON " : "OFF");
  }

  lcd.setCursor(0, 1);
  lcd.print("Fan:");
  lcd.print(s.fan ? "ON " : "OFF");
  lcd.print(" Sec:");
  lcd.print(s.security);
  lcd.print("   ");

  delay(2000);
}
