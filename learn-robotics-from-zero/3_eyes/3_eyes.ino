// Robot, step 3: see the wall and stop. HC-SR04P on 3.3 V: TRIG 18, ECHO 19
#define L1 25
#define L2 26
#define R1 32
#define R2 33
#define TRIG 18
#define ECHO 19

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

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  int d = distance();
  Serial.println(d);
  if (d > 25) drive(180, 165);
  else drive(0, 0);
  delay(50);
}
