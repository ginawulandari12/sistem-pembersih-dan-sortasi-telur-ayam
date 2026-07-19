// Motor Konveyor
#define ENA 5
#define IN1 8
#define IN2 9

// Motor Sikat
#define ENB 6
#define IN3 10
#define IN4 11

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  Serial.println("Pembersihan Telur");

  // Konveyor maju
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Sikat berputar
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // PWM motor
  analogWrite(ENA, 120);    // Konveyor lambat
  analogWrite(ENB, 255);   // Sikat cepat

  delay(10000);

  // Stop semua motor
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  while(1);
}
