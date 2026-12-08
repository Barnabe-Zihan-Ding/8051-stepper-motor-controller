# Reproducing the measurements

## Circuit and timing

P1.0–P1.3 are active-low phase outputs. A 74HCT04 inverts the signals before a ULN2003A sinks the winding current. Both center taps of the generic unipolar motor connect to +5 V. In the motor model, MA, MB, MC and MD connect to A1, B1, B2 and A2 respectively. The model uses 50 Ω per winding and a full-step angle of 0.17578125°. Alternating one- and two-phase excitation produces 4,096 half-steps per output revolution.

Timer 2 sets the interval between consecutive phase masks: 01, 03, 02, 06, 04, 0C, 08, 09 (hex). At speed n in rpm the nominal interval is 60,000,000 / (4,096 × n) µs. At 30 rpm this is 488.28 µs. Timer 0 supplies the 1 ms service tick for key scanning and the speed ramp. Each ramp increment changes the command by 1 rpm every 20 ms. During a direction change the firmware ramps down to 5 rpm, holds the current phase for 100 ms and then moves to the adjacent phase in reverse order.

Two daisy-chained 74HC595s latch the direction and gear segment patterns together. The upper digit shows the selected gear even during a ramp. The lower digit follows the active motion state.

## Exercise every visible state

Start a fresh simulation and follow this sequence. Allow speed and direction changes to settle before measuring.

| Action | Upper / lower display | What to observe |
| --- | --- | --- |
| Power on | 1 / S | Shaft stationary |
| START | 1 / F | Angle increases |
| SPEED | 2 / F | Forward speed rises |
| SPEED | 3 / F | Highest forward speed |
| DIR | 3 / S, then 3 / r | Brief energized dwell followed by decreasing angle |
| SPEED | 1 / r | Reverse speed falls |
| SPEED | 2 / r | Reverse speed rises |
| STOP | 2 / S | Angle stays constant and winding drive is released |

The active-low keys need 20 ms of stable press and release for successive events. Watch the Proteus simulation clock when the host is busy. If a button stays active, release its latch before trying again. If the program fails to load, open U1's properties and check its 12 MHz clock and relative program path, `Objects/StepMotor.hex`.

## Measure shaft speed in Proteus

1. At steady speed record the angle shown on M1 and the time on the Proteus status bar. Take a second reading less than half a turn later. At 30 rpm a half-turn takes one second.
2. Unwrap the angle difference to the interval [−180°, 180°). For the reverse gear-1 sample, 53.3° to 352° gives −61.3°.
3. Divide the signed angle difference in degrees by six times the elapsed time in seconds. In the example, −61.3 / (6 × 2.050) gives −4.984 rpm. For stopped samples, compare the angles directly.

The [shaft table](../Verification/Proteus/Proteus_Shaft_RPM.csv) links each pair of measurements to [native readout crops](../Verification/Proteus/Shaft). Each image preserves the motor and time fields from a single screenshot. The stopped shaft remained at 321° in readings taken 1.300 s apart. The snapshots use the simulator's display precision, so different sampling windows can give slightly different speeds.

## Check the electrical command in Keil

The [input schedule](../Simulate.ini) injects an 8 ms START pulse, then a valid START, two speed changes, reversal at the highest gear, two reverse speed changes and simultaneous STOP/START. The 4.350 s [trace](../Verification/Simulate.log) records the phase mask and the two latched segment bytes. The [checker](../Verification/check_trace.py) verifies the debounce response, the display sequence, adjacent half-steps, reversal dwell and final release. It estimates speed from the interval between repeated A-only phases, eight half-steps apart.

The largest steady-state speed error inferred from the phase train is 0.061% in magnitude. The interval between the last advancing phase and the first reverse phase measures 102.20 ms; this interval includes the energized dwell and the time to the next recorded transition. The shaft-speed table measures the separate mechanical response of the simulated motor.

## Reading the reversal animation

The README slows down the 1.020–2.480 s interval of the Keil run. The DIR input falls at 1.200 s. The dial subtracts the phase count at that instant and assigns 360° / 4,096 to each subsequent signed half-step. It reaches +55.81° at the last forward edge. The speed curve uses eight consecutive half-step intervals in one direction. The shaded band spans the last forward edge at 1.707800 s to the first reverse edge at 1.810000 s. The curve resumes once eight reverse intervals are available. Blue and coral denote forward and reverse motion.

The two numbers beneath the plot are the signed F3 and r3 speeds from the independent Proteus shaft table above. To regenerate the GIF from the repository root, install Pillow and matplotlib, then run `python docs/figures/render_reversal.py`.

## Troubleshooting a stationary shaft

During development, the gear-2 display indicated forward motion while the motor readout stayed at 0°. Comparing two timestamps exposed the loss of tracking. The final project uses a generic unloaded motor model with winding inductance 100 µH and the model's Maximum RPM parameter set to 50,000. These choices reproduce the numerical demonstration. Physical pull-out torque, rotor inertia and allowable load require measurements on a real motor.

![Initial gear-2 run with stationary angle, followed by two final-project frames with increasing angle](images/tracking-diagnosis.png)
