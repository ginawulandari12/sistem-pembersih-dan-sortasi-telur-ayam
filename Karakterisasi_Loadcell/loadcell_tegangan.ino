#include <HX711_ADC.h>

const int HX711_dout = 7;
const int HX711_sck = 12;

HX711_ADC LoadCell(HX711_dout, HX711_sck);

void setup() {
  Serial.begin(9600);

  LoadCell.begin();
  LoadCell.start(1000);

  LoadCell.setCalFactor(945.5);

  Serial.println("Karakterisasi Load Cell");
}

void loop() {

  LoadCell.update();

  // Berat
  float berat = LoadCell.getData();

  if (berat < 0) {
    berat = 0;
  }

  // Data ADC mentah
  long adc = LoadCell.getData() * 950.9;

  // Konversi ADC ke tegangan
  float tegangan = (adc / 8388607.0) * 5.0;

  Serial.print("ADC : ");
  Serial.print(adc);

  Serial.print(" | Berat : ");
  Serial.print(berat);
  Serial.print(" gram");

  Serial.print(" | Tegangan : ");
  Serial.print(tegangan, 6);
  Serial.println(" V");

  delay(1000);
}
