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

## Change these for your own plant

- **Library:** programs 6 and 7 need **Adafruit SSD1306**. In the Library Manager, choose *Install all*.
- **Wi-Fi:** in `7_plant_wifi`, write your own Wi-Fi name and password. The ESP32 needs 2.4 GHz Wi-Fi.
- **Soil numbers:** 2800 (dry) and 1300 (wet) are examples. Measure your own sensor and use your own numbers.

Keep water away from the board and the batteries. Never upload your real Wi-Fi password to the internet.
