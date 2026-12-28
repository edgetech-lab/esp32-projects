// Chapter 7: capacitive soil sensor. VCC -> 3V3, GND -> GND, AOUT -> GPIO 34
#define LED 4
#define SOIL 34

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
}

void loop() {
  int raw = analogRead(SOIL);
  Serial.println(raw);
  int wet = map(raw, 2800, 1300, 0, 100);   // your own dry and wet numbers go here
  wet = constrain(wet, 0, 100);

  if (wet < 30) digitalWrite(LED, HIGH);
  else digitalWrite(LED, LOW);
  delay(500);
}
