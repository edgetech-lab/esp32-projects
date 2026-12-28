// Robot, step 4: the neck. Servo signal on GPIO 13, red to 5 V, brown to ground
#define NECK 13

void look(int angle) {
  int pulse = map(angle, 0, 180, 500, 2400);
  for (int i = 0; i < 25; i++) {
    digitalWrite(NECK, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(NECK, LOW);
    delay(18);
  }
}

void setup() {
  pinMode(NECK, OUTPUT);
}

void loop() {
  look(150);
  delay(500);
  look(30);
  delay(500);
  look(90);
  delay(1000);
}
