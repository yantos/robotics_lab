---
date: 2026-11-28
tags:
  - experiment
  - arduino
  - motor
status: incomplete, awaiting instruments
---
## Question
Can I control the direction of rotation of a DC motor using an Arduino and L298N driver, with separate logic and motor power supplies?
## Prediction
- I expect that controlling the logic of the driver from a separate power supply will be possible. 
## Bench Equipment
- [[DC Power Supply - SPS-C3010]]
- [[Multimeter - UT890D+]]
## Setup
- Circuit diagram: [[Arduino + motor driver + single motor]]
## Code
- Working sketch with extensive commentary: [[EX002 - commented]]
- Main motor experiment: [[01_motor_direction_test.ino]]
- Continuous negative operation test: [[01a_motor_continuous.ino]]
## Procedure
1. Configure the L298N for an external 5 V logic supply.
2. Connect the Arduino control pins and establish a common ground.
3. Upload the motor direction test sketch.
4. Enable the motor power supply and observe the response.
5. Test both motors (L and R) individually
## Troubleshooting
- Initially, the motor did not respond after the sketch was uploaded. A loose connection was discovered and corrected, after which the motor operated successfully. 
- The running and coasting times of the motor in the sketch were gradually extended to allow more reliable observation of average current levels beyond spikes or fluctuations.
## Measurements and observations
The motor an successfully following the sketch. The sketch commands one direction for 3 seconds, coasts for 2 seconds, reverses for 3 seconds, then coasts for 2 seconds, repeating automatically. These are programmed timings; the reported observation was that the motor ran successfully.

| Parameter                | Value    | Status                            |
| ------------------------ | -------- | --------------------------------- |
| Motor supply voltage     | 6 V      | Recorded                          |
| Current limit            | 300 mA   | Recorded setting                  |
| Running supply current   | *180 mA* | Measured (but seems inconsistent) |
| Supply output power      | 1.26 W   | Calculated, assuming 6 V          |
| Motor-terminal voltage   | 3.48 V   | Measured                          |
| Motor input power        | 0.882 W  | Calculated                        |
| Driver power dissipation | 2.5 W    | Calculated                        |
It was sometimes difficult to read the current due to considerable spikes as the motor started, and, probably due to multimeter sampling rate, these spikes often appeared larger in one direction than another.
![[Startup_surges.svg]]

| **Parameter**               | **Observation**                                   |
| --------------------------- | ------------------------------------------------- |
| Motor-terminal voltage      | Approximately 3.5 V in both directions            |
| Negative running current    | Fluctuates between 100 and 180 mA                 |
| Positive running current    | Previously observed between 170 and 250 mA        |
| Startup current             | Occasionally exceeds 300 mA on the meter          |
| Coasting current            | Approaches zero                                   |
| Reversing motor connections | Does not reverse the current asymmetry            |
| Motor substitution          | Motor L exhibits greater variability than motor R |
We should now express our calculated power as a range rather than a single value.

Assuming a steady 6 V supply and 3.5 V across the motor:

|Calculated quantity|Negative direction|Positive direction|
|---|---|---|
|Motor input power|0.35–0.63 W|0.60–0.88 W|
|Bridge conduction loss|0.25–0.45 W|0.43–0.63 W|
## Conclusions
- The Arduino can successfully control a DC motor through the L298N using separate logic and motor power supplies with a common ground.
- The H-bridge successfully controls both motors.
- The L298N introduces a substantial voltage drop.
- Both motors exhibit variable running current.
- Motor L exhibits greater variability.
- The cause of the direction-dependent asymmetry remains undetermined.
## Limitations
- Reading the values from a multimeter was extremely difficult and led to apparently contradictory results. A multimeter gives intermittent readings of a continuously changing electrical phenomenon. We cannot yet distinguish reliably between genuine current fluctuations and sampling effects. 
- Rotational speed and driver temperature were not quantitatively recorded. Operation under mechanical load was not tested.
## Lessons
- An uploaded sketch starts automatically and runs forever. A loose connection can make a working sketch appear inactive, so check physical connections with the multimeter continuity function as part of troubleshooting.
- An oscilloscope with a suitable current-sensing arrangement would help enormously. Even an Arduino equipped with a current sensor would allow us to collect a much richer dataset than we can obtain by watching the multimeter display.
- Collect data on different items and runs systematically, to avoid contradictory findings
## Next session
- Re-run the previous motor profiling experiments systematically for all motors and polarities to rule out/identify motor-related causes for the fluctuation, using an oscilloscope to profile the power response
- Only then return to profiling the behaviour of the motor driver. An open question: Do components behave significantly differently when logic and motor power supplies are separate and when they are the same?
