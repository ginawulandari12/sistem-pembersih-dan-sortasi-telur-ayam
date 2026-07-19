// Pin Driver L298N
int ENA = 9;
int IN1 = 8;
int IN2 = 7;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Arah motor
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void loop() {

  // PWM dari 0 sampai 255
  for (int pwm = 0; pwm <= 255; pwm += 25) {

    analogWrite(ENA, pwm);

    // Perkiraan tegangan output
    float tegangan = (pwm / 255.0) * 12.0;

    Serial.print("PWM : ");
    Serial.print(pwm);

    Serial.print("   Tegangan Output : ");
    Serial.print(tegangan);
    Serial.println(" V");

    delay(3000);
  }

  // Motor berhenti
  analogWrite(ENA, 0);

  while(1);
}
