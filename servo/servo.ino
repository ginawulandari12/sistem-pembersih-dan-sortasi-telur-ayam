#include <Servo.h>

Servo servoKu; // Membuat objek servo

void setup() {
  servoKu.attach(9); // Pin sinyal servo dihubungkan ke pin 9
}

void loop() {

  // Servo ke sudut 0 derajat
  servoKu.write(0);
  delay(2000);

  // Servo ke sudut 45 derajat
  servoKu.write(45);
  delay(2000);

  // Servo ke sudut 90 derajat
  servoKu.write(90);
  delay(2000);

  // Servo ke sudut 135 derajat
  servoKu.write(135);
  delay(2000);

  // Servo ke sudut 180 derajat
  servoKu.write(180);
  delay(2000);
}
