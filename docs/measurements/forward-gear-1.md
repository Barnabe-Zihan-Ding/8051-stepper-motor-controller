# Forward · gear 1

**+5.000 rpm** measured at M1 with a target of **+5 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![F1 start: M1 at 133.0 degrees, simulation time 4.447820 seconds](../../Verification/Proteus/Shaft/F1_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F1_1.png) | [![F1 end: M1 at 160.0 degrees, simulation time 5.347820 seconds](../../Verification/Proteus/Shaft/F1_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F1_2.png) |
| 133.0° at 4.447820 s | 160.0° at 5.347820 s |

## Calculation

1. Elapsed time: 5.347820 − 4.447820 = **0.900000 s**.
2. Signed travel: 160.0 − 133.0 = **+27.000°**.
3. Shaft speed: +27.000 / (6 × 0.900000) ≈ **+5.000 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
