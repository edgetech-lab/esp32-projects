// Chapter 5: our own LED. GPIO 4 -> 220 ohm -> LED long leg, short leg -> GND
#define LED 4

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(1000);
  digitalWrite(LED, LOW);
  delay(1000);
}
