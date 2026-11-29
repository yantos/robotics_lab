# Formula Notebook

Use SI units in calculations: volts (V), amperes (A), ohms ($\Omega$), watts (W), seconds (s).

## Ohm’s law
$$V = IR$$
Example: a 1 kΩ resistor across 5 V carries $I = 5/1000 = 0.005\,A = 5\,mA$.
A motor is not a fixed resistor: its current changes with speed and load.

## Electrical power
$$P = VI$$
Example: 6 V at 0.2 A is 1.2 W of electrical input power.

## Voltage divider (unloaded)
$$V_{out} = V_{in}\frac{R_2}{R_1+R_2}$$
$R_1$ connects input to output; $R_2$ connects output to ground. Loading changes the result. A divider is not a motor or servo power supply.

## PWM duty cycle
$$D = \frac{t_{on}}{T}\times100\%$$
Duty cycle controls the fraction of time the output is on. Motor speed need not vary linearly with duty cycle.

## Motor back EMF

A rotating DC motor generates a voltage that opposes the applied voltage. Under approximate steady-state conditions:

$$V_{\text{motor}}=IR_{\text{winding}}+E$$

Rearranging:

$$E\approx V_{\text{motor}}-IR_{\text{winding}}$$

| Symbol                 | Meaning                  | Unit |
| ---------------------- | ------------------------ | ---- |
| $$E$$                  | Back electromotive force | V    |
| $$V_{\text{motor}}$$   | Motor-terminal voltage   | V    |
| $$I$$                  | Motor current            | A    |
| $$R_{\text{winding}}$$ | Winding resistance       | Ω    |

**Worked example — Motor L**

$$E\approx6-(0.215\times2.4)$$

$$E\approx5.484\,\mathrm{V}$$

**Limitations:** This is an approximation that neglects inductive transients and separate brush voltage losses. Back EMF generally increases with rotational speed.

## Motor stall current
Stall current is the current drawn when a powered motor's shaft cannot turn. With no rotation, there is no speed-generated back EMF opposing the supply, so current is limited mainly by winding resistance. Startup current can approach stall current briefly, before the motor gains speed. Inductance prevents current from rising instantly; a supply current limit can also restrict it.

$$I_{stall} \approx \frac{V_{motor}}{R_{winding}}$$

| Symbol | Meaning | Unit |
|---|---|---|
| $I_{stall}$ | Approximate steady stalled current | A |
| $V_{motor}$ | Voltage actually across the motor terminals | V |
| $R_{winding}$ | Motor winding resistance, including brush/contact effects in the measurement | $\Omega$ |

For illustration only: a motor with $R_{winding}=3\,\Omega$ and $V_{motor}=6\,V$ would draw approximately $6/3=2\,A$ at stall. 

## driver voltage drop

This will be useful in our next session.

$$V_{\text{drop}}=V_s-|V_{\text{motor}}|$$

Where $$V_s$$ is the motor supply voltage and $$V_{\text{motor}}$$ is the voltage measured across the motor terminals while the bridge is continuously driving the motor.

**Supply output power**

$$P_s=V_sI_s$$

**Motor electrical input power**

$$P_m=V_mI_m$$

**Motor supply path power dissipation**

$$P_{\text{loss}}=P_s-P_m$$

**Power transfer efficiency**

$$\eta=\frac{P_m}{P_s}\times100\%$$