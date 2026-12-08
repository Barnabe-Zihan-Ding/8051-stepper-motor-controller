# Reverse · gear 2

**−15.078 rpm** measured at M1 with a target of **−15 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![r2 start: M1 at 139.0 degrees, simulation time 141.784125 seconds](../../Verification/Proteus/Shaft/r2_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r2_1.png) | [![r2 end: M1 at 82.8 degrees, simulation time 142.405325 seconds](../../Verification/Proteus/Shaft/r2_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r2_2.png) |
| 139.0° at 141.784125 s | 82.8° at 142.405325 s |

## Calculation

1. Elapsed time: 142.405325 − 141.784125 = **0.621200 s**.
2. Signed travel: 82.8 − 139.0 = **−56.200°**.
3. Shaft speed: −56.200 / (6 × 0.621200) ≈ **−15.078 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
