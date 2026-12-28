// Chapter 8: pump through a MOSFET. Gate -> GPIO 19, 10k gate to GND, source -> GND, drain -> pump minus
#define SOIL 34
#define PUMP 19

void setup() {
  pinMode(PUMP, OUTPUT);
}

void loop() {
  int raw = analogRead(SOIL);
  int wet = map(raw, 2800, 1300, 0, 100);   // your own dry and wet numbers go here
  wet = constrain(wet, 0, 100);

  if (wet < 30) {
    digitalWrite(PUMP, HIGH);
    delay(2000);
    digitalWrite(PUMP, LOW);
    delay(10000);   // let the water sink in
  }
}
