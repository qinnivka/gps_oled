# STM32 GPS + I2C OLED 显示工程

基于 STM32F103 的 GPS 定位信息 OLED 显示 Demo，Keil MDK-ARM 构建。

## 硬件
- MCU: STM32F103 (Blue Pill 或同型)
- GPS 模块: NMEA-0183 协议 (解析 GGA/RMC 语句)
- 显示屏: I2C OLED (128×64, SSD1306)

## 目录结构
```
Core/Src/     用户代码 (GPSproc/OLED/usart) + CubeMX 生成文件
Drivers/      ST HAL 库 (STM32F1xx_HAL_Driver) + CMSIS
MDK-ARM/      Keil uVision 工程文件, 构建产物已忽略
```

## 使用
1. 用 Keil uVision 打开 `MDK-ARM/i2c_Oled.uvprojx`
2. 编译 → 烧录至 STM32F103
3. 连接 GPS 模块的 TX 至 USART1 RX (PA10), 波特率 9600-8N1
4. OLED 将显示 GPS 状态 (A/V), 时间, 坐标, 海拔

## 许可
- 用户自写代码 (`Core/Src/GPSproc.*`, `OLED.*`, `usart.*`): **MIT** — 见 [LICENSE](LICENSE)
- STM32 HAL 驱动 (`Drivers/STM32F1xx_HAL_Driver/`): BSD-3-Clause — 见 `Drivers/STM32F1xx_HAL_Driver/LICENSE.txt`
- CMSIS (`Drivers/CMSIS/`): Apache-2.0 — 见 `Drivers/CMSIS/LICENSE.txt`