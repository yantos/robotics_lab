| Item                   | Known details                            |
| ---------------------- | ---------------------------------------- |
| Arduino Uno R3         | [[A000066-datasheet.pdf]]                |
| L298N driver           | [[L298N Motor Driver.pdf]]               |
| DC motors              | [[DCmotor.pdf]]                          |
| Bench DC supply        | [[https://manuals.plus/asin/B0CDW12H3X]] |
| Multimeter             | [[UT890 Series Flyer.pdf]]               |
| HC-06 Bluetooth module | [[hc06.pdf]]                             |
| Servo                  | Starter-kit servo                        |
| Battery pack           | Li-ion pack discussed (2x 3.7V 18650)    |
| UBEC / buck regulator  | Planned purchase                         |
| Mini breadboard        | [[PRT-12046_Web.pdf]]                    |
## Additional information

**Results — Motor L characterization**
- Starting voltage: ~4V
- Motor L winding resistance: 2.4 Ω.
- Motor R no-load current at 6 V: 215-250 mA (considerably higher than the 90mA claimed by the datasheet)
- Motor sustained rotation down to an indicated 0.3 V once started.
- Stall current estimates:  [[Formulae#Motor stall current]] for $I_{stall} \approx V_{motor}/R_{winding}$. 

| Voltage     | Current     | Input power | Back EMF | Stall current |
| ----------- | ----------- | ----------- | -------- | ------------- |
| 3 V         | 160 mA      | 0.48 W      | 2.62 V   | 1.25 A        |
| 4 V         | 180 mA      | 0.72 W      | 3.57 V   | 1.67 A        |
| 5 V         | 205 mA      | 1.03 W      | 4.51 V   | 2.08 A        |
| 6 V         | 215 mA      | 1.29 W      | 5.48 V   | 2.50 A        |

