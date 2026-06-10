#include <DFRobot_RGBLCD1602.h>

DFRobot_RGBLCD1602 lcd(0x6B, 16, 2);

void setup() {
  lcd.init();
  lcd.setBacklight(true);
  lcd.setCursor(2, 0);
  lcd.print("Hello World!");
}

void loop() {
}