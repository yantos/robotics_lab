---
tags:
  - experiment
status: ongoing
date: 2026-12-09
---
# EX006 — Motor interference and Arduino power integrity

## Objective
Investigate repeated Arduino Uno resets during dual-motor operation after rewiring the chassis, and evaluate whether separating the L298N logic supply from the Uno improves stability.

## Equipment
- Arduino Uno R3, L298N dual H-bridge, two DC gear motors (L and R), two HC89 optical encoders.
- FNIRSI DSO510 oscilloscope, multimeter, bench DC power supply and USB power sources.

## Background and configuration
The previous tests isolated a reset-inducing fault to the L motor: PWM 150 was stable, whereas 200 and 255 caused intermittent operation or resets. Before this session, motor and power wire pairs were twisted and logic wires routed away from power wires. Motor leads were soldered. After rewiring, resets occurred even at PWM 100 (39.2% duty cycle), and both motors were subsequently found to provoke the fault individually. Both motors nevertheless operated when connected directly to DC.

The Uno was USB-powered. Motor power was nominally 6 V in the initial configuration. The existing pin assignments were retained:

| Signal | Uno pin |
|---|---|
| ENA, IN1, IN2 | D9, D7, D8 |
| ENB, IN3, IN4 | D11, D12, D13 |
| Encoder L, R | D2, D3 |

## Procedure and observations

### 1. Oscilloscope measurements of Uno supply
Probe tip connected to Uno 5V and ground clip to Uno GND. Initial DC-coupled settings: 1 V/div, 1 ms/div, ×10 probe setting, Auto trigger, falling edge. Initial baseline was approximately 120 mV peak-to-peak. The DC voltage was visually estimated at 4.6–4.8 V; this was not a precise automatic measurement.

For more sensitive noise measurements, AC coupling and 100 mV/div were selected, retaining the 1 ms/div timebase. The zero reference was moved toward the centre using the position mode. Automatic voltage measurement parameters were enabled. A fresh baseline was established after the configuration change.

| Condition | Peak-to-peak voltage |
|---|---:|
| Motors disabled | ~60 mV |
| Both motors running | ~77 mV, fluctuating between 50 and 100 mV |

Measurements during operation were difficult because the motors ran for only one or two seconds before the Uno restarted. The observed ranges overlap; these captures do not demonstrate a large supply disturbance.

### 2. Attempt to capture the reset event
Returned to DC coupling and used a falling-edge single-event trigger at approximately 4 V on the Uno 5V rail. With L motor running alone, the scope did not trigger despite resets. No change was observed on the RESET pin during resets. Neither observation rules out short disturbances that the instrument or acquisition settings failed to capture.

Method,Supply_V,PWM,Vpp_mV,Current_mA,Time_to_reset_s,Serial
Enable PWM,6.0,150,160mV,395mA,n/a,Corrupted
Enable PWM,6.0,255,393.33mV,460mA,n/a,Corrupted
Enable PWM,6.7,150,248mV,435mA,n/a,Corrupted
Enable PWM,6.7,255,432mV,525mA,n/a,Corrupted
Input PWM,6.0,150,,,,
Input PWM,6.0,255,,,,
Input PWM,6.7,150,,,,
Input PWM,6.7,255,,,,

### 3. Separate the driver logic supply

| L298N logic supply | Voltage | Observation |
|---|---:|---|
| Uno 5V rail | 4.58 V (earlier measurement) | Repeated resets, including at PWM 100 |
| Older USB bridge | 3.9 V | Reset problem improved at PWM 100, but R motor did not run |
| Independent bench supply | 5 V | Both motors ran at PWM 100; resets persisted with both at PWM 255 |

The older USB bridge was supplying insufficient logic voltage. Explicitly attaching the Uno to the common ground produced no observable change. The common ground should nevertheless be retained for a defined logic reference; an unintended return path may have existed.

### 4. Interrupt isolation
Both encoder interrupt registrations were temporarily commented out. No observable improvement in reset behaviour was reported.

## Conclusions
- Both motors function on direct DC power, making complete motor failure unlikely; this does not exclude excessive electrical noise or intermittent motor faults.
- The independent regulated 5 V logic supply improved operation at PWM 100 but did not solve the full-speed dual-motor reset problem.
- The 3.9 V USB source was below the L298N's nominal logic operating range and is unsuitable for this test.
- Disabling encoder interrupts did not resolve the resets.
- The rewiring changed several variables simultaneously; the deterioration cannot be attributed specifically to wire twisting or soldering.
- Power integrity and motor-generated interference remain leading hypotheses. The exact reset mechanism (supply transient, reset-line interference, or another mechanism) has not been established.

## Limitations
Only short running intervals could be observed. The oscilloscope captures did not establish the minimum supply voltage at the precise instant of reset. Exact current draw, individual motor noise values and a complete post-rewiring PWM threshold sweep were not recorded. The 4 V trigger is a diagnostic threshold, not a verified brownout threshold. Different logic-supply configurations did not always have equivalent motor loads.

## Next steps
1. Bench-test the existing buck regulator in isolation; verify polarity, output voltage and stability under representative load before connecting the circuit.
2. Evaluate power distribution and common-ground routing; avoid connecting independent 5 V outputs together and disable the L298N onboard regulator when using external logic power, subject to module jumper verification.
3. Repeat the PWM sweep for each motor alone and both together, recording actual supply voltages, current, resets and CV/CC status. Stop on grinding, sustained current limiting or repeated resets.
4. Fit 100 nF non-polarised ceramic suppression capacitors directly across motor terminals when available; repeat otherwise identical tests.
5. Compare original and replacement motors under identical conditions. Change one variable at a time.

## Safety notes
Keep the wheels clear of the bench, use conservative current limits and avoid prolonged stalls. Connect the oscilloscope ground clip to circuit ground, not a driven H-bridge output. Do not infer that a missed trigger rules out a transient.

## Status
Ongoing — partial improvement achieved; root cause remains unresolved.
