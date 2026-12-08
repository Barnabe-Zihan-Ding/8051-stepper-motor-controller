# Reverse · gear 1

**−4.984 rpm** measured at M1 with a target of **−5 rpm**. Each capture pairs the shaft angle with its own Proteus simulation timestamp.

| Start frame | End frame |
| --- | --- |
| [![r1 start: M1 at 53.3 degrees, simulation time 155.707274 seconds](../../Verification/Proteus/Shaft/r1_1.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r1_1.png) | [![r1 end: M1 at 352.0 degrees, simulation time 157.757274 seconds](../../Verification/Proteus/Shaft/r1_2.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/v1.0.0/Verification/Proteus/Shaft/r1_2.png) |
| 53.3° at 155.707274 s | 352.0° at 157.757274 s |

## Calculation

Reverse gear 1 crosses the 0° boundary. The end reading of 352° corresponds to −8° on the continuous reverse path.

1. Elapsed time: 157.757274 − 155.707274 = **2.050000 s**.
2. Signed travel: 352.0 − 53.3 − 360 = **−61.300°**.
3. Shaft speed: −61.300 / (6 × 2.050000) ≈ **−4.984 rpm**, using 1 rpm = 6°/s.

[Source CSV](../../Verification/Proteus/Proteus_Shaft_RPM.csv) · [Back to the speed table](../../README.md#how-closely-does-the-shaft-follow-the-command)
