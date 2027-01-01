# Learn electronics from zero

A cookie jar that screams when somebody opens it. No code and no computer, only seven kinds of small parts on a breadboard.
Video: [If I Had to Learn Electronics From Zero in 2027, I'd Build This](https://youtu.be/LsPYtZlOAac)

![The finished wiring on the breadboard](wiring.jpg)

## How it works

1. The light sensor and the knob share the 4.5 V of the battery. The wire between them is "the middle".
2. Jar closed: it is dark, the middle is about 0.2 V, and nothing happens.
3. Jar open: light falls in, the middle jumps to about 4 V.
4. The middle opens the gate of the transistor. The transistor switches the LEDs and the buzzer on.
5. The capacitor keeps the middle high for a few more seconds after the lid is closed.

## Parts

| Part | How many | Note |
|---|---|---|
| AA battery with a holder for 3 | 3 | 4.5 V together |
| Breadboard, 30 rows, and jumper wires | 1 | |
| LDR (photoresistor) | 1 | a few thousand ohms in light, up to 1 million in the dark |
| 2N7000 transistor | 1 | N-channel MOSFET |
| Red LED | 2 | |
| Resistor 220 ohm | 2 | one for each LED (red, red, brown) |
| Active buzzer, 3 to 5 V | 1 | "active" is important, a passive one only clicks |
| Potentiometer 100 kilo-ohm | 1 | the knob |
| Resistor 1 kilo-ohm | 1 | protects the light sensor (brown, black, red) |
| Resistor 47 kilo-ohm | 1 | only for the first version, before the knob |
| Capacitor 100 uF, 10 V or more | 1 | the stripe marks the minus leg |
| Short black tube | 1 | goes around the light sensor |

## Wiring

Letters are the rows of the breadboard, numbers are the columns.

| Part | Holes | Extra wire |
|---|---|---|
| Battery | plus to the red line, minus to the blue line | |
| Light sensor | e3 and e4 | a4 to the red line |
| Knob | e6, e7, e8 | a8 to the blue line |
| 1 kilo-ohm | b3 to b7 | |
| Capacitor | plus e10, minus (stripe) e11 | a11 to the blue line |
| 2N7000, flat side towards you | source e13, gate e14, drain e15 | a13 to the blue line |
| Signal | | d3 to d10, c10 to c14 |
| LED 1 | long leg e18, short leg e19 | 220 ohm from b18 to the red line |
| LED 2 | long leg e21, short leg e22 | 220 ohm from b21 to the red line |
| Drain | | c15 to c19, d19 to d22, b22 to b28 |
| Buzzer | plus e25, other leg e28 | a25 to the red line |

Build it in small steps: first one LED with its resistor, then the light sensor, then the transistor, then the buzzer. Test after every step.

## If it doesn't work

- LED dark? Turn it around. The long leg goes to plus.
- Count the holes again. One hole to the left is the most common mistake.
- Look at the picture of the legs in the datasheet of your transistor. A BS170, for example, has a different order.
- Turn the knob slowly from one end to the other.
- The alarm never stops? The light sensor sees the red LEDs. Put the black tube on it.

## Good to know

- **The numbers come from calculation and a circuit simulation. This build has not been tested with real parts yet.** Your values will be a little different.
- About 45 mA flow while the alarm is on, and almost nothing while the jar is closed.
- Use AA batteries only, never a wall socket. Keep batteries and small parts away from food and from small children.
- No parts at home? Try the circuit in a free simulator: https://www.falstad.com/circuit
