<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# 创建第一个应用-Hello World

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-12-21 | Brice Ning | 文档创建 |
| 0.0.1 | 2026-12-21 | Brice Ning | 临时版本 |

本文档将介绍如何基于UniRTOS开发第一个Hello World应用，重点讲解如何使用unirtos-cli快速拉取SDK环境并创建新工程。关于unirtos-cli的完整功能说明，请参阅[unirtos-cli使用教程](../开发工具/003-unirtos-cli使用教程.md)。

## 查看远程可用示例

### 执行命令

打开新的PowerShell窗口，执行以下命令：

```bash
unirtos-cli ls-demos
```

执行结果如图所示：

![图 1](../images/d013-01.png)

## 创建Hello World新工程

> [!WARNING]
> **Windows 路径要求**：创建工程前，请先切换到**纯英文、不含空格**的目录（例如 `D:\unirtos_projects`）。Windows 下构建脚本对含空格路径会导致链接失败。

### 执行命令

继续在PowerShell窗口执行以下命令：

```bash
unirtos-cli new -r unirtos_helloworld_demos
```

执行完成后，unirtos-cli将自动从官方示例仓库下载[helloworld示例](https://github.com/UniRTOS/unirtos_helloworld_demos)，并生成新的项目工程。

执行结果如图所示：

![图 1](../images/d013-02.png)

![图 1](../images/d013-03.png)

### 命令格式与参数说明

```bash
unirtos-cli new [-r] <project-name> [-v <version>] [-d <project-dir>] [-f]
```

- **功能描述**：创建一个新的项目，支持两种模式：一是基于模板创建，二是直接基于现有示例创建。
- **参数说明**

| 参数 | 默认值 | 说明 |
| --- | --- | --- |
| project-name | 必填 | 项目名称（仅限名称，不可包含路径分隔符），与-r同时使用时为远程示例名称。 |
| -r, --from-demo | 关闭 | 基于远程已有的示例创建项目。 |
| -v, --version | 省略 | 指定远程示例的版本（支持 1.0.0、v1.0.0 等格式）。该参数仅可与参数-r同时使用；省略时自动选用最新版本。 |
| -d, --project-dir | .（当前目录） | 指定项目基目录。项目最终会生成在 `<project-dir>/<project-name>` 路径下。 |
| -f, --force | 关闭 | 强制更新/demos/manifests后再基于示例创建。该参数仅可与-r同时使用。 |

## 初始化工程环境

### 执行命令

打开PowerShell窗口，进入[上一步](../快速上手/003-创建第一个应用-Hello%20World.md)创建的工程目录（*unirtos_helloworld_demos-{版本号}*），根据实际需求修改工程根目录下的*env_config.json*，详见[unirtos-cli使用教程](../开发工具/003-unirtos-cli使用教程.md)。执行以下命令初始化工程环境：

> [!IMPORTANT]
> **修改 `env_config.json` 注意事项**：
> 1. 模板默认配置中的 `build.module` 可能为其他型号（如 `EG800ZCN_LA`），在 FCM665D 开发板上请确认将其改为 `FCM665D`。
> 2. 编辑并保存 `env_config.json` 时，请务必使用 **UTF-8（无 BOM）** 编码（推荐用 VS Code 编辑）；避免用旧版 Windows 记事本或 PowerShell 默认编码保存带 BOM 头的文件，否则 `unirtos-cli` 会报 `Unexpected UTF-8 BOM` 错误。

```bash
unirtos-cli env-setup
```

执行命令后，unirtos-cli会根据*env_config.json*的配置从远程拉取SDK到本地。后续拉取相同版本时，将直接复用本地已缓存的SDK，无需再次从远程下载。

命令执行结果如图所示：

![图 1](../images/d013-04.png)

## 使用VS Code打开工程

环境拉取完成后，项目目录下会自动生成一个VS Code工作区文件。双击打开该文件，工作区将同时包含当前项目及拉取的SDK，方便在VS Code中直接查看SDK中的函数头文件、附加组件等内容。

![图 1](../images/d013-05.png)

> [!TIP]
> 如需了解如何使用VS Code插件，参考[VS Code插件使用教程](../开发工具/001-VS%20Code插件使用教程.md)。

