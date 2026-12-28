<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# VS Code插件使用教程

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-06-10 | Lionel Zhang | 文档创建 |
| 0.0.2 | 2026-09-17 | Lionel Zhang | 临时版本 |

## 功能概述

为方便开发者使用[VS Code](https://code.visualstudio.com/)开发UniRTOS，团队特推出Quectel RTOS VS Code插件。

![图 1](../images/d067-01.png)

打开VS Code侧边栏的Quectel RTOS插件，切换为UniRTOS，主要功能如下图所示：

![图 1](../images/d067-02.png)

- **Welcome：**欢迎页与开发环境初始化。
- **Project**：创建全新的UniRTOS项目，自动将UniRTOS SDK拉取到本地，并生成用户指定名称的项目。
- **Demo**：创建附带Demo的UniRTOS新项目，同样会自动拉取SDK，并允许在创建时选择需要引入的Demo。
- **Open**：打开本地已有的UniRTOS项目。
- **Clean：**一键清理编译固件
- **Build**：一键编译固件，编译目标为新建项目时所选的模块型号。
- **Flash**：一键烧录固件，通过下载端口将编译好的固件烧录到目标模块。
- **Debug**：连接模块的Debug端口，实时查看模块输出的调试日志，便于程序调试。
- **Docs**：UniRTOS官方文档中心，可直接在VS Code中打开，便于查阅API文档等资料。
- **GitHub**：UniRTOS官方Github仓库，可直接在VS Code中打开，便于获取官方示例代码、SDK等资源。
- **Forum**：UniRTOS官方支持社区，用于获取技术支持、交流开发经验。
- **Website**：UniRTOS官方网站，用于获取UniRTOS最新动态与资讯。

## 插件安装

1. 点击VS Code左侧活动栏的“**Extensions**”图标；
2. 在插件搜索框中输入“**Quectel RTOS**”；
3. 在搜索列表中找到**Quectel RTOS**插件，点击“**Install**”按钮，完成插件安装。

![图 1](../images/d067-03.png)

## 插件使用方法

### 开发环境初始化。

1. 依次点击“**Quectel RTOS**” -> “**UniRTOS**”-> “**Welcome**”；

![图 1](../images/d067-04.png)

2. 依次安装UniRTOS Toolchain、Python、Git、Quectel UniRTOS Driver和UniRTOS CLI等组件

![图 1](../images/d067-05.png)

3. 最后点击Mark Done标记完成

![图 1](../images/d067-06.png)

### 创建新项目

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**”-> “**Project**”；

![图 1](../images/d067-07.png)

2. 点击后，如下必填字段将显示在面板中；

![图 1](../images/d067-08.png)

3. 选择开发板型号（以FCM665D为例）；

![图 1](../images/d067-09.png)

4. 在“Project name”栏中输入项目名称；

![图 1](../images/d067-10.png)

5. 在“Save location”栏点击“**Choose**”选择保存路径；

![图 1](../images/d067-11.png)

6. 选择路径后，点击SDK version选择需要的SDK版本，文档以1.0.7为例，使用时应选择最新版本

![图 1](../images/d067-12.png)

7. 选择需要的镜像/仓库源

![图 1](../images/d067-13.png)

8. 点击“**Create Project**”生成项目；

![图 1](../images/d067-14.png)

9. 右下角会显示创建进度；

![图 1](../images/d067-15.png)

10. 创建完成后，新项目将在VS Code中自动打开。

![图 1](../images/d067-16.png)

### 创建Demo项目

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**” -> “**Demo**”；

![图 1](../images/d067-17.png)

2. 创建Demo项目前，可选择创建新项目或使用当前项目；

![图 1](../images/d067-18.png)

3. 在“Demo Project”栏选择要创建的项目（以“Hello World”为例）；

![图 1](../images/d067-19.png)

4. 创建方法可参考创建新项目；

![图 1](../images/d067-20.png)

5. SDK和Demo项目克隆完成后，Demo项目将自动打开。

![图 1](../images/d067-21.png)

### 编译固件

**前提条件**

- 构建SDK前，请安装所有依赖项。
- 使用此功能前，请打开UniRTOS项目。

**操作步骤**

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**”-> “**Build**”;

![图 1](../images/d067-22.png)

2. 确认后，“**Output**”窗口将显示处理过程，最后显示成功消息。

![图 1](../images/d067-23.png)

### 烧录固件

**前提条件**

- 构建SDK前，请安装所有依赖项。
- 使用此功能前，请打开UniRTOS项目。

**操作步骤**

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**” -> “**Flash**”。

![图 1](../images/d067-24.png)

2. **Quectel RTOS**插件将自动检测端口和配置文件。

![图 1](../images/d067-25.png)

3. 点击“**Flash Firmware**”标签页，打开并显示处理过程，最终显示烧录成功。

![图 1](../images/d067-26.png)

![图 1](../images/d067-27.png)

### 清理固件

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**” -> “**Clean**”；

![图 1](../images/d067-28.png)

2. 右下角显示 Build files removed successfully. 清理成功

![图 1](../images/d067-29.png)

### 程序调试

1. 依次点击“**Quectel RTOS插件**” -> “**UniRTOS**” -> “**Debug**”；

![图 1](../images/d067-30.png)

2. 点击后将显示“**Serial Monitor**”，可实时查看模块输出的串口调试日志，便于程序调试。

![图 1](../images/d067-31.png)

