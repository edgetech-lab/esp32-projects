// Robot, step 6: drive it with your phone. Join the Wi-Fi "MyRobot" (password robot1234), open http://192.168.4.1
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
bool automatic = false;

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

void go(int left, int right) {
  automatic = false;
  drive(left, right);
  showPage();
}

void showPage() {
  String page = "<meta name='viewport' content='width=device-width'><style>a{display:inline-block;margin:8px;padding:24px;font:700 24px sans-serif;background:#f26a1b;color:#fff;border-radius:16px;text-decoration:none}body{text-align:center}</style>";
  page += "<h1>My robot</h1>";
  page += "<a href='/forward'>Forward</a><br>";
  page += "<a href='/left'>Left</a><a href='/stop'>Stop</a><a href='/right'>Right</a><br>";
  page += "<a href='/auto'>Auto</a>";
  server.send(200, "text/html", page);
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(NECK, OUTPUT);
  look(90);
  WiFi.softAP("MyRobot", "robot1234");
  server.on("/", showPage);
  server.on("/forward", []() { go(180, 165); });
  server.on("/left", []() { go(-150, 150); });
  server.on("/right", []() { go(150, -150); });
  server.on("/stop", []() { go(0, 0); });
  server.on("/auto", []() { automatic = true; showPage(); });
  server.begin();
}

void think() {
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

void loop() {
  server.handleClient();
  if (automatic) think();
}
