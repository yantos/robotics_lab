---
date: 2026-12-06
tags:
  - experiment
  - arduino
  - motor
  - sensor
status: in process
---
## Question

Can both HC-89 sensors detect the flywheel slots when installed, and what causes the intermittent response on one side?

## Prediction

Each sensor should switch as its flywheel slots pass through the optical beam. Counting one falling edge per slot should give 20 events per revolution, as observed on a single wheel in [[EX003 - rotary encoder]].

## Bench Equipment

- Two [[Optical Slot Sensor - HC-89 Interrupt Sensor|HC-89 optical slot sensors]]
- Two motors with perforated flywheels
- [[Arduino - Uno R3 (Edubotics)]]
- [[Multimeter - UT890D+]]

## Setup

The two sensors sit beside their respective flywheels. The dual-input diagnostic sketch reads the left signal on Arduino D2 and the right signal on D3.

## Procedure

1. Checked the wiring and continuity and compared supply and signal voltages between the two sides.
2. Swapped the sensor boards to compare their behaviour in the mounted positions.
3. Checked both boards on the bench by blocking and unblocking the optical path. Measured the output at 5 V and 3.3 V supply.
4. Adjusted the sensors vertically relative to the flywheels and observed the switching response.

## Code

[TEST_HC89_LnR.ino](../../03%20Code/Arduino%20IDE/TEST_HC89_LnR/TEST_HC89_LnR.ino) prints the two input states every 200 ms at 9600 baud. It samples logic levels for troubleshooting. Pulse counting requires an edge-counting sketch.

## Measurements and observations

Both HC-89 boards switched on the bench. The measured output levels were:

| Supply | Optical path unblocked | Optical path blocked |
| --- | ---: | ---: |
| 5 V | 3.5 V | 0.16 V |
| 3.3 V | 1.9 V | 0.16 V |

## Analysis

The wiring, continuity and voltage comparisons and the board swap helped narrow the fault to the mounted setup. Pressing on the board changed the sensor's height relative to the flywheel. That moved the optical beam into and out of the path of the perforations, causing the flicker that initially looked like intermittent power.

## Troubleshooting

One sensor fitting sloped upwards and away from its flywheel, while the opposite fitting sloped downwards. The reason for the opposing slopes is unknown.

Cable ties initially held both sensors at a working height. The left-side tie, as viewed in the troubleshooting photo, was later removed because the arrangement was rubbing on the flywheel. The right-side tie was retained.

## Conclusion

Both modules worked on the bench, and adjusting the vertical optical alignment restored switching in the mounted setup. The latest mounting arrangement has a tie on the right only.

## Limitations

Switching was observed during troubleshooting. Pulse count accuracy, performance at speed and mounting stability in the latest arrangement still need validation.

## Lessons

Compare bench and mounted behaviour when board movement changes the signal. A small change in sensor height can mimic an intermittent electrical fault.

## Next session

- With motor power off and the sensors powered, turn each flywheel exactly one revolution by hand. Verify 20 counted falling edges per wheel, using the same counting convention as EX003.
- Run both motors up to their maximum intended speed and check for missed or extra events, vibration-related dropouts and flywheel rubbing.
- Run both motors for several minutes, then recheck sensor position, clearance and the one-revolution count on each side.

[HC89 Fault Tests](chatgpt-conversation://6b152fc2-30a8-83ed-9bf1-8efb691c15ba)
