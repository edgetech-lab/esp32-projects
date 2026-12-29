# Learn PCB design from zero

The plant that waters itself, as a real board instead of loose wires. 80 x 60 mm, 2 layers, only big parts with long legs.
[Watch the full video](https://youtu.be/dK_TswUwYlY)

| Step | In the video |
|---|---|
| What connects to what (the map) | [2:18](https://youtu.be/dK_TswUwYlY?t=138) |
| How big is each part | [3:37](https://youtu.be/dK_TswUwYlY?t=217) |
| Where each part sits | [4:34](https://youtu.be/dK_TswUwYlY?t=274) |
| Drawing the copper lines | [5:40](https://youtu.be/dK_TswUwYlY?t=340) |
| Two layers and vias | [6:40](https://youtu.be/dK_TswUwYlY?t=400) |
| Ground | [7:23](https://youtu.be/dK_TswUwYlY?t=443) |
| The rules check | [8:18](https://youtu.be/dK_TswUwYlY?t=498) |
| Ordering the board | [9:07](https://youtu.be/dK_TswUwYlY?t=547) |
| Soldering and first power on | [10:02](https://youtu.be/dK_TswUwYlY?t=602) |

| File | What it is |
|---|---|
| [kicad-project](kicad-project) | The KiCad project (made with KiCad 7). Open `plant-board.kicad_pro` |
| [factory-files.zip](factory-files.zip) | Gerber and drill files. Upload this zip on the website of a PCB factory |
| [parts-list.csv](parts-list.csv) | Every part that you solder |
| [schematic.pdf](schematic.pdf) | The map of the circuit |
| [print-on-paper-100-percent.pdf](print-on-paper-100-percent.pdf) | Print it at 100 % and push the real parts through the paper before you order |

## Before you order: read this

- This board passes KiCad's design rules check with 0 errors, **but it has not been manufactured and tested yet.** Treat it as version one.
- **Measure your ESP32 board.** The two rows of holes are **25.4 mm** apart (middle to middle), for a 30 pin board. Some ESP32 boards are narrower.
- **Read the names on your screen.** This board expects **GND, VCC, SCL, SDA** in this order. Some screens start with VCC.
- Print the paper version at 100 %. The board edge must measure exactly 80 mm x 60 mm.

## Also needed

- ESP32 dev board with 30 pins, and a USB data cable
- 0.96 inch OLED screen, 128 x 64, SSD1306, I2C
- Capacitive soil moisture sensor
- 3 to 6 V mini water pump and a hose
- 3 AA batteries with a holder
- 4 screws or stands, M3

## Factory settings

2 layers, 1.6 mm thick, green, everything else as it is.

## Which pin does what

| Part | ESP32 |
|---|---|
| Soil sensor | GPIO 34 |
| Screen | SDA to GPIO 21, SCL to GPIO 22 |
| LED | GPIO 4, with the 220 ohm resistor |
| Button | GPIO 18, to GND |
| Pump | GPIO 19 to the gate of the MOSFET |

These are the same pins as in our ESP32 course, so the same program runs on the board: [7_plant_wifi](../learn-esp32-from-zero/7_plant_wifi/7_plant_wifi.ino).

## First power on

1. Leave the battery and the USB cable off.
2. Set a multimeter to beep and touch plus and minus of the battery terminal. It must not keep beeping.
3. Then plug in USB, and connect the battery last. Check plus and minus twice.
