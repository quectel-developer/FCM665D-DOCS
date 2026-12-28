# 移远 FCM665D 开发板（UniRTOS）开发文档

适用硬件：移远 **FCM665D EVB**（Wi-Fi 6 + 4G Cat.1 双网开发板，板载 FCM665D + EG800ZCN，原理图版本 **V1.2**）  
软件框架：**UniRTOS**  
AI 编程助手入口：[`llms.txt`](./llms.txt) ｜ 常见问题：[`FAQ.md`](./FAQ.md) ｜ 完整 83 篇文档目录：[`files/readme.md`](./files/readme.md)

---

## 上手前必读 5 条防坑规则

1. **路径与编码**：Windows 下工具链与工程路径必须是**纯英文、无空格**；`env_config.json` 必须以 **UTF-8（无 BOM）** 保存，并将 `build.module` 设为 `FCM665D`。
2. **安全烧录**：使用官方 **Quectel RTOS VS Code 插件**按默认分区烧录，**严禁手动勾选全擦（Erase All）或从 `0x0` 覆盖烧录 `all-app.bin`**，否则会破坏出厂 MAC 和射频校准分区。
3. **供电方式**：日常开发、烧录和串口调试插 Type-C（UART0）即可（Power 开关拨至 UART0 侧）；启用 4G 蜂窝或喇叭等高功耗功能须改用 DC 5V 供电（Power 开关拨至 DC 5V 侧）。
4. **双核串口路由**：UART0 默认接 CP 核，AP 核注册的自定义 CLI 命令需加 `ap_cmd ` 前缀执行。
5. **引脚版本核对**：按最新 **V1.2 原理图**核对，板载 `WIFI_LINK` 绿灯（D19）接 `QOSA_GPIO_51`（高电平点亮、低电平熄灭；仅极早期工程板为 `GPIO15`），开发时请以手头板卡丝印为准。

---

## 快速上手路径

1. [FCM665D 开发板介绍](./files/开发板介绍/001-FCM665D开发板介绍.md)（硬件接口、V1.2 引脚速查与硬件边界说明）
2. [开发准备](./files/快速上手/001-开发准备.md) → [环境搭建](./files/快速上手/002-环境搭建.md)
3. [创建第一个应用 - Hello World](./files/快速上手/003-创建第一个应用-Hello%20World.md) → [编译工程](./files/快速上手/004-编译工程.md)
4. [烧录固件](./files/快速上手/005-烧录固件.md) → [日志调试](./files/快速上手/006-日志调试.md)
5. [点亮 LED](./files/应用开发指南/002-点亮LED.md)（第一个外设 Demo）

## 硬件资料（V1.2）

- [QWIFI_EVB_KIT V1.2 原理图 PDF](./files/开发板介绍/hardware/QWIFI_EVB_KIT_V1.2_SCH_20261225.pdf)
- [QWIFI_EVB_KIT V1.2 3D 结构图 STEP](./files/开发板介绍/hardware/QWIFI_EVB_KIT_V1.2_3D.step)

## 常用外设与协议文档

- 外设驱动：[GPIO](./files/外设与驱动/001-GPIO.md) ｜ [UART](./files/外设与驱动/002-UART.md) ｜ [WLAN](./files/外设与驱动/009-WLAN.md) ｜ [BLE](./files/外设与驱动/010-BLE.md)
- 网络协议：[Socket](./files/网络与通信/网络协议/001-Socket.md) ｜ [SSL/TLS](./files/网络与通信/网络协议/002-SSL_TLS.md) ｜ [HTTP(S)](./files/网络与通信/网络协议/003-HTTP%28S%29.md) ｜ [MQTT](./files/网络与通信/网络协议/005-MQTT.md)
- 开发工具：[VS Code 插件教程](./files/开发工具/001-VS%20Code插件使用教程.md) ｜ [QCOM 教程](./files/开发工具/002-QCOM使用教程.md) ｜ [unirtos-cli 教程](./files/开发工具/003-unirtos-cli使用教程.md)
- 全量索引：[查看全部 83 篇文档](./files/readme.md)
