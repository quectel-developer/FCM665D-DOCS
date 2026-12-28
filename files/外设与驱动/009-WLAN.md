<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# WLAN

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-12-23 | Brice Ning | 文档创建 |
| 0.0.1 | 2026-12-23 | Brice Ning | 临时版本 |

## 功能概述

WLAN（Wireless Local Area Network，无线局域网）指基于 IEEE 802.11 系列协议、以无线方式互连的局域网。UniRTOS 的 WLAN 组件负责 STA（工作站）入网、AP（软热点）建网、IP/DNS 配置、链路状态查询与事件上报。

WLAN 与信道扫描共用同一套 Wi-Fi 射频资源，由内部无线电互斥锁串行化，因此同一时刻只允许一个操作改变射频状态。

> [!IMPORTANT]
> **前置配置**：使用本文档中的 WLAN 接口前，请先确认已在工程配置（Kconfig / `menuconfig`）中开启 WLAN 相关功能宏；未开启时可能出现编译无报错但无法连接 Wi-Fi 的现象。

### 工作模式

| 模式 | 说明 | 结果 |
| --- | --- | --- |
| STA | 作为工作站接入已有 AP，支持 DHCP 获取地址 | 可访问网络 |
| AP | 作为热点，其它设备接入本机，IP 必须静态配置 | 本机为网关 |
| APSTA | STA与AP 并存 | 两套接口同时工作 |

### 连接流程

**STA 模式**

1. 调用 *qosa_wlan_driver_init()*初始化 WLAN 驱动。
2. 注册 *qosa_wlan_register_status_cb()*，用于接收连接、断线、获取 IP 等事件。
3. 填写 *qosa_wlan_sta_config_t*：SSID、密码、是否 DHCP。
4. 调用 *qosa_wlan_start()*启动Wi-Fi。返回成功仅表示启动命令已下发，不代表已连接。
5. 在事件回调中等待 *QOSA_WLAN_EVT_STA_GOT_IP*，收到该事件后即可创建 Socket。
6. 结束时调用 *qosa_wlan_stop(QOSA_WLAN_MODE_STA)*。

**AP 模式**

1. 填写 *qosa_wlan_uap_config_t*：配置热点SSID、密码、安全类型、信道、静态 IP等信息。
2. 调用 *qosa_wlan_start()*启动AP。成功后回调 *QOSA_WLAN_EVT_AP_STARTED*。
3. 终端接入时回调 *QOSA_WLAN_EVT_AP_CONNECTED*，离开时回调 *QOSA_WLAN_EVT_AP_DISCONNECTED*。

## WLAN API

Wi-Fi Scan相关函数，详见[Wi-Fi Scan](../网络与通信/定位应用/001-Wi-Fi%20Scan.md)

### 头文件

*qosa_wlan.h*

### 函数概述

| 函数 | 描述 |
| --- | --- |
| qosa_wlan_driver_init() | 初始化 WLAN 驱动 |
| qosa_wlan_driver_deinit() | 反初始化 WLAN 驱动 |
| qosa_wlan_set_country_code() | 设置国家码 |
| qosa_wlan_get_country_code() | 获取国家码 |
| qosa_wlan_get_country() | 获取完整国家/信道配置 |
| qosa_wlan_get_channel() | 获取当前工作信道 |
| qosa_wlan_set_mac() | 设置 MAC 地址 |
| qosa_wlan_get_mac() | 获取 STA MAC 地址 |
| qosa_wlan_start() | 启动 STA / AP / APSTA |
| qosa_wlan_start_with_eap() | 启动企业网 EAP 连接 |
| qosa_wlan_stop() | 停止 STA / AP / APSTA |
| qosa_wlan_register_status_cb() | 注册状态事件回调 |
| qosa_wlan_get_link_status() | 获取链路状态 |
| qosa_wlan_get_ip_status() | 获取 IP 状态 |
| qosa_wlan_get_dns_server_max() | 查询 DNS 服务器条目数量 |
| qosa_wlan_set_dns_server() | 设置 DNS 服务器 |
| qosa_wlan_get_dns_server() | 读取 DNS 服务器 |
| qosa_wlan_check_ip_str_type() | 判断 IP 字符串类型 |
| qosa_wlan_is_uap_started() | 查询 AP 是否已启动 |
| qosa_wlan_is_sta_connected() | 查询 STA 是否已连接 |
| qosa_wlan_is_sta_ipv4_connected() | 查询 STA 是否已获取 IPv4 地址 |
| qosa_wlan_is_sta_ipv6_connected() | 查询 STA 是否已获取 IPv6 地址 |

### 函数详解

#### qosa_wlan_driver_init

- **功能描述** 初始化 WLAN 驱动。
- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_driver_init(void);
```

- **参数说明**

     无

- **返回值说明**

*QOSA_WLAN_SUCCESS*：函数执行成功

    其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> FCM665D平台上电自动初始化WLAN，默认返回成功

#### qosa_wlan_driver_deinit

- **功能描述**：反初始化 WLAN 驱动。
- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_driver_deinit(void);
```

- **参数说明**：无
- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> FCM665D平台不支持

#### qosa_wlan_set_country_code

- **功能描述**

     设置国家码。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_set_country_code(const char *country);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| country | 输入 | const char * | 国家码缓冲区，长度至少 3 字节：2 个字符的国家码 + 1 个字节结束符`\0`，例如 `"CN"`。 |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_get_country_code

- **功能描述**

     获取当前国家码。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_country_code(char *country);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| country | 输出 | char * | 国家码输出缓冲区 |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_get_country

- **功能描述**

     获取完整的国家/信道配置，包含信道起止范围与最大发射功率。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_country(qosa_wlan_country_t *ct);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ct | 输出 | qosa_wlan_country_t * | 国家配置，详见 [qosa_wlan_country_t](#qosa_wlan_country_t) |

- **返回值说明**

*QOSA_WLAN_SUCCESS*：函数执行成功

    其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_get_channel

- **功能描述**

     获取当前工作信道。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_channel(qosa_uint16_t *channel);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| channel | 输出 | qosa_uint16_t * | 当前信道号 |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败
- **功能描述**

     设置 MAC 地址。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_set_mac(const qosa_uint8_t *mac);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| mac | 输入 | const qosa_uint8_t * | 6 字节 MAC 地址 |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> FCM665D平台不支持

#### qosa_wlan_get_mac

- **功能描述**

     获取 STA 接口的 MAC 地址。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_mac(qosa_uint8_t *mac);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| mac | 输出 | qosa_uint8_t * | 输出缓冲区，需 6 字节 |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> 该接口固定查询 STA 接口的 MAC，AP 接口的 MAC 请通过 qosa_wlan_get_ip_status() 的 mac 字段获取。

#### qosa_wlan_start

- **功能描述**

启动 Wi-Fi，按 *network->mode* 同时或分别启动 STA 与 AP。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_start(const qosa_wlan_network_t *network);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| network | 输入 | const qosa_wlan_network_t * | 网络配置；详见 [qosa_wlan_network_t](#qosa_wlan_network_t) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> 返回QOSA_WLAN_SUCCESS 表示已启动流程，过程是异步的，事件由回调接收

#### qosa_wlan_start_with_eap

- **功能描述**

以 EAP 企业网认证方式启动 STA。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_start_with_eap(const qosa_wlan_network_t *network, qosa_wlan_eap_cfg_t *eap);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| network | 输入 | const qosa_wlan_network_t * | 网络配置；详见 [qosa_wlan_network_t](#qosa_wlan_network_t) |
| eap | 输入 | qosa_wlan_eap_cfg_t * | EAP 认证配置，详见 [qosa_wlan_eap_cfg_t](#qosa_wlan_eap_cfg_t) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> FCM665D平台不支持

#### qosa_wlan_stop

- **功能描述**

    停止Wi-Fi。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_stop(qosa_wlan_mode_e mode);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| mode | 输入 | qosa_wlan_mode_e | 需停止的WLAN工作模式；详见 [qosa_wlan_mode_e](#qosa_wlan_mode_e) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功。其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_register_status_cb

- **功能描述**：注册WLAN状态事件回调函数。
- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_register_status_cb(qosa_wlan_event_cb cb);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| cb | 输入 | qosa_wlan_event_cb | 事件回调函数，传入 QOSA_NULL 表示取消注册；详见[qosa_wlan_event_cb](#qosa_wlan_event_cb) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

##### qosa_wlan_event_cb

**功能描述**

     WLAN状态事件回调函数。

```c
typedef void (*qosa_wlan_event_cb)(void *param);
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| param | void * | 指向事件消息qosa_wlan_event_msg_t的指针，使用时需强制转换 |

#### qosa_wlan_get_link_status

- **功能描述**

     获取 STA 链路状态。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_link_status(qosa_wlan_link_status_t *status);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| status | 输出 | qosa_wlan_link_status_t * | 链路状态；详见 [qosa_wlan_link_status_t](#qosa_wlan_link_status_t) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_get_ip_status

- **功能描述**：获取指定接口的 IP 配置与 MAC 地址。
- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_ip_status(qosa_wlan_ip_status_t *status, qosa_wlan_mode_e interface);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| status | 输出 | qosa_wlan_ip_status_t * | IP 状态；详见[qosa_wlan_ip_status_t](#qosa_wlan_ip_status_t) |
| interface | 输入 | qosa_wlan_mode_e | WLAN工作模式；仅支持 QOSA_WLAN_MODE_STA 或 QOSA_WLAN_MODE_AP。详见[qosa_wlan_mode_e](#qosa_wlan_mode_e) |

- **返回值说明**：*QOSA_WLAN_SUCCESS*：函数执行成功其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_get_dns_server_max

- **功能描述**

     查询模块支持的DNS服务器数量上限。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_dns_server_max(qosa_size_t *max_count);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| max_count | 输出 | qosa_size_t * | 数量 |

- **返回值说明**

*QOSA_WLAN_SUCCESS*：函数执行成功

其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_set_dns_server

- **功能描述**：更新DNS服务器配置。
- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_set_dns_server(const qosa_wlan_dns_server_t servers[], qosa_size_t count);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| servers | 输入 | const qosa_wlan_dns_server_t | DNS服务器数组；详见 [qosa_wlan_dns_server_t](#qosa_wlan_dns_server_t) |
| count | 输入 | qosa_size_t | 数组元素个数，必须严格等于 `qosa_wlan_get_dns_server_max()` 的返回值（条数不匹配可能导致内存越界或覆写） |

- **返回值说明**

*QOSA_WLAN_SUCCESS*：函数执行成功

其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

> [!TIP]
> IPv4 必须为标准点分十进制，拒绝带前导 0 的写法（如 010.1.1.1 会被判为非法）。

#### qosa_wlan_get_dns_server

- **功能描述**

     获取当前 DNS 服务器配置。

- **函数原型**

```c
qosa_wlan_errcode_e qosa_wlan_get_dns_server(qosa_wlan_dns_server_t servers[], qosa_size_t count);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| servers | 输出 | qosa_wlan_dns_server_t | 输出数组，需按最大条目数分配 |
| count | 输入 | qosa_size_t | 数组元素个数，必须严格等于 qosa_wlan_get_dns_server_max() 的返回值 |

- **返回值说明**

*QOSA_WLAN_SUCCESS*：函数执行成功

    其他值（详见[qosa_wlan_errcode_e](#qosa_wlan_errcode_e)）：函数执行失败

#### qosa_wlan_check_ip_str_type

- **功能描述**

     判断 IP 字符串的地址族。

- **函数原型**

```c
qosa_wlan_ip_type_e qosa_wlan_check_ip_str_type(const char *ip);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ip | 输入 | const char * | 待判断的 IP 字符串 |

- **返回值说明**

     详见[qosa_wlan_ip_type_e](#qosa_wlan_ip_type_e)

#### qosa_wlan_is_uap_started

- **功能描述**

     查询AP是否已启动。

- **函数原型**

```c
qosa_bool_t qosa_wlan_is_uap_started(void);
```

- **参数说明**

     无

- **返回值说明**

*QOSA_TRUE*：AP已启动

*QOSA_FALSE*：AP未启动

#### qosa_wlan_is_sta_connected

- **功能描述**

     查询 STA 是否已关联到 AP。

- **函数原型**

```c
qosa_bool_t qosa_wlan_is_sta_connected(void);
```

- **参数说明**

     无

- **返回值说明**

*QOSA_TRUE*：已连接

*QOSA_FALSE*：未连接

#### qosa_wlan_is_sta_ipv4_connected

- **功能描述**

     查询STA是否已获取IPv4地址。

- **函数原型**

```c
qosa_bool_t qosa_wlan_is_sta_ipv4_connected(void);
```

- **参数说明**

     无

- **返回值说明**

*QOSA_TRUE*：已获取IPv4 地址

*QOSA_FALSE*：未获取地址或查询失败

#### qosa_wlan_is_sta_ipv6_connected

- **功能描述**

     查询 STA 是否已获取 IPv6 地址。

- **函数原型**

```c
qosa_bool_t qosa_wlan_is_sta_ipv6_connected(void);
```

- **参数说明**

     无

- **返回值说明**

*QOSA_TRUE*：已获取 IPv6 地址

*QOSA_FALSE*：未获取地址或查询失败

> [!TIP]
> FCM665D平台不支持

### 结构体定义

#### qosa_wlan_mfp_cfg_t

管理帧保护（802.11w）配置结构体定义如下：

```c
typedef struct
{
    qosa_bool_t mfpr;
    qosa_bool_t mfpc;
} qosa_wlan_mfp_cfg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| mfpr | qosa_bool_t | 管理帧保护要求（802.11w MFPR） |
| mfpc | qosa_bool_t | 管理帧保护能力（802.11w MFPC） |

#### qosa_wlan_eap_cert_cfg_t

EAP证书配置结构体定义如下：

```c
typedef struct
{
    char *cert;
} qosa_wlan_eap_cert_cfg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| cert | char * | 证书内容指针 |

#### qosa_wlan_eap_cfg_t

EAP认证配置结构体定义如下：

```c
typedef struct
{
    char eap_ver;
    qosa_wlan_eap_type_e eap_type;
    qosa_wlan_peap_type_e peap_type;
    qosa_wlan_eap_cert_cfg_t cert;
    char identity[QOSA_WLAN_IDENTITY_MAX_LEN];
    char password[QOSA_WLAN_WPA2_PASSWORD_MAX_LEN];
} qosa_wlan_eap_cfg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| eap_ver | char | EAP版本 |
| eap_type | qosa_wlan_eap_type_e | EAP类型；详见[qosa_wlan_eap_type_e](#qosa_wlan_eap_type_e) |
| peap_type | qosa_wlan_peap_type_e | PEAP子类型；详见[qosa_wlan_peap_type_e](#qosa_wlan_peap_type_e) |
| cert | qosa_wlan_eap_cert_cfg_t | EAP证书配置；详见[qosa_wlan_eap_cert_cfg_t](#qosa_wlan_eap_cert_cfg_t) |
| identity | char | 认证账号 |
| password | char | 认证密码 |

#### qosa_wlan_country_t

国家码/信道配置信息结构体定义如下：

```c
typedef struct
{
    char cc[3];
    qosa_uint8_t schan;
    qosa_uint8_t nchan;
    qosa_int8_t max_tx_power;
    qosa_wlan_country_policy_e policy;
} qosa_wlan_country_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| cc | char[3] | 国家码 |
| schan | qosa_uint8_t | 起始信道号 |
| nchan | qosa_uint8_t | 可用信道数量 |
| max_tx_power | qosa_int8_t | 最大发射功率 |
| policy | qosa_wlan_country_policy_e | 国家码策略；详见[qosa_wlan_country_policy_e](#qosa_wlan_country_policy_e) |

#### qosa_wlan_ipv4_config_t

IPv4 配置结构体定义如下：

```c
typedef struct
{
    qosa_wlan_address_type_e addr_type;
    char address[QOSA_WLAN_IPV4_ADDR_LEN];
    char gateway[QOSA_WLAN_IPV4_ADDR_LEN];
    char netmask[QOSA_WLAN_IPV4_ADDR_LEN];
    char dns1[QOSA_WLAN_IPV4_ADDR_LEN];
    char dns2[QOSA_WLAN_IPV4_ADDR_LEN];
} qosa_wlan_ipv4_config_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| addr_type | qosa_wlan_address_type_e | 地址获取方式 |
| address | char[16] | 本机 IP，点分十进制字符串 |
| gateway | char[16] | 网关 |
| netmask | char[16] | 子网掩码 |
| dns1 | char[16] | 主DNS |
| dns2 | char[16] | 备用DNS |

#### qosa_wlan_dns_server_t

DNS服务器条目结构体定义如下：

```c
typedef struct
{
    char address[QOSA_WLAN_DNS_ADDR_LEN];
} qosa_wlan_dns_server_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| address | char[46] | DNS服务器条目 |

#### qosa_wlan_event_msg_t

事件消息结构体定义如下：

```c
typedef struct
{
    qosa_wlan_evt_e event;
    void *data;
} qosa_wlan_event_msg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| event | qosa_wlan_evt_e | 事件类型；详见[qosa_wlan_evt_e](#qosa_wlan_evt_e) |
| data | void * | 事件附加数据 |

#### qosa_wlan_ipv6_config_t

IPv6 地址配置结构体定义如下：

```c
typedef struct
{
    qosa_uint32_t address[4];
    qosa_uint8_t addr_type;
    qosa_uint8_t addr_state;
} qosa_wlan_ipv6_config_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| address | qosa_uint32_t[4] | 128 位地址 |
| addr_type | qosa_uint8_t | 地址类型 |
| addr_state | qosa_uint8_t | 地址状态 |

#### qosa_wlan_ip_config_t

IP 配置结构体定义如下：

```c
typedef struct
{
    qosa_wlan_ipv6_config_t ipv6[QOSA_WLAN_MAX_IPV6_ADDRESSES];
    qosa_size_t ipv6_count;
    qosa_wlan_ipv4_config_t ipv4;
} qosa_wlan_ip_config_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| ipv6 | qosa_wlan_ipv6_config_t | IPv6地址列表；详见[qosa_wlan_ipv6_config_t](#qosa_wlan_ipv6_config_t) |
| ipv6_count | qosa_size_t | IPv6地址数量 |
| ipv4 | qosa_wlan_ipv4_config_t | IPv4配置；详见[qosa_wlan_ipv4_config_t](#qosa_wlan_ipv4_config_t) |

#### qosa_wlan_sta_config_t

STA 配置结构体定义如下：

```c
typedef struct
{
    qosa_bool_t dhcp_enabled;
    char ssid[QOSA_WLAN_SSID_MAX_LEN + 1];
    char pwd[QOSA_WLAN_PWD_MAX_LEN + 1];
    char bssid[QOSA_WLAN_BSSID_SIZE + 1];
    qosa_wlan_mfp_cfg_t mfp_cfg;
    qosa_wlan_ip_config_t ip;
} qosa_wlan_sta_config_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| dhcp_enabled | qosa_bool_t | 是否使用DHCP |
| ssid | char[34] | 目标AP SSID |
| pwd | char[65] | 目标AP密码（空字符串表示开放网络） |
| bssid | char[7] | 目标AP的MAC地址 |
| mfp_cfg | qosa_wlan_mfp_cfg_t | 管理帧保护配置；详见[qosa_wlan_mfp_cfg_t](#qosa_wlan_mfp_cfg_t) |
| ip | qosa_wlan_ip_config_t | IP配置；详见[qosa_wlan_ip_config_t](#qosa_wlan_ip_config_t) |

#### qosa_wlan_uap_config_t

AP配置结构体定义如下：

```c
typedef struct
{
    char ssid[QOSA_WLAN_SSID_MAX_LEN];
    char pwd[QOSA_WLAN_PWD_MAX_LEN];
    qosa_uint16_t security;
    qosa_uint16_t channel;
    qosa_uint16_t acs_band;
    qosa_wlan_mfp_cfg_t mfp_cfg;
    qosa_wlan_ip_config_t ip;
} qosa_wlan_uap_config_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| ssid | char[33] | 热点名称，最长 32 字符 |
| pwd | char[64] | 热点密码，最长 63 字符 |
| security | qosa_uint16_t | 安全类型；详见 [qosa_wlan_security_type_e](#qosa_wlan_security_type_e) |
| channel | qosa_uint16_t | 信道号，0 表示自动选择信道 |
| acs_band | qosa_uint16_t | 自动选信道频段 |
| mfp_cfg | qosa_wlan_mfp_cfg_t | 管理帧保护配置；详见[qosa_wlan_mfp_cfg_t](#qosa_wlan_mfp_cfg_t) |
| ip | qosa_wlan_ip_config_t | IP配置；详见[qosa_wlan_ip_config_t](#qosa_wlan_ip_config_t) |

#### qosa_wlan_network_t

网络启动配置结构体定义如下：

```c
typedef struct
{
    qosa_wlan_mode_e mode;
    qosa_wlan_sta_config_t *sta_cfg;
    qosa_wlan_uap_config_t *uap_cfg;
} qosa_wlan_network_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| mode | qosa_wlan_mode_e | WLAN工作模式；详见[qosa_wlan_mode_e](#qosa_wlan_mode_e) |
| sta_cfg | qosa_wlan_sta_config_t * | STA配置；详见[qosa_wlan_sta_config_t](#qosa_wlan_sta_config_t) |
| uap_cfg | qosa_wlan_uap_config_t * | AP配置；详见[qosa_wlan_uap_config_t](#qosa_wlan_uap_config_t) |

#### qosa_wlan_link_status_t

链路状态。

```c
typedef struct
{
    char ssid[QOSA_WLAN_SSID_MAX_LEN];
    char bssid[QOSA_WLAN_BSSID_SIZE];
    qosa_int16_t rssi;
    qosa_uint16_t channel;
    qosa_uint16_t security;
} qosa_wlan_link_status_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| ssid | char[33] | 当前连接的AP的SSID |
| bssid | char[6] | 当前连接的AP的MAC地址 |
| rssi | qosa_int16_t | 信号强度；单位：dBm |
| channel | qosa_uint16_t | 当前信道 |
| security | qosa_uint16_t | 安全类型；详见 [qosa_wlan_security_type_e](#qosa_wlan_security_type_e) |

#### qosa_wlan_ip_status_t

IP 状态结构体定义如下：

```c
typedef struct
{
    qosa_uint8_t dhcp;
    char ip[QOSA_WLAN_IPV4_ADDR_LEN];
    char gw[QOSA_WLAN_IPV4_ADDR_LEN];
    char netmask[QOSA_WLAN_IPV4_ADDR_LEN];
    char dns1[QOSA_WLAN_IPV4_ADDR_LEN];
    char dns2[QOSA_WLAN_IPV4_ADDR_LEN];
    char mac[QOSA_WLAN_MAC_STR_MAX_LEN];
    char broadcastip[QOSA_WLAN_IPV4_ADDR_LEN];
    qosa_wlan_ipv6_config_t ipv6[QOSA_WLAN_MAX_IPV6_ADDRESSES];
    qosa_size_t ipv6_count;
} qosa_wlan_ip_status_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| dhcp | qosa_uint8_t | 占位字段，STA 恒为 DHCP 值、AP 恒为 STATIC 值 |
| ip | char[16] | 本机 IP |
| gw | char[16] | 网关 |
| netmask | char[16] | 子网掩码 |
| dns1 | char[16] | 主DNS |
| dns2 | char[16] | 备用DNS |
| mac | char[16] | MAC地址 |
| broadcastip | char[16] | 广播地址 |
| ipv6 | qosa_wlan_ipv6_config_t[3] | IPv6地址；详见[qosa_wlan_ipv6_config_t](#qosa_wlan_ipv6_config_t) |
| ipv6_count | qosa_size_t | IPv6地址数量 |

### 枚举定义

#### qosa_wlan_errcode_e

函数执行结果码枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_SUCCESS = 0,
    QOSA_WLAN_EXECUTE_ERR = 1 | QOSA_WLAN_ERRCODE_BASE,
    QOSA_WLAN_INVALID_PARAM_ERR,
    QOSA_WLAN_NOT_SUPPORTED_ERR,
} qosa_wlan_errcode_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_SUCCESS | 函数执行成功 |
| QOSA_WLAN_EXECUTE_ERR | 函数执行失败 |
| QOSA_WLAN_INVALID_PARAM_ERR | 参数非法 |
| QOSA_WLAN_NOT_SUPPORTED_ERR | 不支持该配置或功能 |

#### qosa_wlan_mode_e

WLAN工作模式枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_MODE_STA = 0,
    QOSA_WLAN_MODE_AP = 1,
    QOSA_WLAN_MODE_APSTA = 2,
    QOSA_WLAN_MODE_MAX = 3,
} qosa_wlan_mode_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_MODE_STA | STA模式 |
| QOSA_WLAN_MODE_AP | AP模式 |
| QOSA_WLAN_MODE_APSTA | STA和AP模式 |
| QOSA_WLAN_MODE_MAX | 枚举边界值，无实际意义 |

#### qosa_wlan_security_type_e

安全类型枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_SECURITY_NONE = 0,
    QOSA_WLAN_SECURITY_WEP = 1,
    QOSA_WLAN_SECURITY_WPA = 2,
    QOSA_WLAN_SECURITY_WPA2 = 3,
    QOSA_WLAN_SECURITY_WPA_WPA2_MIXED = 4,
    QOSA_WLAN_SECURITY_WPA3_SAE = 5,
    QOSA_WLAN_SECURITY_WPA2_WPA3_SAE_MIXED = 6,
    QOSA_WLAN_SECURITY_OWE = 7,
    QOSA_WLAN_SECURITY_WPA2_ENTERPRISE = 8,
    QOSA_WLAN_SECURITY_WPA3_ENTERPRISE = 9,
    QOSA_WLAN_SECURITY_MAX,
} qosa_wlan_security_type_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_SECURITY_NONE | 开放网络 |
| QOSA_WLAN_SECURITY_WEP | WEP加密 |
| QOSA_WLAN_SECURITY_WPA | WPA加密 |
| QOSA_WLAN_SECURITY_WPA2 | WPA2加密 |
| QOSA_WLAN_SECURITY_WPA_WPA2_MIXED | WPA/WPA2混合加密 |
| QOSA_WLAN_SECURITY_WPA3_SAE | WPA3-SAE加密 |
| QOSA_WLAN_SECURITY_WPA2_WPA3_SAE_MIXED | WPA2/WPA3混合加密 |
| QOSA_WLAN_SECURITY_OWE | OWE加密 |
| QOSA_WLAN_SECURITY_WPA2_ENTERPRISE | WPA2企业网 |
| QOSA_WLAN_SECURITY_WPA3_ENTERPRISE | WPA3企业网 |
| QOSA_WLAN_SECURITY_MAX | 枚举边界值，无实际意义 |

#### qosa_wlan_eap_type_e

EAP类型枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_EAP_TLS = 0,
    QOSA_WLAN_EAP_TTLS_MSCHAPV2 = 1,
    QOSA_WLAN_EAP_MAX = 2,
} qosa_wlan_eap_type_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_EAP_TLS | EAP-TLS |
| QOSA_WLAN_EAP_TTLS_MSCHAPV2 | EAP-TTLS/MSCHAPv2 |
| QOSA_WLAN_EAP_MAX | 枚举边界值，无实际意义 |

#### qosa_wlan_peap_type_e

PEAP子类型枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_PEAP_TLS = 0,
    QOSA_WLAN_PEAP_MSCHAPV2 = 1,
    QOSA_WLAN_PEAP_GTC = 2,
    QOSA_WLAN_PEAP_MAX = 3,
} qosa_wlan_peap_type_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_PEAP_TLS | PEAP-TLS |
| QOSA_WLAN_PEAP_MSCHAPV2 | PEAP-MSCHAPv2 |
| QOSA_WLAN_PEAP_GTC | PEAP-GTC |
| QOSA_WLAN_PEAP_MAX | 枚举边界值，无实际意义 |

#### qosa_wlan_ip_type_e

IP地址族枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_IP_TYPE_INVALID = 0,
    QOSA_WLAN_IP_TYPE_V4 = 0x01,
    QOSA_WLAN_IP_TYPE_V6 = 0x02,
    QOSA_WLAN_IP_TYPE_ANY = 0x03,
} qosa_wlan_ip_type_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_IP_TYPE_INVALID | 非法地址 |
| QOSA_WLAN_IP_TYPE_V4 | IPv4 |
| QOSA_WLAN_IP_TYPE_V6 | IPv6 |
| QOSA_WLAN_IP_TYPE_ANY | IPv4 或 IPv6 |

#### qosa_wlan_address_type_e

地址获取方式枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_ADDR_TYPE_STATIC = 0,
    QOSA_WLAN_ADDR_TYPE_DHCP = 1,
    QOSA_WLAN_ADDR_TYPE_LLA = 2,
} qosa_wlan_address_type_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_ADDR_TYPE_STATIC | 静态地址 |
| QOSA_WLAN_ADDR_TYPE_DHCP | 动态获取 |
| QOSA_WLAN_ADDR_TYPE_LLA | 链路本地地址 |

#### qosa_wlan_evt_e

状态事件枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_EVT_STA_IDLE = 0,
    QOSA_WLAN_EVT_STA_CONNECTING,
    QOSA_WLAN_EVT_STA_BEACON_LOSE,
    QOSA_WLAN_EVT_STA_PASSWORD_WRONG,
    QOSA_WLAN_EVT_STA_NO_AP_FOUND,
    QOSA_WLAN_EVT_STA_DISCONNECTED,
    QOSA_WLAN_EVT_STA_CONNECT_FAILED,
    QOSA_WLAN_EVT_STA_CONNECTED,
    QOSA_WLAN_EVT_STA_GOT_IP,
    QOSA_WLAN_EVT_AP_STARTED,
    QOSA_WLAN_EVT_AP_ASSOCIATED,
    QOSA_WLAN_EVT_AP_CONNECTED,
    QOSA_WLAN_EVT_AP_DISCONNECTED,
    QOSA_WLAN_EVT_AP_CONNECT_FAILED,
    QOSA_WLAN_EVT_AP_STOPPED,
    QOSA_WLAN_EVT_MAX,
} qosa_wlan_evt_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_EVT_STA_IDLE | STA空闲 |
| QOSA_WLAN_EVT_STA_CONNECTING | STA连接中 |
| QOSA_WLAN_EVT_STA_BEACON_LOSE | Beacon帧丢失 |
| QOSA_WLAN_EVT_STA_PASSWORD_WRONG | 密码错误 |
| QOSA_WLAN_EVT_STA_NO_AP_FOUND | 未发现AP |
| QOSA_WLAN_EVT_STA_DISCONNECTED | STA和AP断连 |
| QOSA_WLAN_EVT_STA_CONNECT_FAILED | STA连接失败 |
| QOSA_WLAN_EVT_STA_CONNECTED | STA和AP关联成功 |
| QOSA_WLAN_EVT_STA_GOT_IP | STA获取IP成功 |
| QOSA_WLAN_EVT_AP_STARTED | AP启动成功 |
| QOSA_WLAN_EVT_AP_ASSOCIATED | 终端关联成功 |
| QOSA_WLAN_EVT_AP_CONNECTED | 终端接入成功 |
| QOSA_WLAN_EVT_AP_DISCONNECTED | 终端断连 |
| QOSA_WLAN_EVT_AP_CONNECT_FAILED | 终端接入失败 |
| QOSA_WLAN_EVT_AP_STOPPED | AP已停止 |
| QOSA_WLAN_EVT_MAX | 枚举边界值，无实际意义 |

各事件的实际上报情况见 [qosa_wlan_register_status_cb](#qosa_wlan_register_status_cb)。

#### qosa_wlan_country_policy_e

国家码策略枚举定义如下：

```c
typedef enum
{
    QOSA_WLAN_COUNTRY_POLICY_AUTO = 0,
    QOSA_WLAN_COUNTRY_POLICY_MANUAL,
} qosa_wlan_country_policy_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_WLAN_COUNTRY_POLICY_AUTO | 自动选择 |
| QOSA_WLAN_COUNTRY_POLICY_MANUAL | 手动指定 |

