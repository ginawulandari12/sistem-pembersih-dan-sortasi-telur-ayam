#include <Wire.h>
#include <BH1750.h>

BH1750 lightMeter;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Memulai sensor BH1750
  lightMeter.begin();

  Serial.println("Pengujian Sensor BH1750");
  Serial.println("------------------------");
}

void loop() {
  
  // Membaca nilai intensitas cahaya
  float lux = lightMeter.readLightLevel();

  // Menampilkan data ke serial monitor
  Serial.print("Intensitas Cahaya : ");
  Serial.print(lux);
  Serial.println(" lux");     

  delay(1000);
}
