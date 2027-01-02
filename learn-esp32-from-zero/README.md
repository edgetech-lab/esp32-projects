# Learn ESP32 from zero

A plant that checks its own soil, waters itself, and shows up on your phone.
[Watch the full video](https://youtu.be/v4l3HaD87Kg)

| Program | What it does | Chapter |
|---|---|---|
| [1_blink](1_blink/1_blink.ino) | Blinks the blue light on the board | [6:18](https://youtu.be/v4l3HaD87Kg?t=378) |
| [2_led](2_led/2_led.ino) | Blinks your own LED | [8:11](https://youtu.be/v4l3HaD87Kg?t=491) |
| [3_button](3_button/3_button.ino) | A button turns the LED on | [10:32](https://youtu.be/v4l3HaD87Kg?t=632) |
| [4_soil](4_soil/4_soil.ino) | Reads how wet the soil is | [12:28](https://youtu.be/v4l3HaD87Kg?t=748) |
| [5_pump](5_pump/5_pump.ino) | Runs the pump when the soil is dry | [14:56](https://youtu.be/v4l3HaD87Kg?t=896) |
| [6_screen](6_screen/6_screen.ino) | Shows the number on an OLED screen | [17:41](https://youtu.be/v4l3HaD87Kg?t=1061) |
| [7_plant_wifi](7_plant_wifi/7_plant_wifi.ino) | The finished plant, with a page on your phone | [19:27](https://youtu.be/v4l3HaD87Kg?t=1167) |
| [8_many_plants](8_many_plants/8_many_plants.ino) | Waters many plants, each with its own sensor and valve | [Extra, explained below](#extra-many-plants-one-esp32) |

## Parts

- ESP32 dev board (30 pins) and a USB data cable
- Breadboard and jumper wires
- LED, 220 ohm resistor, 10 kilo-ohm resistor
- Push button
- Capacitive soil moisture sensor
- 3 to 6 V mini water pump, hose and a glass of water
- IRLZ44N MOSFET and a 1N4007 diode
- 3 AA batteries with a holder
- 0.96 inch OLED screen, 128 x 64, SSD1306, I2C

## Wiring

| Part | Connect |
|---|---|
| LED | GPIO 4 to the 220 ohm resistor, resistor to the long leg, short leg to GND |
| Button | One side to GPIO 18, other side to GND |
| Soil sensor | VCC to 3V3, GND to GND, AOUT to GPIO 34 |
| MOSFET | Gate to GPIO 19, 10 kilo-ohm from gate to GND, source to GND, drain to pump minus |
| Pump | Plus to battery plus |
| Diode | Across the pump, with the stripe on the pump's plus side |
| Batteries | Minus to GND of the ESP32 (shared ground) |
| OLED | VCC to 3V3, GND to GND, SDA to GPIO 21, SCL to GPIO 22 |

## Extra: many plants, one ESP32

This one is not in the video. Every plant gets its own soil sensor and its own valve (or pump).

| Plant | Soil sensor AOUT | MOSFET gate |
|---|---|---|
| 1 | GPIO 34 | GPIO 19 |
| 2 | GPIO 35 | GPIO 25 |
| 3 | GPIO 32 | GPIO 26 |

Every pump or DC valve needs its own MOSFET, 10 kilo-ohm resistor and diode, wired like the pump above.

**How the code works**

1. `SOIL` is a list of sensor pins. `VALVE` is a list of valve pins. The first pin in both lists belongs to plant 1, the second to plant 2, and so on.
2. A computer counts from 0. So `SOIL[0]` is the first sensor (pin 34) and `SOIL[1]` is the second (pin 35).
3. The `for` line in `loop()` repeats the same steps for every plant: `plant` is 0, then 1, then 2.
4. The steps are: read the sensor of this plant, and if the soil is dry, open its valve for 2 seconds.
5. `tries` counts how often a plant got water and stayed dry. After 5 times the program stops watering it: the water is empty, or the sensor is loose.

**Add a plant:** write one more pin in each list.

- Sensors can also use GPIO 33, 36 (marked VP) and 39 (marked VN). Stay with 32 to 39: the other analog pins stop working while Wi-Fi is on.
- Valves can also use GPIO 27, 23 and 13.

**Solenoid valves**

- **DC valve:** it needs its own power supply, often 12 V (read the label). Join the minus of that supply to GND of the ESP32. Never connect 12 V to an ESP32 pin.
- **24 V AC garden valve:** use a relay board instead of the MOSFET. If your relay clicks on LOW, swap HIGH and LOW in the `VALVE_OPEN` line.

**Test it without water first.** Open the Serial Monitor at 115200, put the other sensors in wet soil and hold one in the air. Only its valve should click.

The program compiles for the ESP32, and its logic passed a test with pretend plants on a computer. We have not run it with real valves yet.

## Change these for your own plant

- **Library:** programs 6 and 7 need **Adafruit SSD1306**. In the Library Manager, choose *Install all*.
- **Wi-Fi:** in `7_plant_wifi`, write your own Wi-Fi name and password. The ESP32 needs 2.4 GHz Wi-Fi.
- **Soil numbers:** 2800 (dry) and 1300 (wet) are examples. Measure your own sensor and use your own numbers.

Keep water away from the board and the batteries. Never upload your real Wi-Fi password to the internet.
