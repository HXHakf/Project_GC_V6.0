# Project GC V6.0

基于 STM32F407VETx 和 RT-Thread 的工创项目固件。仓库包含 STM32CubeMX 配置、应用线程和设备代码。

![STM32F407 与 RT-Thread 工程结构](assets/readme/hero.svg)

## 从哪里开始

- [Project_GC.ioc](Project_GC.ioc) · 查看 STM32CubeMX 工程配置。
- [User/Threads](User/Threads) · 查看串口、PID、舵机、步进电机等应用线程。
- [User/Devices](User/Devices) · 查看对应的设备模块。
- [RT-Thread 配置](RT-Thread/rtconfig.h) · 查看内核和组件配置。

**验证状态** · 本页依据仓库源文件编写，构建和实机运行待复验。
