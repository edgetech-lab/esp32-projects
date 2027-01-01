# Learn circuit repair from zero

A one-page cheat sheet: every letter on a circuit board, what the part does, how it dies, and how to test it with a multimeter.
Made for the video *If I Had to Learn Circuit Repair From Zero in 2027, I'd Start Here* (the link comes here when the video is out).

**[Download the cheat sheet as PDF (A4, one page)](cheat-sheet.pdf)**

![Circuit repair cheat sheet](cheat-sheet.jpg)

## Safety first

- Learn on things that run on batteries: a toy, a remote control, a small lamp.
- **Never open a charger, or anything else that plugs into the wall.** The big capacitor inside can hold a dangerous charge, even when it is unplugged. In the video, the charger is opened only as an animation.
- Before every test on this page: battery out, cable out, nothing switched on.

## The letters on the board

| Letter | Part | What it does | How you test it |
|---|---|---|---|
| F | Fuse | dies first, so that nothing burns | beep = good, silence = dead |
| D | Diode | a one-way door, the ring is the way out | diode mode: about 0.6 one way, OL the other way |
| C | Capacitor | a tank that smooths the bumps | flat top, and µF close to the printed number (empty it first) |
| U | Chip | switches, controls, counts | no beep between its two power legs |
| Q | Transistor | a switch with no moving parts | no two legs may beep (touch all three legs together once first) |
| T | Transformer | moves power over a gap and changes the volts | each coil beeps, one coil to the other never |
| L | Coil | keeps electric noise out, stores a little power | beep from one end to the other |
| R | Resistor | lets less current through | lift one leg, ohms = the colored rings or the code |
| J | Socket | the door for the power | wiggle the plug, nothing may cut out |
| S | Button | connects two wires while you press it | beep only while you press |

Two special ones from the charger: a **U with four legs** is often an optocoupler (it sends a signal as light), and the **blue capacitor** across the white border may only be replaced with the same safety type (Y1), never with a normal one.

## The order of every repair

1. **Look first.** Black, cracked, swollen, loose? Look at both sides of the board.
2. **Test along the path of the power.** Socket, fuse and diodes, capacitor, coils and power chip, and the main chip last.
3. **Ask who killed it.** A fuse almost never dies alone. Find the part that killed it before you put in a new one.
4. **Strange numbers?** Lift one leg of the part, so the rest of the board can't fool the meter.

## Read the numbers

| On the part | Means |
|---|---|
| brown, black, orange | 1, 0 and three zeros = 10,000 ohms |
| brown, black, yellow | 1, 0 and four zeros = 100,000 ohms |
| 103 on a tiny black block | 10 and three zeros = 10,000 ohms |
| 472 | 47 and two zeros = 4,700 ohms |
| 4R7 | 4.7 ohms (the R is the point) |
| OL on the meter | no way through |

The test values are typical ones. The datasheet of your part always wins.
