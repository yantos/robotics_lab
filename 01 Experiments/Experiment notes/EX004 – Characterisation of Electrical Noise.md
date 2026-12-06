---
date: 2026-12-04
tags:
  - experiment
status: in process
---
## 1. Background

During EX003, an oscilloscope was used to investigate the voltage supplied to a brushed DC motor through an L298N motor driver.

Unexpected periodic voltage fluctuations and larger irregular transients were observed. Since the Arduino was driving the motor at full duty cycle (`analogWrite(ENA, 255)`), these fluctuations could not be attributed to intentional PWM switching.

This prompted a separate investigation into the sources of electrical noise within the motor drive circuit.

## 2. Objectives

- Establish the background noise level of the oscilloscope and probe.
- Identify the source of the periodic high-frequency voltage fluctuations.
- Distinguish power supply noise from motor-induced electrical interference.
- Investigate the relationship between motor operation and electrical noise.
- Eventually evaluate methods of reducing electrical interference.

## 3. Equipment

- FNIRSI DSO510 digital oscilloscope
- Oscilloscope probe
- Bench DC power supply
- Arduino UNO R3
- L298N motor driver
- Brushed DC gear motor
- HC-39 optical sensor
- Perforated flywheel
- Multimeter

## 4. Initial hypotheses

- **H1:** The periodic fluctuations originate from motor brush commutation.
- **H2:** The fluctuations originate from the bench power supply.
- **H3:** The fluctuations are measurement artefacts introduced by the oscilloscope or probe.
- **H4:** The fluctuations originate from another circuit component or an interaction between components.
- **H5:** Motor operation introduces additional irregular electrical transients.
## 5. Exploratory investigation

### 5.1 Motor driver output

The oscilloscope was connected between OUT1 and GND on the L298N.

The initial waveform consisted of a relatively steady voltage with sharp downward transients. Increasing the horizontal and vertical magnification revealed more regular high-frequency fluctuations.

The periodic component was initially hypothesised to originate from motor brush commutation.

However, the estimated frequency of approximately 300 kHz was too high to represent individual mechanical commutation events directly.

### 5.2 Power supply measurements

Measurements were subsequently taken across the power supply terminals with the motor running and stationary.

Regular pulses remained present when the motor was stationary, weakening the initial commutation hypothesis.

### 5.3 Measurement system baseline

The oscilloscope probe tip was connected directly to its ground clip.

The resulting trace showed relatively small, irregular fluctuations without the previously observed periodic pulses.

### 5.4 Isolated power supply

The circuit was disconnected from the bench power supply, and measurements were taken with the output both disabled and enabled.

Neither condition reproduced the regular high-frequency pulses.

## 6. Preliminary results

|Measurement condition|Vpp|Periodic pulses|
|---|---|---|
|L298N OUT1, motor running, initial capture|2.19 V|Irregular transients|
|L298N OUT1, motor running, magnified capture|1.47 V|Present|
|Connected PSU, motor stopped|120 mV|Present|
|Connected PSU, motor running|186.67 mV|Present|
|Shorted oscilloscope probe|36 mV|Not observed|
|Isolated PSU, output disabled|93.20 mV|Not observed|
|Isolated PSU, output enabled at 7.19 V|69.71 mV|Not observed|

The power supply and baseline measurements were made using AC coupling, ×10 probe attenuation and a horizontal scale of 5 µs/div.

Vertical sensitivity varied between 100 and 200 mV/div.

### Frequency estimation

Approximately six complete cycles were observed across four horizontal divisions at 5 µs/div.

- Period: (4 × 5) / 6 = approximately 3.33 µs
    
- Frequency: 1000 / 3.33 = approximately 300 kHz
    

## 7. Preliminary findings

- The periodic fluctuations do not require motor rotation.
    
- The oscilloscope and shorted probe exhibit substantially lower background noise.
    
- The unloaded power supply does not reproduce the periodic fluctuations.
    
- Motor operation appears to introduce additional electrical interference.
    
- The precise origin of the regular high-frequency pulses remains unidentified.
    

Load-dependent power supply switching behaviour has not been ruled out.

## 8. Hypothesis evaluation

|Hypothesis|Preliminary assessment|
|---|---|
|H1 – Motor commutation|Weakened as an explanation of the periodic component|
|H2 – Power supply|Unloaded supply unlikely; loaded behaviour requires testing|
|H3 – Measurement artefact|Weakened by shorted-probe test|
|H4 – Other circuit components or interactions|Remains plausible|
|H5 – Additional motor-induced noise|Provisionally supported|

## 9. Next steps

### Phase 2 – Progressive circuit reconstruction

Reconstruct the circuit incrementally, measuring the voltage fluctuations across the power supply terminals after each change.

- Isolated power supply
    
- Power supply and L298N only
    
- Add Arduino
    
- Add HC-39 optical sensor
    
- Connect motor with driver disabled
    
- Enable motor at full duty cycle
    
- Repeat at different supply voltages
    
- Test power supply using a suitable resistive load
    

Maintain consistent oscilloscope settings, probe placement and wiring geometry wherever possible.

Switch off power before changing connections. Ensure that the L298N enable input is held LOW during disabled-driver tests.

### Phase 3 – Noise suppression

Once the sources of interference have been identified, investigate:

- Ceramic capacitors across the motor terminals
    
- Power supply decoupling capacitors
    
- Bulk capacitance
    
- Twisted motor wires
    
- Alternative grounding arrangements
    
- Alternative power sources
    

Compare peak-to-peak voltage fluctuations before and after each intervention.

## 10. Methodological limitations

- Measurements were obtained from individual oscilloscope captures rather than repeated trials.
    
- Vertical sensitivity was not consistent across all measurements.
    
- Frequency estimates were obtained visually.
    
- Probe pickup under different circuit conditions has not been fully excluded.
    
- Measurements of OUT1 relative to GND do not represent the differential voltage across the motor.
    
- The source of the periodic fluctuations has not been conclusively identified.
    

## 11. Photographic records

|Filename|Description|
|---|---|
|IMG_8450.webp|Initial L298N output waveform|
|IMG_8451.webp|Magnified high-frequency fluctuations|
|IMG_8452.MOV|Motor operation at 7.24 V supply voltage|
|IMG_8453.webp|Connected power supply, motor stationary|
|IMG_8454.webp|Connected power supply, motor running|
|IMG_8455.webp|Shorted-probe noise baseline|
|IMG_8456.webp|Isolated power supply, output disabled|
|IMG_8457.webp|Isolated power supply, output enabled at 7.19 V|

## 12. Learning outcomes

- Digital oscilloscope operation
    
- Voltage and time-base adjustment
    
- AC and DC coupling
    
- Triggering and waveform acquisition
    
- Period-to-frequency conversion
    
- Peak-to-peak voltage measurement
    
- Measurement noise and electrical interference
    
- Experimental controls and progressive variable isolation
    

## 13. Conclusion

The exploratory investigation has established that the periodic high-frequency fluctuations observed in the motor drive circuit cannot be explained solely by motor rotation.

Further controlled experiments are required to identify their source and distinguish them from motor-induced transients.

The investigation will also provide a foundation for evaluating electrical noise suppression techniques before integrating additional sensors and actuators into the robot.