// Learn ESP32 From Zero: the finished plant that waters itself (Edge Tech Lab)
// Uses millis() for every wait, so the phone page never freezes.
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_SSD1306.h>

#define HEART 2      // blue light on the board: blinks while the program runs
#define LED 4        // thirsty light
#define BUTTON 18    // water now button, to GND
#define PUMP 19      // MOSFET gate
#define SOIL 34      // soil sensor AOUT

const char* WIFI_NAME = "MyWiFi";        // your 2.4 GHz Wi-Fi
const char* WIFI_PASS = "password";
const int DRY = 2800, WET = 1300;        // your own sensor numbers
const int THIRSTY = 30;                  // water below this percent
const unsigned long PUMP_MS = 2000, SOAK_MS = 10000;
const int MAX_TRIES = 5;                 // stop if watering changes nothing (empty tank, loose sensor)

WebServer server(80);
Adafruit_SSD1306 oled(128, 64, &Wire);
int wet = 0, tries = 0;
bool pumping = false;
unsigned long pumpStart = 0, pumpEnd = 0, lastRead = 0;

void startPump() {
  if (pumping) return;
  pumping = true;
  pumpStart = millis();
  digitalWrite(PUMP, HIGH);
}

void showPage() {
  String page = "<meta name=viewport content='width=device-width'>";
  page += "<style>body{font-family:sans-serif;text-align:center}h2{font-size:90px;margin:20px;color:#12924a}";
  page += "a{display:block;margin:30px;padding:24px;border-radius:18px;background:#1f7fe0;color:#fff;font-size:26px;text-decoration:none}</style>";
  page += "<h1>My plant</h1>";
  page += "<h2>" + String(wet) + "%</h2>";
  page += "<a href='/water'>Water now</a>";
  server.send(200, "text/html", page);
}

void waterNow() {
  tries = 0;
  startPump();
  server.sendHeader("Location", "/");    // go back to the main page
  server.send(303);
}

void setup() {
  digitalWrite(PUMP, LOW);
  pinMode(PUMP, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(HEART, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  Serial.begin(115200);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  WiFi.begin(WIFI_NAME, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000) delay(500);   // no Wi-Fi? the plant still gets water
  Serial.println(WiFi.localIP());

  server.on("/", showPage);
  server.on("/water", waterNow);
  server.begin();
}

void loop() {
  server.handleClient();
  unsigned long now = millis();
  digitalWrite(HEART, (now / 500) % 2);

  if (digitalRead(BUTTON) == LOW) { tries = 0; startPump(); }

  if (pumping && now - pumpStart >= PUMP_MS) {
    digitalWrite(PUMP, LOW);
    pumping = false;
    pumpEnd = now;
  }

  if (now - lastRead >= 500) {
    lastRead = now;
    wet = constrain(map(analogRead(SOIL), DRY, WET, 0, 100), 0, 100);
    digitalWrite(LED, wet < THIRSTY ? HIGH : LOW);
    if (wet >= THIRSTY) tries = 0;
    if (wet < THIRSTY && !pumping && tries < MAX_TRIES && now - pumpEnd >= SOAK_MS) { tries++; startPump(); }

    oled.clearDisplay();
    oled.setTextColor(WHITE);
    oled.setTextSize(2);
    oled.setCursor(4, 2);
    oled.print("Soil");
    oled.setTextSize(5);
    oled.setCursor(10, 26);
    oled.print(String(wet) + "%");
    oled.display();
  }
}
