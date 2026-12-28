# FCM665D 常见问题

[返回首页](./README.md) ｜ [AI 入口（llms.txt）](./llms.txt)

以下高频问题结合实测与配套资料整理，更多专项问题请查阅下方分类文档。

## 找不到 git、python 或 unirtos 命令

确认相应工具已安装并添加到 `PATH`，重新打开 PowerShell 后检查：

```powershell
python --version
git --version
unirtos.exe --version
unirtos-cli version
```

其中 `unirtos` 由 UniRTOS 工具链提供，安装 `unirtos-cli` 后仍需单独安装工具链。Windows 下工具链与工程路径均须为**纯英文、无空格**。

参考：[环境搭建](./files/快速上手/002-环境搭建.md)。

## 编译报错或 `unirtos-cli` 崩溃

1. 检查工程路径是否含中文或空格。
2. 检查 `env_config.json` 是否保存为 **UTF-8（无 BOM）**，且 `build.module` 为 `FCM665D`。
3. 确认在包含 `env_config.json` 的目录执行：

```powershell
unirtos-cli env-setup
unirtos-cli build
```

`unirtos-cli ls-sdk` 默认显示本地版本；查看远端可用版本请使用 `unirtos-cli ls-sdk -r`。

## SDK 或示例列表未更新 / 切换镜像源

Manifest 默认有一小时缓存，可强制刷新：

```powershell
unirtos-cli ls-sdk -r -f
unirtos-cli ls-demos -f
```

切换国内镜像或恢复 GitHub 源：

```powershell
unirtos-cli git-mirror
unirtos-cli git-mirror gitee
unirtos-cli git-mirror github
```

参考：[unirtos-cli 使用教程](./files/开发工具/003-unirtos-cli使用教程.md)。

## 找不到开发板 COM 端口，或串口被占用

- 确认 USB 数据线连接到 UART0，且 Power 开关拨至 UART0 侧（日常开发与烧录可直接 USB 供电；使用 4G 蜂窝或喇叭等高功耗功能须改接 DC 5V 并拨至 DC 5V 侧）。
- 检查 CH343 串口驱动，在 Windows 设备管理器中确认实际 COM 号。
- Quectel RTOS VS Code 插件烧录与 QCOM 共用同一串口时，烧录前请先关闭 QCOM 串口。

> [!CAUTION]
> 使用 Quectel RTOS VS Code 插件烧录时**直接按默认分区烧录即可，严禁手动勾选全擦（Erase All）或从 `0x0` 覆盖烧录 `all-app.bin`**，否则会破坏出厂 MAC 和射频校准分区。

参考：[烧录固件](./files/快速上手/005-烧录固件.md)、[QCOM 使用教程](./files/开发工具/002-QCOM使用教程.md)。

## 烧录成功后看不到日志，或输入 CLI 命令报 `cmd NOT found`

- 使用 QCOM 打开 UART0 对应串口（115200、8N1、无流控），按复位键重新上电。
- UART0 默认接入 CP 核，AP 核注册的自定义 CLI 命令需加 **`ap_cmd `** 前缀执行。

参考：[日志调试](./files/快速上手/006-日志调试.md)、[日志接口](./files/系统功能/008-日志.md)。

## 分类 FAQ 文档

### 开发环境和工具

- 分类概览：[开发环境和工具](./files/FAQ/001-%E5%BC%80%E5%8F%91%E7%8E%AF%E5%A2%83%E5%92%8C%E5%B7%A5%E5%85%B7.md)
- [开发板常见问题](./files/FAQ/%E5%BC%80%E5%8F%91%E7%8E%AF%E5%A2%83%E5%92%8C%E5%B7%A5%E5%85%B7/001-%E5%BC%80%E5%8F%91%E6%9D%BF%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)

### 软件开发

- 分类概览：[软件开发](./files/FAQ/002-%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91.md)
- [文件系统常见问题](./files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/001-%E6%96%87%E4%BB%B6%E7%B3%BB%E7%BB%9F%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [多线程开发常见问题](./files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/002-%E5%A4%9A%E7%BA%BF%E7%A8%8B%E5%BC%80%E5%8F%91%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [应用框架常见问题](./files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/003-%E5%BA%94%E7%94%A8%E6%A1%86%E6%9E%B6%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [电源与开关机问题](./files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/004-%E7%94%B5%E6%BA%90%E4%B8%8E%E5%BC%80%E5%85%B3%E6%9C%BA%E9%97%AE%E9%A2%98.md)

### 硬件功能

- 分类概览：[硬件功能](./files/FAQ/003-%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD.md)
- [BSP功能常见问题](./files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/001-BSP%E5%8A%9F%E8%83%BD%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [PWM控制相关问题](./files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/003-PWM%E6%8E%A7%E5%88%B6%E7%9B%B8%E5%85%B3%E9%97%AE%E9%A2%98.md)
- [串口通信问题](./files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/004-%E4%B8%B2%E5%8F%A3%E9%80%9A%E4%BF%A1%E9%97%AE%E9%A2%98.md)

### 网络相关功能

- [TCPIP常见问题](./files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/001-TCPIP%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [FOTA常见问题](./files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/002-FOTA%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
- [IoT平台相关常见问题](./files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/003-IoT%E5%B9%B3%E5%8F%B0%E7%9B%B8%E5%85%B3%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.md)
