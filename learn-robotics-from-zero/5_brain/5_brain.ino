// Robot, step 5: the whole brain. It drives, sees a wall, looks left and right, and picks the free way.
#define L1 25
#define L2 26
#define R1 32
#define R2 33
#define TRIG 18
#define ECHO 19
#define NECK 13

void drive(int left, int right) {
  analogWrite(L1, left > 0 ? left : 0);
  analogWrite(L2, left < 0 ? -left : 0);
  analogWrite(R1, right > 0 ? right : 0);
  analogWrite(R2, right < 0 ? -right : 0);
}

int distance() {
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long time = pulseIn(ECHO, HIGH, 25000);
  if (time == 0) return 400;   // no echo: all clear
  return time / 58;
}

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
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(NECK, OUTPUT);
  look(90);
}

void loop() {
  if (distance() > 25) {
    drive(180, 165);
  } else {
    drive(0, 0);
    look(150);
    int left = distance();
    look(30);
    int right = distance();
    look(90);
    if (left > right) drive(-180, 165);
    else drive(180, -165);
    delay(400);
    drive(0, 0);
  }
  delay(50);
}
