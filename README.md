# 8051 Stepper Motor Controller

**English** · [简体中文](README.zh-CN.md) &emsp; [![MIT License](https://img.shields.io/github/license/Barnabe-Zihan-Ding/8051-stepper-motor-controller)](LICENSE)

A four-button controller for a 5 V unipolar stepper motor, written in C51 for the STC89C52. The Proteus project uses a compatible AT89C52 at 12 MHz. Two seven-segment displays show the selected speed and the current motion state.

[Download v1.0.0](https://github.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/archive/refs/tags/v1.0.0.zip) · [Run in Proteus](#run-the-circuit) · [Measured results](#how-closely-does-the-shaft-follow-the-command)

![Slow-motion replay of a gear-3 reversal: the command advances another 55.8 degrees, holds the last phase, then moves in reverse.](docs/images/gear-three-reversal.gif)

The dial counts half-steps from the instant **DIR** is pressed. The command advances another **55.8°** before reversing. The plot follows the same Keil trace; the two shaft speeds below it come from separate Proteus measurements. [Data and figure notes](docs/verification.md#reading-the-reversal-animation).

I built this controller for my microcontroller course and published the finished design so others can run the same circuit, change the firmware, and check the measurements. — [Zihan Ding](https://github.com/Barnabe-Zihan-Ding)

## Run the circuit

1. Download the source ZIP from the [v1.0.0 release](https://github.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/releases/tag/v1.0.0) and extract the whole folder, or clone this repository.
2. On Windows, open **StepMotor.pdsprj** in **Proteus Design Suite 8.17 SP4** with 8051 VSM support. The project already points to the supplied **Objects/StepMotor.hex**. Keep the two in their original relative locations.
3. Click **Run**. The upper display reads **1** and the lower display reads **S**. Press and release the **START** switch body. The lower display changes to **F**, and the shaft angle on **M1** advances. Hold each press and each release for at least 20 ms of *simulation time*. The small red toggle beside the switch latches it.
4. Press **SPEED** twice to visit gears 2 and 3. Press **DIR** and watch the controller slow down, briefly show **S**, then show **r** as the angle decreases. Press **STOP** to release all four phases. The gear selection remains visible.

[![First-run guide showing the START switch body, both display digits and the M1 shaft-angle readout](docs/images/first-run-guide.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/main/docs/images/forward-gear-1.png)

Select the guide to open the full-resolution Proteus capture.

| Control | MCU pin | Effect |
| --- | --- | --- |
| START | P3.0 | Start in the selected direction and ramp to the selected gear |
| STOP | P3.1 | Stop and de-energize all windings; takes priority over simultaneous commands |
| DIR | P3.2 | Toggle the requested direction |
| SPEED | P3.3 | Cycle through 5, 15 and 30 rpm |

![Eight captured display states, from power-on through forward and reverse operation to stop](docs/images/display-states.png)

## How closely does the shaft follow the command?

Select a measured speed to see its two Proteus readouts and the calculation. The largest absolute relative error across all six moving states is **1.169%**. The [measurement walkthrough](docs/verification.md) includes the equation, simulator settings, raw readings, and a separate check of the MCU phase timing.

| Gear | Target magnitude (rpm) | Forward shaft (rpm) | Reverse shaft (rpm) |
| ---: | ---: | ---: | ---: |
| 1 | 5 | [+5.000](docs/measurements/forward-gear-1.md) | [−4.984](docs/measurements/reverse-gear-1.md) |
| 2 | 15 | [+15.175](docs/measurements/forward-gear-2.md) | [−15.078](docs/measurements/reverse-gear-2.md) |
| 3 | 30 | [+30.334](docs/measurements/forward-gear-3.md) | [−29.884](docs/measurements/reverse-gear-3.md) |

## Build and verify

To rebuild on Windows, open **StepMotor.uvproj** in Keil µVision 5 with **C51 9.61**, select the **StepMotor** target and choose **Rebuild**. To rebuild and replay the recorded MCU input sequence, run this command in PowerShell from the extracted folder:

```powershell
.\Run-KeilSimulation.ps1
```

The script accepts `-UV4` followed by the path to your copy of `UV4.exe`. The two Python checks run on Windows, macOS or Linux using Python 3.8+ and its standard library. Run them from the repository root:

```sh
python Verification/check_trace.py
python Verification/check_shaft.py
```

The first reads the bundled Keil trace and regenerates the phase-derived speed table. The second recomputes all seven shaft records and checks that every linked image is present. GitHub Actions runs these offline checks on each push and pull request. Running the live circuit requires a separate Proteus installation.

## Project guide

| Path | Contents |
| --- | --- |
| [StepMotor.pdsprj](StepMotor.pdsprj), [Objects](Objects) | Runnable [schematic](docs/images/schematic.png) and prebuilt Intel HEX |
| [StepMotor.uvproj](StepMotor.uvproj), [src](src), [inc](inc) | Keil project, five firmware modules, and headers |
| [Simulate.ini](Simulate.ini) | Debugger input schedule and phase/display capture |
| [Verification](Verification) | Build log, timestamped trace, speed tables, and shaft-angle captures |
| [Verification guide](docs/verification.md) | Signal chain, acceptance sequence, and measurement procedure |
| [Contributing](CONTRIBUTING.md) | How to report a simulation issue or check a change |

## License

The project's original firmware, circuit design, documentation and verification scripts are released under the [MIT License](LICENSE). Proteus, Keil and their component libraries are supplied by their respective vendors.
