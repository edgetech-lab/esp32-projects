// Chapter 9: OLED. VCC -> 3V3, GND -> GND, SCL -> GPIO 22, SDA -> GPIO 21. Library: Adafruit SSD1306 (install all)
#include <Adafruit_SSD1306.h>
#define SOIL 34

Adafruit_SSD1306 oled(128, 64, &Wire);

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  int raw = analogRead(SOIL);
  int wet = map(raw, 2800, 1300, 0, 100);   // your own dry and wet numbers go here
  wet = constrain(wet, 0, 100);

  oled.clearDisplay();
  oled.setTextSize(5);
  oled.setTextColor(WHITE);
  oled.setCursor(10, 20);
  oled.print(String(wet) + "%");
  oled.display();
  delay(500);
}
