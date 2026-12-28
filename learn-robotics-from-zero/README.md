# Learn robotics from zero

A robot that drives, sees a wall, looks left and right, and picks the free way all by itself.
[Watch the full video](https://youtu.be/RKS4ZbF-M2E)

| Program | What it does | Chapter |
|---|---|---|
| [1_move](1_move/1_move.ino) | Drives forward for one second | [4:49](https://youtu.be/RKS4ZbF-M2E?t=289) |
| [2_speed](2_speed/2_speed.ino) | Drives straight, then turns | [6:18](https://youtu.be/RKS4ZbF-M2E?t=378) |
| [3_eyes](3_eyes/3_eyes.ino) | Sees a wall and stops | [7:38](https://youtu.be/RKS4ZbF-M2E?t=458) |
| [4_neck](4_neck/4_neck.ino) | Turns the servo left, right and to the middle | [9:37](https://youtu.be/RKS4ZbF-M2E?t=577) |
| [5_brain](5_brain/5_brain.ino) | The whole robot: sees, looks, decides | [10:42](https://youtu.be/RKS4ZbF-M2E?t=642) |
| [6_phone](6_phone/6_phone.ino) | Drive it with your phone, or let it drive itself | [12:08](https://youtu.be/RKS4ZbF-M2E?t=728) |

## Parts

- ESP32 dev board (30 pins) and a USB data cable
- 2 yellow gear motors (TT motor, 1:48) with wheels
- 1 small ball wheel (ball caster)
- DRV8833 motor driver module
- HC-SR04P ultrasonic sensor (the P version works on 3.3 V)
- SG90 micro servo
- 4 AA cells with a holder, for the motors
- Small 5 V USB power bank, for the ESP32
- Jumper wires, and cardboard or a flat plate for the body

## Wiring

| Part | Connect |
|---|---|
| AA batteries | Plus to VM, minus to GND of the driver |
| Left motor | OUT1 and OUT2 |
| Right motor | OUT3 and OUT4 |
| Driver signals | GPIO 25 to IN1, GPIO 26 to IN2, GPIO 32 to IN3, GPIO 33 to IN4 |
| Shared ground | GND of the ESP32 to GND of the driver (do not forget this one) |
| EEP or SLP | To 3V3, if your module needs it |
| Sensor | VCC to 3V3, GND to GND, TRIG to GPIO 18, ECHO to GPIO 19 |
| Servo | Red to 5 V (VIN), brown to GND, orange to GPIO 13 |

## Change these for your own robot

- **Straight line:** two motors are never the same. Change `180, 165` until your robot follows a line on the floor.
- **Turns:** if it turns too far or too little, change `delay(400)` after the turn.
- **One wheel goes backward:** swap the two wires of that motor.
- **Phone:** in `6_phone`, join the Wi-Fi `MyRobot` (password `robot1234`) and open `http://192.168.4.1`.

For the first test, put the robot on a cup so the wheels turn in the air. Some power banks switch off when the current is very low, so test yours first.
