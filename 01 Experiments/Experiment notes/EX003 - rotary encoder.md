---
date: 2026-12-01
tags:
  - experiment
  - arduino
  - motor
  - sensor
status: in process
---
## Question
Can an optical sensor and the Arduino Uno detect flywheel rotation and provide a usable motor-speed estimate through the Serial Monitor?

## Prediction
A sensor aligned with the flywheel slots should produce a countable edge for each slot. The flywheel has 20 slots, so the working value is 20 pulses per revolution (PPR) when counting one selected edge per slot.

## Bench Equipment
- [[Arduino - Uno R3 (Edubotics)]]
- [[IR Line Tracking Sensor - HW-096]]
- [[Optical Slot Sensor - HC-89 Interrupt Sensor]]
- [[Motor driver - L298N]]
- [[DC Motor - TFK-280SA-22125]]
- [[Breadboard - PRT-12046]]
- [[DC Power Supply - SPS-C3010]]
- [[Multimeter - UT890D+]]
- Computer running Arduino IDE and Serial Monitor

## Initial setup: HW-096 reflective sensor
- Circuit and wiring diagram: [[Arduino + HW-096 motor speed feedback]]
- Wiring diagram: [[EX003 - motor speed feedback wiring.svg]]
- HW-096 sensor output connected to Arduino D2, using the Uno external interrupt.
- L298N channel A controlled with ENA on D9, IN1 on D7 and IN2 on D8.
- Motor powered through the L298N from the bench supply. The photo shows a 6.01 V setting and 0.301 A current limit. Arduino is USB-powered; HW-096 is powered from Uno 3.3 V, and L298N logic from Uno 5 V; grounds are shared.
- The HW-096 sensor head was positioned toward the flywheel. Optical contrast seemed enough to obtain a signal associated with motor movement/start-stop, but later edge testing indicated the sensor does not resolve individual holes.

## Updated setup: photoelectric slot sensor
- A photoelectric counter/slot sensor board was used in place of the HW-096. The chip marking was reported as **HC89**; the exact module model is not confirmed (earlier identification as HC2010 was uncertain).
- Its signal output was read on Arduino D2, using the Uno external interrupt. The sensor supply voltage for this run was not recorded.
- The sensor was repositioned above the flywheel so the slots passed cleanly through the U-shaped sensing gap. This alignment produced substantially lower and more plausible counts than the earlier misaligned arrangement.
- With the current sketch counting `FALLING` edges, turning the flywheel by hand through one full revolution produced 20 counts. This verifies 20 counts/revolution for this sensor alignment and interrupt mode.
- The motor was driven through the L298N at PWM 255 (full command); this run was not a PWM ramp or startup-threshold test.

## Procedure
1. Connect the Arduino, photoelectric slot sensor, L298N channel A, motor and bench supply as shown in the circuit note.
2. Upload the serial tachometer sketch and open Serial Monitor at 115200 baud.
3. With the motor off, rotate the flywheel exactly one turn by hand and verify the count-per-revolution value.
4. Run the motor and observe pulse counts and calculated RPM in one-second intervals.
5. For the original HW-096 trial, use the sensor diagnostic sketch over a stationary target to check whether its output remains stable; do not interpret HW-096 transitions as RPM.

## Code
- Tachometer sketch: [[EX003_rotary_encoder_to_serial]] (`PULSES_PER_REV = 20`; counts `FALLING` edges on D2).
- Sensor diagnostic: [[EX003_IR_sensor_callibration]] (prints `digitalRead(D2)` every 100 ms).

## Measurements and observations
- The Arduino sketch uploaded and sent serial output successfully.
- A signal associated with motor start/stop was obtained after using carpet tape to improve the target contrast.
- The flywheel has 20 holes. The sketch was changed to 20 PPR on the assumption that each hole produces one falling edge; subsequent edge testing showed that this assumption is not supported by the HW-096 response.
- The user reports the HW-096 is not detecting the individual holes. The suspected cause is a sensing field that is too wide, so the output may respond to glints/reflections as the wheel moves rather than to discrete holes. This is the user's current interpretation and has not been independently measured.
- When the sensor was calibrated so the controller's indicator light came on, it produced implausibly high counts; one reported sample showed 19,993 pulses and 59,979 reported RPM. These are optical transitions/noise, not valid tachometer readings.
- An earlier run produced implausibly high counts, including counts in the thousands while the sensor faced a stationary black object. Those earlier RPM readings are invalid and are retained below for troubleshooting history.

### Earlier run (invalid; noisy signal)

| Elapsed (ms) | Counted edges in interval | Reported RPM |
| ---: | ---: | ---: |
| 88,000 | 0 | 0.0 |
| 89,000 | 0 | 0.0 |
| 90,000 | 0 | 0.0 |
| 91,000 | 3,686 | 11,058.0 |
| 92,000 | 5,526 | 16,578.0 |
| 93,000 | 3,809 | 11,427.0 |
| 94,000 | 3,358 | 10,074.0 |
| 95,000 | 2,605 | 7,815.0 |
| 96,000 | 2,321 | 6,963.0 |
| 97,000 | 1,960 | 5,880.0 |
| 98,000 | 3,839 | 11,517.0 |
| 99,000–102,000 | 0 | 0.0 |
| 103,000 | 1,610 | 4,830.0 |

### Run after replacing faulty bench-supply lead

The faulty lead had caused the bench supply to enter CC mode and its output to fall to about 2.2–2.5 V. After replacing the lead, the supply remained at 6 V with the L298N connected and the motor disconnected. The following run used `PULSES_PER_REV = 20`:

| Elapsed (ms) | Counted edges in interval | Reported RPM |
| ---: | ---: | ---: |
| 2,999 | 195 | 585.0 |
| 3,999 | 459 | 1,377.0 |
| 4,999 | 778 | 2,334.0 |
| 5,999 | 615 | 1,845.0 |
| 6,999 | 662 | 1,986.0 |
| 7,999 | 720 | 2,160.0 |
| 8,999 | 695 | 2,085.0 |
| 9,999 | 870 | 2,610.0 |
| 10,999 | 950 | 2,850.0 |
| 11,999 | 935 | 2,805.0 |
| 12,999 | 395 | 1,185.0 |
| 13,999–17,000 | 0 | 0.0 |

### Photoelectric sensor run after improving alignment

The slot sensor was mounted above the flywheel so the wheel passed fully through the U-shaped sensing gap. A hand-rotation check gave 20 falling-edge counts per revolution. The sketch used `PULSES_PER_REV = 20`, counted `FALLING` edges, and commanded PWM 255. RPM is calculated over approximately one-second intervals. The supplied excerpt begins at 11,999 ms.

| Elapsed (ms) | Counted edges in interval | Reported RPM |
| ---: | ---: | ---: |
| 11,999–15,000 | 0 | 0.0 |
| 16,000 | 3 | 9.0 |
| 17,000 | 184 | 552.0 |
| 18,000 | 412 | 1,236.0 |
| 19,000 | 424 | 1,272.0 |
| 20,000 | 438 | 1,314.0 |
| 21,000 | 512 | 1,536.0 |
| 22,000 | 455 | 1,365.0 |
| 23,000 | 421 | 1,263.0 |
| 24,000 | 411 | 1,233.0 |
| 25,000 | 423 | 1,269.0 |
| 26,000 | 438 | 1,314.0 |
| 27,000 | 464 | 1,392.0 |
| 28,000 | 487 | 1,461.0 |
| 29,000 | 556 | 1,668.0 |
| 30,000 | 428 | 1,284.0 |
| 31,000 | 99 | 297.0 |
| 32,000–35,000 | 0 | 0.0 |

## Analysis
The sketch calculates `RPM = edges × 60,000 / (PPR × elapsed_ms)`. With 20 PPR and approximately one-second windows, displayed RPM is approximately three times the edge count. The 20-count hand-rotation check supports this PPR for the aligned photoelectric sensor and the sketch's `FALLING` interrupt mode. The aligned run shows counts emerging from zero, a running range mostly around 1,200–1,500 RPM, and a final count drop before readings return to zero. The first 3-count and final 99-count intervals are transition observations, not stable speeds.

The improved alignment reduced the apparent speed substantially compared with the earlier high-count run, supporting the suspicion that the previous mounting caused unreliable transitions. The excerpt begins after the run was already underway, so the initial zero readings do not establish the motor's startup time. The final falling count followed by zeros is consistent with the motor slowing or stopping, though loss of detection cannot be ruled out from this excerpt alone. The HW-096 remains useful only as a rough movement/start-stop indicator in this arrangement; its broad sensing field and glint response make it unsuitable for counting the holes. The aligned photoelectric sensor now provides a promising speed estimate, but repeat runs and an independent speed reference would strengthen confidence in the absolute RPM values.

## Troubleshooting
- A faulty bench-supply lead caused CC mode and voltage collapse; replacing the lead restored the 6 V supply with the motor disconnected.
- The HW-096's broad sensing field/glint response prevents reliable hole counting in this geometry. Its 3.3 V operation and motion indication were useful, but its pulse count should not be used for RPM here.
- Mounting the photoelectric sensor above the flywheel allowed the slots to pass fully through its U-shaped gap; the hand-rotation count then matched the 20 flywheel slots.

## Conclusion
The Arduino-to-Serial workflow and motor-control circuit operate. The HW-096 did not reliably distinguish individual flywheel holes, but the photoelectric slot sensor, when aligned above the flywheel, produced 20 falling-edge counts per hand-turned revolution and a plausible motor-speed trace at full PWM. The readings are promising preliminary estimates; repeated runs and an independent reference are still needed before treating them as calibrated RPM. A PWM ramp with finer time resolution is a subsequent experiment for measuring startup behaviour.

## Limitations
- HW-096 counts do not resolve the flywheel holes reliably and remain invalid for RPM.
- The photoelectric sensor's 20 PPR was verified by hand rotation in the aligned position; motor-driven results have not yet been cross-checked against an independent tachometer.
- The motor run used PWM 255 and approximately one-second reporting intervals, so it does not measure startup PWM threshold or provide fine timing of acceleration/deceleration.
- No independent tachometer or other rotational-speed reference was used.
- Earlier HW-096 RPM figures and the high-count misaligned run are invalid. The latest aligned photoelectric-sensor RPM figures are preliminary and not independently calibrated.

## Lessons
- A transition count is not automatically a rotation count: verify that each edge corresponds to a known physical feature before calculating RPM.
- A reflective line sensor may indicate motion without having a narrow enough sensing field to count encoder features.
- Check power leads and verify the supply is in CV mode before interpreting motor or sensor behaviour.

## Next session
- Repeat the aligned photoelectric sensor run and compare the steady-speed counts.
- If repeat readings are consistent, use the sensor for a gradual PWM ramp; record PWM, time, and pulse counts at shorter intervals to capture startup more precisely.
- Compare both motors under the same supply, driver, sensor alignment, and load conditions.
- Keep the HW-096 available as a movement/start-stop indicator or for line-following experiments.

## Photos

![[IMG_8443.JPG]]
First attempt using the HW-096 IR sensor
![[IMG_8444.JPG]]

Alignment of the HW-096 IR sensor with the flywheel

![[IMG_8445.JPG]]

HW-096B sensor unit calibrated via trimpot on HW-096

![[IMG_8448.JPG]]
Second attempt using the HC-89 rotary encoder

![[IMG_8447.JPG]]

Alignment of the HC-89 photoelectric sensor with the motor flywheel