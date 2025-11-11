# CLAUDE.md

本文件为 Claude Code (claude.ai/code) 在此代码仓库中工作时提供指导。

## 项目概述

这是一个基于 STM32F103C8T6 的嵌入式固件项目，使用 STM32CubeMX 和 CMake 构建。项目使用 STM32 HAL（硬件抽象层）库，为 ARM Cortex-M3 微控制器配置。

**硬件目标：**
- MCU: STM32F103C8T6 (Cortex-M3)
- Flash: 64KB
- RAM: 20KB
- 时钟: 72MHz（通过 HSE 配合 PLL 配置）

**当前配置：**
- 三个 GPIO 输出引脚配置为 RGB LED：
  - PA1: LED_R（红色 LED）
  - PA2: LED_G（绿色 LED）
  - PA3: LED_B（蓝色 LED）
- SWD 调试接口已启用（PA13/PA14）

## 构建系统

### 构建命令

项目使用 CMake 和 ARM GCC 工具链：

```bash
# 配置项目（首次或修改 CMakeLists.txt 后）
cmake -B cmake-build-debug-mingw-stm32

# 构建项目
cmake --build cmake-build-debug-mingw-stm32

# 清理构建
cmake --build cmake-build-debug-mingw-stm32 --target clean
```

构建输出为 ELF 文件：`projectL.elf`

### 烧录到设备

使用您喜欢的工具烧录生成的 ELF/HEX/BIN 文件：
- STM32CubeProgrammer
- OpenOCD
- ST-Link 工具

### 工具链要求

- `arm-none-eabi-gcc`（ARM GCC 工具链）必须在 PATH 中
- CMake 3.22 或更高版本

## 项目结构

```
projectL/
├── Core/
│   ├── Inc/              # 应用程序头文件
│   │   ├── main.h        # 主应用程序头文件，包含引脚定义
│   │   ├── gpio.h        # GPIO 配置头文件
│   │   └── stm32f1xx_*.h # HAL 配置和中断头文件
│   └── Src/              # 应用程序源文件
│       ├── main.c        # 主应用程序入口点和无限循环
│       ├── gpio.c        # GPIO 初始化（由 CubeMX 生成）
│       └── stm32f1xx_*.c # HAL MSP 和中断处理程序
├── Drivers/
│   ├── STM32F1xx_HAL_Driver/  # STM32 HAL 库
│   └── CMSIS/                  # ARM CMSIS 核心和设备头文件
├── cmake/
│   ├── gcc-arm-none-eabi.cmake # ARM GCC 工具链配置
│   └── stm32cubemx/            # CubeMX 生成的 CMake 配置
├── STM32F103XX_FLASH.ld        # STM32F103C8T6 的链接器脚本
├── startup_stm32f103xb.s       # 启动汇编代码
├── projectL.ioc                # STM32CubeMX 项目文件
└── CMakeLists.txt              # 根 CMake 配置
```

## 代码架构

### STM32CubeMX 集成

此项目由 STM32CubeMX（版本 6.15.0）管理。`.ioc` 文件定义硬件配置：

- **永远不要手动编辑** `Core/Src/` 和 `Core/Inc/` 中 `USER CODE` 区域之外的文件
- CubeMX 重新生成代码时会保留 `/* USER CODE BEGIN */` 和 `/* USER CODE END */` 标记之间的内容
- 修改硬件配置：在 STM32CubeMX 中打开 `projectL.ioc`，进行更改，然后重新生成代码

### 应用程序入口点

应用程序从 `Core/Src/main.c` 开始：
1. `HAL_Init()` - 初始化 HAL 库
2. `SystemClock_Config()` - 配置系统时钟为 72MHz
3. `MX_GPIO_Init()` - 初始化 GPIO 引脚
4. 主无限循环 - 用户应用程序代码

### 添加新外设

添加外设（UART、SPI、I2C、定时器等）时：
1. 在 STM32CubeMX 中打开 `projectL.ioc`
2. 在 GUI 中配置外设
3. 生成代码（这会自动更新 CMake 文件）
4. 在 `USER CODE` 区域添加用户代码

### 内存布局

定义在 `STM32F103XX_FLASH.ld` 中：
- Flash: 0x08000000 - 0x08010000 (64KB)
- RAM: 0x20000000 - 0x20005000 (20KB)
- 栈大小: 0x400 (1KB)
- 堆大小: 0x200 (512 字节)

## 开发工作流

### 修改应用程序代码

只在指定的 `USER CODE` 区域添加代码：

```c
/* USER CODE BEGIN <section_number> */
// 您的代码放在这里 - 不会被 CubeMX 重新生成覆盖
/* USER CODE END <section_number> */
```

`main.c` 中的常用区域：
- `USER CODE BEGIN Includes` - 添加自定义头文件
- `USER CODE BEGIN PV` - 私有变量
- `USER CODE BEGIN 2` - 初始化代码（主循环之前）
- `USER CODE BEGIN WHILE` - 主循环代码
- `USER CODE BEGIN 4` - 附加函数

### 添加自定义源文件

在 CubeMX 之外添加新的 `.c` 或 `.h` 文件：

1. 将文件放在 `Core/Src/` 和 `Core/Inc/`（或创建新目录）
2. 编辑根目录的 `CMakeLists.txt`：
   - 将源文件添加到 `target_sources(${CMAKE_PROJECT_NAME} PRIVATE ...)`
   - 将包含路径添加到 `target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ...)`

### HAL 库使用

项目使用 STM32 HAL 驱动（不是 LL 驱动）。要点：

- 所有 HAL 函数都以 `HAL_` 为前缀
- GPIO 操作：`HAL_GPIO_WritePin()`、`HAL_GPIO_ReadPin()`、`HAL_GPIO_TogglePin()`
- 延时：`HAL_Delay(ms)` - 使用 SysTick 定时器
- 引脚定义：使用 `main.h` 中的宏（例如 `LED_R_Pin`、`LED_R_GPIO_Port`）

### 调试

- SWD 接口在 PA13（SWDIO）和 PA14（SWCLK）上启用
- 使用任何兼容 ST-Link 的调试器
- `main.c` 中的 `Error_Handler()` 会禁用中断并在出错时进入无限循环

## 编译器和链接器设置

### 编译器标志（来自 `cmake/gcc-arm-none-eabi.cmake`）

- 目标：`-mcpu=cortex-m3`
- 调试：`-O0 -g3`
- 发布：`-Os -g0`
- 警告：`-Wall`
- 优化：`-fdata-sections -ffunction-sections`

### 链接器标志

- Nano specs 以减小二进制文件大小：`--specs=nano.specs`
- 垃圾回收：`-Wl,--gc-sections`
- 链接时打印内存使用：`-Wl,--print-memory-usage`
- 生成映射文件：`projectL.map`

## 重要说明

- **C 标准**：项目需要 C11 或更高版本
- **时钟配置**：从 8MHz HSE 通过 PLL（x9 倍频器）产生 72MHz 系统时钟
- **APB1**：36MHz（大多数外设使用）
- **APB2**：72MHz（ADC、TIM1 等快速外设使用）
- **启动代码**：`startup_stm32f103xb.s` 包含向量表和 Reset_Handler
