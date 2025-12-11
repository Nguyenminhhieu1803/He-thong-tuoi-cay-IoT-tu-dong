#pragma once
#include <LiquidCrystal_I2C.h>

#ifndef LCD_ADDR
#define LCD_ADDR 0x27
#endif

static LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

inline void lcd_init_display() {
  lcd.init();
  lcd.backlight();
  lcd.clear();

}

inline void lcd_show_status(float temp, float hum, int soil_val, bool pump_on) {
  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temp,1);
  lcd.print((char)223);  
  lcd.print("C ");

  lcd.setCursor(9,0);
  lcd.print("H:");
  lcd.print(hum,0);

  lcd.setCursor(0,1);
  lcd.print("Soil:");
  lcd.print(soil_val / 40);   

  lcd.setCursor(10,1);
  lcd.print("P:");
  lcd.print(pump_on ? "ON " : "OFF");
}
