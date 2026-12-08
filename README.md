# Project GC V6.0

基于 STM32F407VETx 和 RT-Thread 的工创项目固件。仓库包含 STM32CubeMX 配置、应用线程和设备代码。

![STM32F407 与 RT-Thread 工程结构](assets/readme/hero.svg)

[![STM32](https://img.shields.io/badge/STM32F407VETx-162823?style=flat-square&logo=stmicroelectronics&logoColor=dbe893)](https://www.st.com/) [![RT-Thread](https://img.shields.io/badge/RT--Thread-162823?style=flat-square&logoColor=dbe893)](https://www.rt-thread.org/) [![STM32CubeMX](https://img.shields.io/badge/STM32CubeMX-162823?style=flat-square&logoColor=dbe893)](Project_GC.ioc) [![Keil MDK](https://img.shields.io/badge/Keil_MDK--ARM-162823?style=flat-square&logoColor=dbe893)](MDK-ARM)

[从哪里开始](#从哪里开始) · [应用线程](#应用线程) · [设备模块](#设备模块) · [构建](#构建)

## 从哪里开始

| 入口 | 可以看到什么 |
| --- | --- |
| [Project_GC.ioc](Project_GC.ioc) | STM32CubeMX 工程配置：时钟树、外设、引脚分配与中间件。 |
| [User/Threads](User/Threads) | 串口、PID、舵机、步进电机、视觉等应用线程。 |
| [User/Devices](User/Devices) | 线程对应的设备模块，含传感器、执行器与算法。 |
| [User/Semaphore](User/Semaphore) | 线程间同步用的信号量定义。 |
| [RT-Thread 配置](RT-Thread/rtconfig.h) | 内核与组件配置：线程栈、优先级、组件裁剪。 |
| [Core](Core) | CubeMX 生成的启动代码、时钟与中断入口。 |
| [Drivers](Drivers) | STM32 HAL 驱动与 CMSIS。 |

## 应用线程

每个线程是一个独立的 RT-Thread 任务，负责一类外设或一段控制逻辑。

| 线程 | 职责 |
| --- | --- |
| [Start_Thread.c](User/Threads/Start_Thread.c) | 系统启动与线程创建入口。 |
| [Uart_Thread.c](User/Threads/Uart_Thread.c) | 串口收发与协议解析。 |
| [Pid_Thread.c](User/Threads/Pid_Thread.c) | PID 控制计算。 |
| [Servo_Thread.c](User/Threads/Servo_Thread.c) | 舵机角度控制。 |
| [StepMotor_Thread.c](User/Threads/StepMotor_Thread.c) | 步进电机脉冲与加减速。 |
| [Vision_Thread.c](User/Threads/Vision_Thread.c) | 视觉模块数据处理。 |
| [Wit_Thread.c](User/Threads/Wit_Thread.c) | 维特姿态传感器数据读取。 |
| [MTF01_Thread.c](User/Threads/MTF01_Thread.c) | MTF-01 激光测距模块。 |

## 设备模块

`User/Devices` 按器件或算法分目录，与线程一一对应：

`Fuzzy` · `MTF-01` · `OLED` · `Servo` · `StepMotor` · `Vision` · `Wit` · `Y_Plot` · `pid`

## 构建

- **Keil MDK** · 打开 `MDK-ARM` 下的工程文件编译下载。
- **重新生成代码** · 用 STM32CubeMX 打开 `Project_GC.ioc`，注意保留 `User/` 下的手写代码位置。

## 验证状态

本页依据仓库源文件编写，构建和实机运行待复验。线程与设备的对应关系、参数取值和通信协议请以源码为准。
