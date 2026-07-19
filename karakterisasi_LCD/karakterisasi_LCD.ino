#include <Wire.h>
#include <DIYables_LCD_I2C.h>

DIYables_LCD_I2C lcd(0x27, 16, 2); // alamat, kolom, baris

void setup() {
  Wire.begin();        
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Hello");

  lcd.setCursor(0,1);
  lcd.print("Gina Wulandari");
}

void loop() {
}
