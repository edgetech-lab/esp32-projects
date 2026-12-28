// Robot, step 1: our own command drive(left, right). Plus = forward, minus = backward, 0 = stop.
// DRV8833: IN1 25, IN2 26 (left motor), IN3 32, IN4 33 (right motor). Shared ground!
#define L1 25
#define L2 26
#define R1 32
#define R2 33

void drive(int left, int right) {
  analogWrite(L1, left > 0 ? left : 0);
  analogWrite(L2, left < 0 ? -left : 0);
  analogWrite(R1, right > 0 ? right : 0);
  analogWrite(R2, right < 0 ? -right : 0);
}

void setup() {
  drive(180, 180);
  delay(1000);
  drive(0, 0);
}

void loop() {
}
