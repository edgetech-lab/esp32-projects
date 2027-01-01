# Edge Tech Lab: ESP32 and electronics projects

The code from our YouTube videos. Every project starts from zero, and every step is its own small program.

| Project | What you build | Video |
|---|---|---|
| [Learn ESP32 from zero](learn-esp32-from-zero) | A plant that checks its own soil and waters itself | [Watch](https://youtu.be/v4l3HaD87Kg) |
| [Learn robotics from zero](learn-robotics-from-zero) | A robot that sees a wall and picks the free way | [Watch](https://youtu.be/RKS4ZbF-M2E) |
| [Learn PCB design from zero](learn-pcb-design-from-zero) | The same plant as a real circuit board (KiCad project and factory files) | [Watch](https://youtu.be/dK_TswUwYlY) |
| [Learn electronics from zero](learn-electronics-from-zero) | A cookie jar alarm without any code (parts list and wiring plan) | [Watch](https://youtu.be/LsPYtZlOAac) |
| [Learn STM32 from zero](learn-stm32-from-zero) | A box that opens only for your secret knock (Black Pill, STM32CubeIDE) | Soon |
| [Learn circuit repair from zero](learn-circuit-repair-from-zero) | One-page cheat sheet: every part on a board, how it dies and how to test it | Soon |

## How to use the ESP32 code

1. Press the green **Code** button at the top of this page, then **Download ZIP**. Unzip it.
2. Install the [Arduino IDE](https://www.arduino.cc/en/software).
3. Open **File > Preferences** and paste this into *Additional boards manager URLs*:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
4. Open **Tools > Board > Boards Manager**, search for `esp32`, and install **esp32 by Espressif Systems**.
5. Open a program (the `.ino` file), choose **ESP32 Dev Module** and your port, and press Upload.

All programs compile with version 4.0.0 of the ESP32 boards package.

More from us: [YouTube](https://www.youtube.com/@EdgeTechLab) | [edgetechlab.in](https://edgetechlab.in)
