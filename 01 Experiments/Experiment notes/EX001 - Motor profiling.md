---
date: 2026-11-28
tags:
  - experiment
  - motor
status: incomplete, awaiting instruments
---
# First motor test

## Question
What are the actual characteristics of the DC motors, including winding resistance, startup voltage, back EMF, and stall current? 
## Equipment
| [[DC Power Supply - SPS-C3010]]                  |
| :---------------------------------------- |
| [[Multimeter - UT890D+]]                         |
| [[DC Motor - TFK-280SA-22125]] x2, labelled L and R) |
 
## Wiring
- Bench supply provides voltage directly to DC motor
## Code
n/a
## Procedure
1. Use multimeter in Ohms mode to determine resistance of the motor's windings.  Measure resistance with power disconnected and the motor disconnected from the driver. Turn the shaft to several positions and record the range; brush contact and meter-lead resistance can affect low-resistance readings.
2. To find the startup voltage: Provide 5V to the motor and decrement voltage until motor stops. Provide that voltage to the motor. If the motor doesn't start, increment the voltage until it does.
3. Back EMF estimates: [[Formulae#Motor back EMF]] for $E\approx V_{\text{motor}}-IR_{\text{winding}}$
4. Stall current estimates:  [[Formulae#Motor stall current]] for $I_{stall} \approx V_{motor}/R_{winding}$. 
5. Do not hold the shaft stalled to obtain a reading: the motor and driver can heat rapidly. Prefer the motor's specified stall current or a resistance-based estimate for planning.
## Troubleshooting
- it was difficult to get clear readings watching the current on the power supply. Reading were much more stable inserting the multimeter into the circuit.
## Measurements and observations
- Motor L winding resistance: approx. 2.4 Ω.
- Observed starting voltage: approximately 1.0 V under the initial test conditions.
- Lowest indicated voltage at which rotation was sustained: approximately 0.7 V.

| Applied Voltage | Measured Current | Calculated Input power | Estimated Back EMF | Estimated stall current |
| --------------- | ---------------- | ---------------------- | ------------------ | ----------------------- |
| 3 V             | 160 mA           | 0.48 W                 | 2.62 V             | 1.25 A                  |
| 4 V             | 190 mA           | 0.76 W                 | 3.57 V             | 1.67 A                  |
| 5 V             | 230 mA           | 1.15 W                 | 4.45 V             | 2.08 A                  |
| 6 V             | 250-300 mA       | 1.5-1.8 W              | 5.28-5.4 V         | 2.50 A                  |

## Conclusion
- Motor R no-load current at 6 V: 250-300 mA (considerably higher than the 90mA claimed by the datasheet)
- The estimated stall current is potentially greater than the L298N's nominal 2 A DC normal operating current rating per channel (L298 integrated circuit can tolerate 3 A for 100 mS)
## Limitations
- Back EMF and stall current can only be estimated roughly. Through the L298N, motor-terminal voltage is lower than bench-supply voltage because the driver drops some voltage. Using supply voltage directly gives a rough ideal estimate that omits the driver and wiring losses.
## Lessons
- When soldering, tin both the wire and the contact, and dip the wire in flux before joining. 
- When measuring current in Amps, put the red/positive probe into the 20A terminal first, and set the multimeter to 20A scale. Move to mA scale if necessary. 
## Next session
- Test motor operation using the motor driver and an Arduino sketch.
