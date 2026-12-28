// Robot, step 2: turn, and drive straight (change 165 until YOUR robot follows a line on the floor)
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
  drive(180, 165);     // straight
  delay(2000);
  drive(-180, 165);    // spin left on the spot
  delay(500);
  drive(0, 0);
}

void loop() {
}
