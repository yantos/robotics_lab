---
experiments: "[[EX002 - Motor driver test - single motor]]"
---
Modules and ## Components

| [[Arduino - Uno R3 (Edubotics)]] |
| :------------------------------- |
| [[Motor driver - L298N]]         |
| [[DC Motor - TFK-280SA-22125]]   |
| [[Breadboard - PRT-12046]]       |
|                                  |
## Circuits and diagrams

**Power connections**
- Arduino receives 5V power via USB.
- Arduino 5V powers the L298N logic circuitry.
- Bench supply provides 6V motor power to L298N.
- Arduino, L298N and bench supply share common GND.

![[2026-11-28 - first motor test - wiring diagram.svg]]
**Driver Module configuration**
The L298N contains an H-bridge circuit that allows us to reverse the voltage across the motor
without physically swapping its wires.
- All three jumpers (5V-EN, ENA, ENB) removed (see below).
- Motor L connected to OUT1 and OUT2.
- ENB, IN3 and IN4 grounded to disable channel B.
![[L298N_jumper_configuration.svg]]

## Photos and Screenshots

![[IMG_8426.jpg|400]]
Arduino wiring - n.b., breadboard common gnd goes to spare gnd on Arduino

![[IMG_8425.jpg|400]]
L298N wiring b- n.b., there are two gnd jumpers in the module's gnd input - one from the power supply and one from the Arduino

![[IMG_8424.jpg]]
The whole magnificent animal in action