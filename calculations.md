## Safe Speaker Voltage
The maximum safe voltage accross the speaker is calculated as follows:

![Vmax](math/eq_1.png)

## Amplifier Input Voltage
Given the maximum safe voltage, the input voltage to the LM386 can be calculated as follows when the gain is configured to be 20:

![Vin](math/eq_2.png)

## Low Pass Filter Calibration
The filter was required to meet the following specifications:
- From the design requirements the highest frequency is 491Hz (B4)
- It must have a maximum output of ~0.08V
- Draw less than 20mA from the output pin

The following diagram was used as a reference for the calibration:

![Low Pass Filter](prototype.png)

The equivalent Thevinin voltage of the divider is calculated as follows:

![Vth](math/eq_3.png)

Note that it is assumed output voltage of the divider is the input voltage to the amplifier. This holds only if the minimum resistance of the potentiometer is much greater than the Thevinin equivalent resistance of the voltage divider.

Thevinin equivalent resistance of the voltage divider is calculated as:

![Rth](math/eq_4.png)

and the filter cutoff frequency as:

![fC](math/eq_5.png)

Considering that the maximum current draw occurs when the capacitor is completely discharged and there is a rising edge on the pulse, the current from the pin can be expressed as:

![Iout](math/eq_6.png)

Using available components and trial and error the components can be selected as:
- R1 = 430 ohm
- R2 = 6.8 ohm
- C = 47 uF

A 220uF capacitor was provided to couple the speaker to the amplifier.
