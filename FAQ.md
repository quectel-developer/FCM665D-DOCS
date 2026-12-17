# FCM665D 常见问题

[返回快速使用指导](./readme.md)

以下操作问题依据配套的 unirtos-cli、QCOM 和快速上手资料整理。更多问题请查阅下方分类 PDF。

## 找不到 git、python 或 unirtos 命令

确认相应工具已安装并添加到 `PATH`，重新打开 PowerShell 后检查：

```powershell
python --version
git --version
unirtos.exe --version
unirtos-cli version
```

其中 `unirtos` 由 UniRTOS 工具链提供，安装 `unirtos-cli` 后仍需单独安装工具链。

参考：[环境搭建](./files/快速上手/002-环境搭建.pdf)。

## 编译时提示找不到指定 SDK

确认在包含 `env_config.json` 的应用目录执行命令，检查 `sdk.version`，然后运行：

```powershell
unirtos-cli env-setup
unirtos-cli build
```

`unirtos-cli ls-sdk` 默认显示本地版本；查看远端可用版本请使用 `unirtos-cli ls-sdk -r`。

## SDK 或示例列表未更新

配套教程说明 Manifest 默认使用一小时缓存，可通过以下命令强制刷新：

```powershell
unirtos-cli ls-sdk -r -f
unirtos-cli ls-demos -f
```

## 下载 SDK 时需要切换镜像源

可先查询当前镜像源，再根据网络环境切换至教程支持的源：

```powershell
unirtos-cli git-mirror
unirtos-cli git-mirror gitee
```

恢复 GitHub 源时执行 `unirtos-cli git-mirror github`。

以上 SDK 管理问题参考：[unirtos-cli 使用教程](./files/开发工具/003-unirtos-cli使用教程.pdf)。

## 找不到开发板 COM 端口，或串口被占用

- 确认 DC 5V 供电正常、USB 数据线连接到 UART0。
- 检查 CH343 串口驱动，必要时更换 USB 接口或数据线。
- 在 Windows 设备管理器中确认实际 COM 号，不要照抄截图端口号。
- BKFIL 与 QCOM 使用同一个串口时，先关闭当前占用端口的程序，再打开另一个工具。

参考：[烧录固件](./files/快速上手/005-烧录固件.pdf)、[QCOM 使用教程](./files/开发工具/002-QCOM使用教程.pdf)。

## 烧录成功后看不到 Hello World 日志

使用 QCOM 打开 UART0 对应串口，按配套示例设置为 115200、8N1、无流控。打开串口后按复位键或重新上电，确认烧录的是本次 Hello World 工程输出的 `all-app.bin`。仍无预期输出时，检查应用中的日志调用级别和配置的输出级别。

参考：[日志调试](./files/快速上手/006-日志调试.pdf)、[日志接口](./files/系统功能/008-日志.pdf)。

## 分类 FAQ 文档

### 开发环境和工具

- 分类概览：[开发环境和工具](files/FAQ/001-%E5%BC%80%E5%8F%91%E7%8E%AF%E5%A2%83%E5%92%8C%E5%B7%A5%E5%85%B7.pdf)
- [开发板常见问题](files/FAQ/%E5%BC%80%E5%8F%91%E7%8E%AF%E5%A2%83%E5%92%8C%E5%B7%A5%E5%85%B7/001-%E5%BC%80%E5%8F%91%E6%9D%BF%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)

### 软件开发

- 分类概览：[软件开发](files/FAQ/002-%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91.pdf)
- [文件系统常见问题](files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/001-%E6%96%87%E4%BB%B6%E7%B3%BB%E7%BB%9F%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [多线程开发常见问题](files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/002-%E5%A4%9A%E7%BA%BF%E7%A8%8B%E5%BC%80%E5%8F%91%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [应用框架常见问题](files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/003-%E5%BA%94%E7%94%A8%E6%A1%86%E6%9E%B6%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [电源与开关机问题](files/FAQ/%E8%BD%AF%E4%BB%B6%E5%BC%80%E5%8F%91/004-%E7%94%B5%E6%BA%90%E4%B8%8E%E5%BC%80%E5%85%B3%E6%9C%BA%E9%97%AE%E9%A2%98.pdf)

### 硬件功能

- 分类概览：[硬件功能](files/FAQ/003-%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD.pdf)
- [BSP功能常见问题](files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/001-BSP%E5%8A%9F%E8%83%BD%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [功耗常见问题](files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/002-%E5%8A%9F%E8%80%97%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [PWM控制相关问题](files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/003-PWM%E6%8E%A7%E5%88%B6%E7%9B%B8%E5%85%B3%E9%97%AE%E9%A2%98.pdf)
- [串口通信问题](files/FAQ/%E7%A1%AC%E4%BB%B6%E5%8A%9F%E8%83%BD/004-%E4%B8%B2%E5%8F%A3%E9%80%9A%E4%BF%A1%E9%97%AE%E9%A2%98.pdf)

### 网络相关功能

- 分类概览：[网络相关功能](files/FAQ/004-%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD.pdf)
- [TCPIP常见问题](files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/001-TCPIP%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [FOTA常见问题](files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/002-FOTA%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [IoT平台相关常见问题](files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/003-IoT%E5%B9%B3%E5%8F%B0%E7%9B%B8%E5%85%B3%E5%B8%B8%E8%A7%81%E9%97%AE%E9%A2%98.pdf)
- [信号问题](files/FAQ/%E7%BD%91%E7%BB%9C%E7%9B%B8%E5%85%B3%E5%8A%9F%E8%83%BD/004-%E4%BF%A1%E5%8F%B7%E9%97%AE%E9%A2%98.pdf)
