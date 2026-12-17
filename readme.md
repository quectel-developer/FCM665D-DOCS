# FCM665D EVB 开发指南

> **适用硬件：** Quectel FCM665D EVB
>
> **开发框架：** UniRTOS
>
> **开发环境：** Windows 10 / Windows 11
>
> **核心内容：** 开发准备 · 环境搭建 · Hello World · 固件编译 · 烧录 · 日志调试

本指南依据仓库内的 FCM665D / UniRTOS 配套资料整理，帮助首次使用开发板的用户完成 Hello World 应用的编译、烧录与运行验证。SDK、工具及硬件版本请以实际交付内容为准。

## 目录

- [文档概览](#文档概览)
- [开发板介绍](#开发板介绍)
- [开发准备](#开发准备)
- [环境搭建](#环境搭建)
- [创建 Hello World 工程](#创建-hello-world-工程)
- [编译固件](#编译固件)
- [烧录固件](#烧录固件)
- [日志调试与运行验证](#日志调试与运行验证)
- [专项开发文档](#专项开发文档)
- [常见问题](#常见问题)
- [修订记录](#修订记录)

## 文档概览

首次开发建议按以下顺序操作：

**准备开发板与工具 → 安装开发环境 → 创建示例工程 → 配置并拉取 SDK → 编译固件 → BKFIL 烧录 → QCOM 验证日志。**

仓库目录结构：

```text
FCM665D-DOCS/
├── readme.md             # 快速使用指导
├── FAQ.md                # 常见问题与分类索引
├── files/                # 原始 PDF 及完整文档索引
│   ├── readme.md
│   ├── 001-UniRTOS概述.pdf
│   ├── ...               # 其余分类概览 PDF
│   ├── UniRTOS概述/
│   ├── 快速上手/
│   ├── 系统功能/
│   ├── 外设与驱动/
│   ├── 网络与通信/
│   ├── 应用开发指南/
│   ├── 开发板介绍/
│   ├── 开发工具/
│   └── FAQ/
└── media/                # 从配套 PDF 提取的板卡图与操作截图
```

所有原始 PDF 均保留在 `files/` 下，可通过[完整文档索引](./files/readme.md)查阅。该仓库用于存放开发文档；应用示例、SDK 和依赖库通过 `unirtos-cli` 获取。

## 开发板介绍

FCM665D EVB 搭载移远 FCM665D 系列模组。本文图片对应 EVB V1.0，接口及器件配置以实际板卡版本为准。

![FCM665D EVB V1.0](./media/fcm665d-evb.png)

| 项目 | 说明 |
| --- | --- |
| 供电 | DC 5V 输入 |
| 烧录与调试 | Type-C 转串口，快速上手使用 UART0 |
| GPIO | 29 个 3.3V 电平数字 GPIO 引脚，支持外设功能复用 |
| 复位 | 1 路复位按键 |
| 接口与扩展 | USB、以太网、板载蜂窝模组 |
| 音频 | 板载 MIC、SPK 接口 |
| 指示灯 | 电源指示灯、蜂窝状态灯、用户自定义指示灯 |

开发板设计框图：

![FCM665D 开发板设计框图](./media/fcm665d-block-diagram.png)

详细说明：[FCM665D 开发板介绍](./files/开发板介绍/001-FCM665D开发板介绍.pdf)、[UniRTOS 介绍](./files/UniRTOS概述/001-UniRTOS介绍.pdf)、[支持型号列表](./files/UniRTOS概述/002-支持型号列表.pdf)。

## 开发准备

### 硬件

| 设备 | 用途 |
| --- | --- |
| FCM665D 开发板 | 应用开发与运行验证 |
| DC 5V 电源适配器 | 开发板供电 |
| USB-A 转 USB-C 数据线 | 连接 PC 与开发板 UART0 |
| Windows 10 / Windows 11 PC | 编译、烧录与日志调试 |

### 软件

下表版本要求来自随附的[开发准备](./files/快速上手/001-开发准备.pdf)及 [unirtos-cli 使用教程](./files/开发工具/003-unirtos-cli使用教程.pdf)。下载入口沿用原资料中的链接。

| 工具 | 版本要求 / 用途 | 获取方式 |
| --- | --- | --- |
| UniRTOS 工具链 | 1.0.5 及以上；提供 `unirtos` 编译命令 | [工具链下载](https://www.quectel.com.cn/download/unirtos-%e4%ba%a4%e5%8f%89%e7%bc%96%e8%af%91%e5%b7%a5%e5%85%b7%e9%93%be) |
| Python | 3.12 及以上；运行 CLI | [Python 官网](https://www.python.org/) |
| Git | 2.40 及以上；获取 SDK 与依赖库 | [Git for Windows](https://git-scm.com/install/windows) |
| unirtos-cli | 1.0.20 及以上；创建工程、管理 SDK、编译 | 使用 pip 安装，见下文 |
| CH343 系列驱动 | 识别开发板 USB 串口 | [CH343 驱动](https://www.wch.cn/downloads/CH343SER_EXE.html) |
| BKFIL | FCM665D 固件烧录 | [Windows 版下载](https://dl.bekencorp.com/tools/bkfil/v4/gui/windows) |
| QCOM | 串口日志查看与保存 | [移远下载专区](https://www.quectel.com.cn/download-zone)，搜索 `QCOM` |
| VS Code（可选） | 浏览应用和 SDK 工作区 | 参阅 [VS Code 插件使用教程](./files/开发工具/001-VS%20Code插件使用教程.pdf) |

## 环境搭建

### 1. 安装工具链、Python 与 Git

1. 解压工具链安装包，运行 `unirtos-toolchain.exe`，按提示完成安装。原文默认安装目录为 `D:\unirtos-toolchain`。
2. 安装 Python，勾选 **Add python.exe to PATH**。
3. 安装 Git，并确保 Git 可在终端中使用。
4. 安装完成后，重新打开 PowerShell，检查版本：

```powershell
unirtos.exe --version
python --version
git --version
```

各命令应输出相应版本信息。如提示找不到命令，请检查安装路径及 `PATH`，然后重新打开终端。

### 2. 安装 unirtos-cli

在 PowerShell 中执行：

```powershell
python -m pip install unirtos-cli
unirtos-cli version
```

已有旧版时，可执行：

```powershell
python -m pip install --upgrade unirtos-cli
```

### 3. 安装串口驱动与调试工具

- 安装 CH343 系列串口驱动，连接开发板后在 Windows 设备管理器中确认 COM 端口。
- 解压 BKFIL 工具包，运行 `BKFIL.exe`。
- 下载并解压 QCOM，按配套说明启动工具。

详细安装截图见[环境搭建](./files/快速上手/002-环境搭建.pdf)。

## 创建 Hello World 工程

### 1. 查看示例并创建工程

在用于存放应用的工作目录打开 PowerShell，执行：

```powershell
unirtos-cli ls-demos
unirtos-cli new -r unirtos_helloworld_demos
```

创建完成后，工具会生成带版本后缀的目录，例如 `unirtos_helloworld_demos-1.0.1`。进入命令实际输出的工程目录；以下 `1.0.1` 仅为原资料示例版本：

```powershell
cd .\unirtos_helloworld_demos-1.0.1
```

### 2. 检查环境配置

打开工程内的 `env_config.json`，确认以下字段：

| 字段 | 配置说明 |
| --- | --- |
| `build.module` | 设置为 `FCM665D` |
| `build.version` | 固件版本字符串，可在编译时通过 `-v` 覆盖 |
| `sdk.version` | 选择与示例匹配、实际可用的 SDK 版本 |
| `libraries.list` | 保留示例所需依赖，并按应用需求调整 |
| `unirtos_root` | 留空时使用默认缓存目录 `C:\Users\<用户名>\.unirtos` |

查询远程可用 SDK 版本：

```powershell
unirtos-cli ls-sdk -r
```

以下配置摘自配套教程的结构，SDK `1.0.6` 仅为示例。请根据可用版本和项目依赖修改现有配置，不要直接覆盖示例已有的依赖列表：

```json
{
  "unirtos_root": "",
  "build": {
    "module": "FCM665D",
    "version": "FCM665D_20261208"
  },
  "sdk": {
    "version": "1.0.6"
  },
  "libraries": {
    "list": []
  }
}
```

### 3. 拉取 SDK 与依赖

在包含 `env_config.json` 的工程目录执行：

```powershell
unirtos-cli env-setup
```

工具按配置下载 SDK 和依赖库，相同版本可复用本地缓存。完成后会生成 `.code-workspace` 文件，可用 VS Code 打开应用、SDK 和依赖库。

工程结构示例：

```text
unirtos_helloworld_demos-1.0.1/
├── CMakeLists.txt
├── env_config.json
├── hello_world.c
├── README.md
└── unirtos_helloworld_demos-1.0.1.code-workspace
```

SDK 默认位于 `C:\Users\<用户名>\.unirtos\sdk\`，包含 `cmake/`、`qos_applications/`、`qos_components/`、`qos_kernel/`、`qos_tools/` 等目录。

完整说明：[创建第一个应用 — Hello World](./files/快速上手/003-创建第一个应用-Hello%20World.pdf)、[unirtos-cli 使用教程](./files/开发工具/003-unirtos-cli使用教程.pdf)。

## 编译固件

在 Hello World 工程目录执行：

```powershell
unirtos-cli build -m FCM665D -v FCM665D_20261208
```

其中 `-m` 指定模块型号，`-v` 指定固件版本字符串。`FCM665D_20261208` 为原资料中的示例版本名，可按项目需要修改；它与 `sdk.version` 是不同的配置项。

使用 `env_config.json` 中的默认配置编译时，执行：

```powershell
unirtos-cli build
```

编译成功后，产物位于：

```text
<工程目录>/qos_build/release/<固件版本>/
```

对上面的显式版本命令，烧录文件路径为：

```text
qos_build/release/FCM665D_20261208/all-app.bin
```

确认构建日志显示成功，并检查 `all-app.bin` 已生成，再进入烧录步骤。详细参数见[编译工程](./files/快速上手/004-编译工程.pdf)。

## 烧录固件

### 1. 连接开发板

1. 将 DC 5V 电源适配器接到开发板电源接口。
2. 使用 USB-A 转 USB-C 数据线连接 PC 与开发板 **UART0**。
3. 将 **Power** 开关拨向 DC 5V 电源接口一侧，确认 **POW LED** 红灯亮起。
4. 在设备管理器中确认 UART0 对应的 COM 端口。

![DC 5V、Power 开关与 UART0 位置](./media/fcm665d-uart0-connection.png)

### 2. 使用 BKFIL 烧录

1. 关闭 QCOM 等可能占用目标串口的程序。
2. 打开 `BKFIL.exe`，选择 **研发模式**。
3. 加载本次编译生成的 `qos_build/release/<固件版本>/all-app.bin`。
4. 选择开发板 UART0 对应的 COM 端口。原文截图中的烧录波特率为 **2000000**，应用复位波特率为 **115200**；实际设置请结合配套工具及板卡说明确认。
5. 点击 **烧录**，等待擦除与下载结束，确认工具显示成功。

![BKFIL 串口选择](./media/bkfil-serial-port.png)

![BKFIL 烧录成功](./media/bkfil-success.png)

截图中的 COM 号和工具版本仅为示例，请选择本机识别到的端口。完整操作截图见[烧录固件](./files/快速上手/005-烧录固件.pdf)。

## 日志调试与运行验证

烧录结束后，关闭 BKFIL 或释放串口，再用 QCOM 打开同一个 UART0 端口。

| 参数 | 设置 |
| --- | --- |
| COM Port | 开发板 UART0 对应端口 |
| Baudrate | 115200（配套示例值） |
| ByteSize | 8 |
| Parity | None |
| StopBits | 1 |
| Flow Control | No Ctrl Flow |

点击 **Open Port**，确认状态栏显示 `Open COM Port Success`，随后按开发板复位键或重新上电。

原资料中的 Hello World 示例日志包含以下内容，计数持续递增：

```text
enter hello world demo !!!
hello world count=0
hello world count=1
hello world count=2
```

![QCOM 查看 Hello World 日志](./media/qcom-hello-world.png)

看到启动日志及 Hello World 计数输出，说明示例已运行。若日志为空或不符合预期，检查端口、串口参数、供电与复位，并核对日志调用级别及配置的输出级别。

进一步说明：[日志调试](./files/快速上手/006-日志调试.pdf)、[QCOM 使用教程](./files/开发工具/002-QCOM使用教程.pdf)、[日志接口](./files/系统功能/008-日志.pdf)。

## 专项开发文档

| 开发目标 | 推荐文档 |
| --- | --- |
| 了解框架与支持型号 | [UniRTOS 概述](./files/001-UniRTOS概述.pdf) · [型号列表](./files/UniRTOS概述/002-支持型号列表.pdf) |
| 首次编译、烧录和调试 | [快速上手索引](./files/readme.md#快速上手) |
| 多线程、内存、同步通信、定时器 | [系统功能索引](./files/readme.md#系统功能) |
| 低功耗、NV、日志、FOTA、文件系统 | [系统功能索引](./files/readme.md#系统功能) |
| GPIO、UART、IIC、SPI、ADC、PWM、RTC、LCD | [外设与驱动索引](./files/readme.md#外设与驱动) |
| Wi-Fi 与 BLE | [WLAN](./files/外设与驱动/009-WLAN.pdf) · [BLE](./files/外设与驱动/010-BLE.pdf) |
| Socket、TLS、HTTP、MQTT 等网络协议 | [网络与通信索引](./files/readme.md#网络与通信) |
| Wi-Fi Scan 与加解密 | [网络与通信索引](./files/readme.md#网络与通信) |
| 应用程序、LED 示例、异常及 Dump 处理 | [应用开发指南索引](./files/readme.md#应用开发指南) |
| 开发板接口与框图 | [FCM665D 开发板介绍](./files/开发板介绍/001-FCM665D开发板介绍.pdf) |
| VS Code、QCOM、unirtos-cli | [开发工具索引](./files/readme.md#开发工具) |

## 常见问题

参阅 [FAQ](./FAQ.md)，包含工具安装、SDK 获取、串口调试及原始 FAQ 分类文档入口。

## 修订记录

| 日期 | 内容 |
| --- | --- |
| 2026-12-17 | 整理 FCM665D 开发资料，新增快速使用指导、文档索引与 FAQ 导航。 |

本文依据随附 PDF 整理；原始资料的版本、修订记录和版权声明保留在各 PDF 中。
