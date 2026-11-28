---
date: 2026-11-28
tags: [experiment, arduino, motor]
status: completed
---
# First motor test

## Question
Can I control the direction of rotation of a DC motor using an Arduino and L298N driver, with separate logic and motor power supplies?
## Equipment
- Arduino Uno, USB connection and uploaded motor-test sketch
- L298N motor driver and DC motor 
- Bench DC power supply
- Breadboard and connecting wires
- Multimeter
## Wiring
**Module configuration**
The L298N contains an H-bridge circuit that allows us to reverse the voltage across the motor
without physically swapping its wires.
- All three jumpers (5V-EN, ENA, ENB) removed (see below).
- Motor L connected to OUT1 and OUT2.
- ENB, IN3 and IN4 grounded to disable channel B.
![[L298N_jumper_configuration.svg]]
**Power connections**
- Arduino receives 5V power via USB.
- Arduino 5V powers the L298N logic circuitry.
- Bench supply provides 6V motor power to L298N.
- Arduino, L298N and bench supply share common GND.

![[2026-11-28 - first motor test - wiring diagram.svg]]

![[IMG_8426.jpg|400]]
Arduino wiring - n.b., breadboard common gnd goes to spare gnd on Arduino

![[IMG_8425.jpg|400]]
L298N wiring b- n.b., there are two gnd jumpers in the module's gnd input - one from the power supply and one from the Arduino

![[IMG_8424.jpg]]
The whole magnificent thing in action
## Code
- Working sketch with extensive commentary: [[commented code]]
- Main motor experiment: [[01_motor_direction_test.ino]]
- Continuous negative operation test: [[01a_motor_continuous.ino]]
## Procedure

1. Configure the L298N for an external 5 V logic supply.
2. Connect the Arduino control pins and establish a common ground.
3. Upload the motor direction test sketch.
4. Enable the motor power supply and observe the response.
## Troubleshooting
Initially, the motor did not respond after the sketch was uploaded. A loose connection was discovered and corrected, after which the motor operated successfully. 
## Measurements and observations
The motor an successfully following the sketch. The sketch commands one direction for 3 seconds, coasts for 2 seconds, reverses for 3 seconds, then coasts for 2 seconds, repeating automatically. These are programmed timings; the reported observation was that the motor ran successfully.

| Parameter                | Value  | Status                   |
| ------------------------ | ------ | ------------------------ |
| Motor supply voltage     | 6 V    | Recorded                 |
| Current limit            | 300 mA | Recorded setting         |
| Running supply current   | 180 mA | Measured                 |
| Supply output power      | 1.26W  | Calculated, assuming 6 V |
| Motor-terminal voltage   | 3.48V  | Measured                 |
| Motor input power        | 0.882W | Calculated               |
| Driver power dissipation | 2.5V   | Calculated               |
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
Rotational speed and driver temperature were not quantitatively recorded. Operation under mechanical load was not tested.
## Lessons
An uploaded sketch starts automatically and runs forever. A loose connection can make a working sketch appear inactive, so check physical connections with the multimeter continuity function as part of troubleshooting.
## Next session
- [ ] add a second motor
- [ ] servo power 
- [ ] Bluetooth control 
