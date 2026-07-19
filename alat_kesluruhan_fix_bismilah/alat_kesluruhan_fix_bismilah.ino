#include <Wire.h>
#include <BH1750.h>
#include <HX711.h>
#include <DIYables_LCD_I2C.h>
#include <Servo.h>

//=====================
// BH1750
//=====================
BH1750 lightMeter;

//=====================
// LCD
//=====================
DIYables_LCD_I2C lcd(0x27, 16, 2);

//=====================
// HX711
//=====================
#define DT 7
#define SCK 12

HX711 scale;
float calibration_factor = 965.5;

//=====================
// SERVO
//=====================
Servo servoBusuk;
Servo servoBerat;

#define SERVO_BUSUK 3
#define SERVO_BERAT 4

//=====================
// L298N
//=====================

// Konveyor
#define ENA 5
#define IN1 8
#define IN2 9

// Sikat
#define ENB 6
#define IN3 10
#define IN4 11

//=====================
// Variabel
//=====================

float lux = 0;
float berat = 0;

String statusTelur = "";
String statusBerat = "";

//=================================================
// SETUP
//=================================================

void setup()
{
  Serial.begin(9600);

  Wire.begin();

  // LCD
  lcd.init();
  lcd.backlight();

  // BH1750
  if(lightMeter.begin())
  {
    Serial.println("BH1750 OK");
  }
  else
  {
    Serial.println("BH1750 ERROR");
  }

  // HX711
  scale.begin(DT, SCK);
  scale.set_scale(calibration_factor);
  scale.tare();

  // Servo
  servoBusuk.attach(SERVO_BUSUK);
  servoBerat.attach(SERVO_BERAT);

  // Posisi awal
  servoBusuk.write(90);
  servoBerat.write(110);

  // Driver L298N
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sikat mati saat awal
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("SISTEM SIAP");

  delay(2000);
}

//=================================================
// LOOP
//=================================================

void loop()
{
  //=================================
  // PEMBERSIHAN TELUR
  //=================================

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Pembersihan");

  // Sikat hidup
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 220);

  // Konveyor hidup
  conveyorRun();

  delay(2100);

  // Konveyor berhenti
  conveyorStop();

  // Sikat mati
  analogWrite(ENB, 0);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  delay(1000);

  //=================================
  // DETEKSI TELUR BUSUK
  //=================================

  lux = lightMeter.readLightLevel();

  if(lux < 30)
  {
    statusTelur = "BUSUK";

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("BUSUK");

    lcd.setCursor(0,1);
    lcd.print("Lux:");
    lcd.print(lux,1);

    Serial.print("TELUR BUSUK - Lux = ");
    Serial.println(lux);

    // Waktu pembacaan BH1750
    delay(3000);

    // Servo membuka jalur telur busuk
    servoBusuk.write(150);

    delay(2000);

    // Konveyor mendorong telur ke tempat busuk
    conveyorRun();

    delay(1500);

    conveyorStop();

    // Servo kembali ke posisi awal
    servoBusuk.write(90);

    delay(2000);

    Serial.println("TELUR BUSUK DIBUANG");

    return;
  }
  else
  {
    statusTelur = "TELUR AMAN";
  }

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print(statusTelur);

  lcd.setCursor(0,1);
  lcd.print("Lux:");
  lcd.print(lux,1);

  Serial.print("Lux = ");
  Serial.print(lux);
  Serial.print(" -> ");
  Serial.println(statusTelur);

  delay(2000);

  //=================================
  // MENUJU LOADCELL
  //=================================

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Ke Loadcell");

  conveyorRun();

  delay(2200);

  conveyorStop();

  delay(5000);

  //=================================
  // PEMBACAAN BERAT
  //=================================

  berat = scale.get_units(15);

  if(berat > 55)
  {
    statusBerat = "BESAR";

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TELUR BESAR");

    servoBerat.write(180);
    delay(2000);

    servoBerat.write(110);
    delay(1000);
  }
  else
  {
    statusBerat = "KECIL";

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TELUR KECIL");

    servoBerat.write(0);
    delay(2000);

    servoBerat.write(110);
    delay(1000);
  }

  //=================================
  // LCD HASIL AKHIR
  //=================================

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print(statusTelur);

  lcd.setCursor(10,0);
  lcd.print((int)lux);

  lcd.setCursor(0,1);
  lcd.print(statusBerat);

  lcd.setCursor(7,1);
  lcd.print(berat,1);
  lcd.print("g");

  //=================================
  // SERIAL MONITOR
  //=================================

  Serial.print("Berat = ");
  Serial.print(berat);
  Serial.print(" g -> ");
  Serial.println(statusBerat);

  delay(5000);
}

//=================================================
// FUNGSI MOTOR
//=================================================

void conveyorRun()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  analogWrite(ENA, 90);
}

void conveyorStop()
{
  analogWrite(ENA, 0);
}
