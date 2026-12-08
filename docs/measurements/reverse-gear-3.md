# Reverse · gear 3

**−29.884 rpm** measured at M1 with a target of **−30 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![r3 start: M1 at 294.0 degrees, simulation time 146.897282 seconds](../../Verification/Proteus/Shaft/r3_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r3_1.png) | [![r3 end: M1 at 238.0 degrees, simulation time 147.209605 seconds](../../Verification/Proteus/Shaft/r3_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r3_2.png) |
| 294.0° at 146.897282 s | 238.0° at 147.209605 s |

## Calculation

1. Elapsed time: 147.209605 − 146.897282 = **0.312323 s**.
2. Signed travel: 238.0 − 294.0 = **−56.000°**.
3. Shaft speed: −56.000 / (6 × 0.312323) ≈ **−29.884 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
