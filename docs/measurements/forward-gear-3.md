# Forward · gear 3

**+30.334 rpm** measured at M1 with a target of **+30 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![F3 start: M1 at 297.0 degrees, simulation time 66.969745 seconds](../../Verification/Proteus/Shaft/F3_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F3_1.png) | [![F3 end: M1 at 324.0 degrees, simulation time 67.118094 seconds](../../Verification/Proteus/Shaft/F3_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F3_2.png) |
| 297.0° at 66.969745 s | 324.0° at 67.118094 s |

## Calculation

1. Elapsed time: 67.118094 − 66.969745 = **0.148349 s**.
2. Signed travel: 324.0 − 297.0 = **+27.000°**.
3. Shaft speed: +27.000 / (6 × 0.148349) ≈ **+30.334 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
