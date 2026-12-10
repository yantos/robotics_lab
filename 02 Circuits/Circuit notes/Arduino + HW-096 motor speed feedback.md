---
tags:
  - circuit
---
L298N## Modules and Components

| Component |
| --- |
| [[Arduino - Uno R3 (Edubotics)]] |
| [[Breadboard - PRT-12046]] |
| [[IR Line Tracking Sensor - HW-096]] |
| [[Motor driver - L298N]] |
| [[DC Motor - TFK-280SA-22125]] |
| [[DC Power Supply - SPS-C3010]] |

## Circuits and diagrams

The Arduino reads one HW-096 digital output on D2 and controls the motor through L298N channel A. USB powers the Arduino; the bench supply powers the motor driver. The grounds are common. The HW-096 controller is powered from the Uno's 3.3 V pin: in testing, this sensor only operated reliably at 3.3 V and behaved erratically at 5 V. The L298N logic receives 5 V from the Uno.

![[EX003 - motor speed feedback wiring.svg]]

### Connections

| From | To | Purpose |
| --- | --- | --- |
| Arduino 3.3V | Breadboard 3.3 V rail | HW-096 sensor power (observed working voltage) |
| Arduino 5V | Breadboard 5 V rail | L298N logic power |
| Arduino GND | Breadboard − rail | Shared ground reference |
| HW-096 VCC / GND | +3.3 V / common GND | Sensor power |
| HW-096 selected channel OUT | Arduino D2 | Sensor edge input (interrupt) |
| Arduino D9 | L298N ENA | Motor enable / PWM |
| Arduino D7 / D8 | L298N IN1 / IN2 | Direction |
| Arduino 5V | L298N 5V logic input | Driver logic power |
| Bench supply +6 V | L298N motor supply input | Motor power |
| Bench supply negative | Common GND | Shared reference |
| L298N OUT1 / OUT2 | DC motor | Motor output |

For the recorded channel-A setup, ENA is connected to D9 with its jumper removed. The L298N 5V-EN regulator jumper is removed when using Arduino 5 V for driver logic. Keep the sensor's 3.3 V rail separate from the L298N's 5 V logic rail. Follow the silk-screen labels on the individual board.

### Sensor target

The sensor head is intended to detect changing reflectance from the rotating target. The current attempt uses the perforated flywheel; its 20 holes are only a provisional pulses-per-revolution value until the sensor gives one clean counted edge per hole. A stationary surface should produce a stable logic level and no continuing pulse count.

## Photos and Screenshots

![[IMG_8441.jpg]]
The whole experiment
