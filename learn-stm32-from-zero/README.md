# Learn STM32 from zero

A wooden box that opens only for your secret knock. Board: Black Pill with the STM32F411CEU6.
Video: [Edge Tech Lab on YouTube](https://www.youtube.com/@EdgeTechLab)

![The finished wiring on the breadboard](wiring.jpg)

## How it works

1. A piezo disc under the lid turns a knock into a voltage.
2. Two resistors and two diodes keep that voltage safe for the chip (20 V at the disc, less than 4 V at the pin).
3. The ADC turns the voltage into a number. Above 600 it counts as a knock.
4. The code saves the gaps between the knocks and compares them in percent of the longest gap. Slow or fast does not matter.
5. Right rhythm: the servo pulls the hook back for 5 seconds.
6. Press KEY, wait for the blue light, and knock a new secret. It is saved in flash, so it stays without power.

The first secret is: knock, knock, (long gap) knock, knock, knock.

## Files

| File | What it is |
|---|---|
| `main.c` | the whole program, with the part that CubeMX writes for you at the end |
| `knock.h` | the rhythm logic, no hardware inside |
| `test_knock.c` | a test for your computer: `gcc test_knock.c -o test && ./test` |

## Set up the chip (STM32CubeMX)

| Where | Setting |
|---|---|
| MCU Selector | STM32F411CEU6 |
| System Core > SYS | Debug: Serial Wire |
| PC13 | GPIO_Output (blue light, on when the pin is low) |
| PA0 | GPIO_EXTI0, falling edge, pull-up, EXTI line0 interrupt on (KEY button) |
| PA1 | ADC1_IN1, sampling time 480 cycles (knock sensor) |
| PB6 | TIM4 channel 1, PWM Generation, prescaler 15, period 19999 (servo) |
| Project Manager | Toolchain: STM32CubeIDE, then Generate Code |

Then copy `knock.h` into `Core/Inc`, and copy the parts between the `USER CODE` comments of this `main.c` into your own `main.c`.

## Parts

| Part | How many | Note |
|---|---|---|
| Black Pill, STM32F411CEU6 | 1 | |
| ST-Link V2 | 1 | the programmer |
| Piezo disc, 27 mm, with wires | 1 | |
| Resistor 1 megaohm | 1 | drains the disc |
| Resistor 47 kilo-ohm | 1 | limits the current |
| Diode 1N4148 | 2 | the guard |
| Servo SG90 | 1 | |
| Capacitor 470 uF, 16 V | 1 | the stripe marks the minus leg |
| Breadboard and jumper wires | 1 | |
| Small box with a lid, a hook, a strip of soft foam | 1 | |

## Wiring

Letters are the rows of the breadboard, numbers are the columns. The Black Pill sits across the middle, its first 5V pin in column 1, USB on the left.

| From | To |
|---|---|
| 3V3 (a20) | lower red line |
| G (a19) | lower blue line |
| 5V (j1) | upper red line |
| G (j2) | upper blue line |
| Disc, red wire | e28 |
| Disc, black wire | lower blue line |
| 1 megaohm | a28 to the lower blue line |
| 47 kilo-ohm | c28 to c24 |
| Diode 1 | b24 to the lower red line, stripe at the red line |
| Diode 2 | lower blue line to a24, stripe at row 24 |
| Signal wire | e24 to j14 (pin A1) |
| Servo, orange | a14 (pin B6) |
| Servo, red and brown | upper red line and upper blue line |
| 470 uF | across the upper lines, stripe at the blue line |

**Never join the two red lines.** The lower one is 3.3 V, the upper one is 5 V.

ST-Link: 3.3V to 3V3, GND to GND, SWDIO to DIO, SWCLK to SCK. When USB powers the board, take the 3.3V wire off.

## If it doesn't work

- The computer can't find the chip: DIO and SCK are often swapped.
- It doesn't hear you: press the disc flat under the lid, look at `value` in Live Expressions, and lower `LIMIT` in `knock.h`.
- It counts too many knocks: raise `LIMIT` or `ECHO_MS`.
- You changed a pin in CubeMX and nothing happens: click Generate Code again.

## Good to know

The code compiles for the STM32F411 with the ST HAL library, the rhythm logic passes its test on a PC, and the sensor guard was checked in a circuit simulation. It is **not tested on a real board yet**. If you build it, tell us in the comments of the video what you found.

Without power the servo does not move, so keep a second way to open the box, and don't lock anything important in it.
