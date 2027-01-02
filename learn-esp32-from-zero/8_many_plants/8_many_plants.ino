// Extra, not in the video: many plants, one ESP32.
// Every plant has its own soil sensor and its own valve (or pump).
// To add a plant, add one pin to each list. Nothing else changes.

const int SOIL[]  = { 34, 35, 32 };     // soil sensors: plant 1, plant 2, plant 3
const int VALVE[] = { 19, 25, 26 };     // MOSFET gates: plant 1, plant 2, plant 3
const int PLANTS  = sizeof(SOIL) / sizeof(SOIL[0]);   // counts the plants for you

const int VALVE_OPEN = HIGH, VALVE_SHUT = LOW;   // relay board that clicks on LOW? Swap HIGH and LOW

const int DRY = 2800, WET = 1300;       // your own sensor numbers, from 4_soil
const int THIRSTY = 30;                 // water below this percent
const int WATER_MS = 2000;              // how long a valve stays open
const int WAIT_MS = 10000;              // pause after each round, so the water can sink in
const int MAX_TRIES = 5;                // still dry after 5 times? Empty tank or loose sensor: stop

int tries[PLANTS];                      // one counter for each plant, all start at 0

// How wet is this plant? 0 = dry, 100 = wet
int readWet(int plant) {
  int raw = analogRead(SOIL[plant]);
  return constrain(map(raw, DRY, WET, 0, 100), 0, 100);
}

// Open the valve of this plant for a moment, then shut it again
void water(int plant) {
  digitalWrite(VALVE[plant], VALVE_OPEN);
  delay(WATER_MS);
  digitalWrite(VALVE[plant], VALVE_SHUT);
}

void setup() {
  Serial.begin(115200);
  for (int plant = 0; plant < PLANTS; plant++) {
    pinMode(VALVE[plant], OUTPUT);
    digitalWrite(VALVE[plant], VALVE_SHUT);
  }
}

void loop() {
  for (int plant = 0; plant < PLANTS; plant++) {   // the same steps for every plant
    int wet = readWet(plant);
    Serial.printf("Plant %d: %d%%\n", plant + 1, wet);

    if (wet >= THIRSTY) {
      tries[plant] = 0;                 // wet enough, nothing to do
    } else if (tries[plant] < MAX_TRIES) {
      tries[plant]++;
      water(plant);
    } else {
      Serial.printf("Plant %d: stopped. Check the water and the sensor, then press EN.\n", plant + 1);
    }
  }
  delay(WAIT_MS);
}
