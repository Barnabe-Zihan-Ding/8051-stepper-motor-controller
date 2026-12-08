# Forward · gear 2

**+15.175 rpm** measured at M1 with a target of **+15 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![F2 start: M1 at 213.0 degrees, simulation time 66.225004 seconds](../../Verification/Proteus/Shaft/F2_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F2_1.png) | [![F2 end: M1 at 242.0 degrees, simulation time 66.543502 seconds](../../Verification/Proteus/Shaft/F2_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/F2_2.png) |
| 213.0° at 66.225004 s | 242.0° at 66.543502 s |

## Calculation

1. Elapsed time: 66.543502 − 66.225004 = **0.318498 s**.
2. Signed travel: 242.0 − 213.0 = **+29.000°**.
3. Shaft speed: +29.000 / (6 × 0.318498) ≈ **+15.175 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
