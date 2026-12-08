# 8051 步进电机控制器

[English](https://github.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller#readme) · **简体中文** &emsp; [![MIT 许可证](https://img.shields.io/github/license/Barnabe-Zihan-Ding/8051-stepper-motor-controller)](LICENSE)

用四个按键控制一台 5 V 单极性步进电机的启停、方向和转速。固件采用 C51 编写，目标单片机为 STC89C52。Proteus 电路使用兼容的 AT89C52 模型，时钟为 12 MHz。两位数码管分别显示选定档位和当前运动状态。

[下载 v1.0.0](https://github.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/archive/refs/tags/v1.0.0.zip) · [运行仿真](#运行电路) · [实测结果](#输出轴转速与目标值相差多少)

![三档换向慢放。按下 DIR 后，正向指令角继续增加约 55.8°，随后保持末相，再沿反方向加速。](docs/images/gear-three-reversal.gif)

以按下 **DIR** 的时刻为零点，左侧指针按半步数累计指令角。减速期间，指令角继续向前增加约 **55.8°**，随后进入末相保持并开始反转。右侧转速曲线由同一份 Keil 相位记录换算。图底的两个稳态轴速则分别来自 Proteus 电机模型的轴角读数。[动画数据与绘图说明（英文）](docs/verification.md#reading-the-reversal-animation)

我为单片机课程设计制作了这台控制器。完成后，我将电路、固件和测量记录一并开源，方便读者运行同一套仿真、修改程序，并用自己的读数复核结果。 — [Zihan Ding](https://github.com/Barnabe-Zihan-Ding)

## 运行电路

1. 在 [v1.0.0 发布页](https://github.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/releases/tag/v1.0.0) 下载 **Source code (zip)** 并完整解压，也可以克隆本仓库。
2. 在 Windows 上用带 8051 VSM 支持的 **Proteus Design Suite 8.17 SP4** 打开 **StepMotor.pdsprj**。工程已通过相对路径关联预编译固件 **Objects/StepMotor.hex**，请保留解压后的目录结构。
3. 点击 **Run**。初始状态下，上方数码管显示 **1**，下方显示 **S**。按住 **START 开关本体**再松开，下方变为 **F**，电机 **M1** 的轴角开始增大。按下和松开都需稳定至少 20 ms，时间以 Proteus 状态栏的**仿真时间**为准。开关旁的小红点用于锁定触点。
4. 按两次 **SPEED**，依次切换到二档和三档。按 **DIR** 后，电机先减速，保持末相时下方短暂显示 **S**；开始反转后显示小写 **r**，轴角沿反向变化。按 **STOP** 会释放四相绕组，上方仍显示已选档位。

[![首次运行导览，标出 START 开关本体、上下两位数码管和 M1 的轴角读数](docs/images/first-run-guide.png)](https://raw.githubusercontent.com/Barnabe-Zihan-Ding/8051-stepper-motor-controller/main/docs/images/forward-gear-1.png)

点击导览图可查看全分辨率的 Proteus 原始画面。

| 按键 | 单片机引脚 | 功能 |
| --- | --- | --- |
| START | P3.0 | 按选定方向启动，逐步加速到目标档位 |
| STOP | P3.1 | 停止并释放全部绕组；与其他命令同时出现时，优先执行停止 |
| DIR | P3.2 | 切换目标旋转方向 |
| SPEED | P3.3 | 在 5、15、30 转/分三个档位间循环 |

![八个实测显示状态，包括上电、正转三档、反转三档和停机](docs/images/display-states.png)

## 输出轴转速与目标值相差多少？

下表以正值表示正转、负值表示反转。点击任一实测转速，即可查看该工况的两帧 Proteus 轴角读数、仿真时间和计算过程。正反向六个运动工况中，轴速相对误差的绝对值最大为 **1.169%**，出现在正转二档。[测量方法与仿真设置（英文）](docs/verification.md)

| 档位 | 目标转速幅值（转/分） | 正转实测（转/分） | 反转实测（转/分） |
| ---: | ---: | ---: | ---: |
| 1 | 5 | [+5.000](docs/measurements/forward-gear-1.md) | [−4.984](docs/measurements/reverse-gear-1.md) |
| 2 | 15 | [+15.175](docs/measurements/forward-gear-2.md) | [−15.078](docs/measurements/reverse-gear-2.md) |
| 3 | 30 | [+30.334](docs/measurements/forward-gear-3.md) | [−29.884](docs/measurements/reverse-gear-3.md) |

## 重新编译与验证

在 Windows 上，用安装了 **C51 9.61** 的 **Keil µVision 5** 打开 **StepMotor.uvproj**，选择 **StepMotor** 目标并执行 **Rebuild**。若要在重编译后自动回放按键输入序列，请在工程根目录打开 PowerShell，运行：

```powershell
.\Run-KeilSimulation.ps1
```

如果 Keil 位于其他目录，可用 `-UV4` 参数指定 `UV4.exe` 的路径。仓库还提供两项离线检查。在 Windows、macOS 或 Linux 上，使用 Python 3.8 及以上版本，在工程根目录运行以下命令即可，仅需 Python 标准库。

```sh
python Verification/check_trace.py
python Verification/check_shaft.py
```

第一项检查读取随附的 Keil 日志，核对按键响应、段码、换相顺序与停机状态，并重新生成相位测速表。第二项检查根据成对读数重算六组运动轴速和一组停机记录，并检查对应截图是否齐全。GitHub Actions 会在推送和提交拉取请求时自动执行这些离线检查。交互运行电路需安装 Proteus。

## 工程文件索引

| 路径 | 内容 |
| --- | --- |
| [StepMotor.pdsprj](StepMotor.pdsprj)、[Objects](Objects) | 可运行的 Proteus 工程、[完整原理图](docs/images/schematic.png)及预编译的 Intel HEX 固件 |
| [StepMotor.uvproj](StepMotor.uvproj)、[src](src)、[inc](inc) | Keil 工程、五个固件模块的 C 源文件及相应头文件 |
| [Simulate.ini](Simulate.ini) | Keil 调试器使用的按键输入时序及相位、显示信号采集脚本 |
| [Verification](Verification) | 编译日志、带时间戳的相位记录、测速表及轴角截图 |
| [验证指南（英文）](docs/verification.md) | 电路信号路径、按键验收顺序和测速步骤 |
| [贡献指南（英文）](CONTRIBUTING.md) | 如何报告仿真问题，以及提交修改前应执行的检查 |

## 许可证

本项目的原创固件、电路设计、文档和验证脚本采用 [MIT 许可证](LICENSE)。Proteus、Keil 及其元件库由各自的厂商提供。
