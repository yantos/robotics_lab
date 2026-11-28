# Formula Notebook

Use SI units in calculations: volts (V), amperes (A), ohms ($\Omega$), watts (W), seconds (s).

## Ohm’s law
$$V = IR$$
Example: a 1 kΩ resistor across 5 V carries $I = 5/1000 = 0.005\,A = 5\,mA$.
A motor is not a fixed resistor: its current changes with speed and load.

## Motor stall current
Stall current is the current drawn when a powered motor's shaft cannot turn. With no rotation, there is no speed-generated back EMF opposing the supply, so current is limited mainly by winding resistance.

$$I_{stall} \approx \frac{V_{motor}}{R_{winding}}$$

| Symbol | Meaning | Unit |
|---|---|---|
| $I_{stall}$ | Approximate steady stalled current | A |
| $V_{motor}$ | Voltage actually across the motor terminals | V |
| $R_{winding}$ | Motor winding resistance, including brush/contact effects in the measurement | $\Omega$ |

For illustration only: a motor with $R_{winding}=3\,\Omega$ and $V_{motor}=6\,V$ would draw approximately $6/3=2\,A$ at stall. These are example values, not measurements from our motor.

- Measure resistance with power disconnected and the motor disconnected from the driver. Turn the shaft to several positions and record the range; brush contact and meter-lead resistance can affect low-resistance readings.
- Through the L298N, motor-terminal voltage is lower than bench-supply voltage because the driver drops some voltage. Using supply voltage directly gives a rough ideal estimate that omits the driver and wiring losses.
- Startup current can approach stall current briefly, before the motor gains speed. Inductance prevents current from rising instantly; a supply current limit can also restrict it.
- Do not hold the shaft stalled to obtain a reading: the motor and driver can heat rapidly. Prefer the motor's specified stall current or a resistance-based estimate for planning.

Our first test: saved sketch specifies a 6 V supply; winding resistance and actual motor-terminal voltage remain to be recorded.

## Electrical power
$$P = VI$$
Example: 6 V at 0.2 A is 1.2 W of electrical input power.

## Voltage divider (unloaded)
$$V_{out} = V_{in}\frac{R_2}{R_1+R_2}$$
$R_1$ connects input to output; $R_2$ connects output to ground. Loading changes the result. A divider is not a motor or servo power supply.

## PWM duty cycle
$$D = \frac{t_{on}}{T}\times100\%$$
Duty cycle controls the fraction of time the output is on. Motor speed need not vary linearly with duty cycle.

## My worked examples
- Question:
- Known values and units:
- Equation:
- Substitution:
- Result:
- Does it make physical sense?
