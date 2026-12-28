<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# Socket

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-12-22 | Brice Ning | 文档创建 |
| 0.0.1 | 2026-12-22 | Brice Ning | 临时版本 |

## 概述

### IP地址与域名

IP地址是网络中的主机地址，用于两台网络主机能够互相找到彼此，这也是网络通信能够成功进行的基础。IP地址通常采用点分十进制的字符串表示，如192.168.1.1。

![图 1](../../images/d023-01.png)

日常访问的网站所在的服务器主机通常具有唯一的IP地址。网络中的主机数量庞大，通过记忆IP地址的方式来区分不同的主机显然比较困难；此外，同一个网站可能有多个不同的IP地址，或者IP地址会因为某种原因而更换。

因此，使用域名表示网站地址的方式应运而生，例如，常见的www.baidu.com比IP地址更容易记忆。由于实际网络通信报文中使用的仍然是IP地址，因此需要通过域名解析协议获取域名所对应的IP地址。

下文的讲解均以IPv4协议为基础。

### OSI七层模型

OSI（Open System Interconnection，开放系统互连）七层模型是国际标准化组织（ISO）制定的用于计算机或通信系统的标准体系，通常称为OSI七层模型。它为网络通信协议的实现提供了标准：通信双方在同一层使用相同协议即可进行通信；就同一台设备而言，下层协议为上层协议提供调用接口，并将上层协议打包为底层协议，最终发送到网络上进行传输。

这七层分别为：应用层、表示层、会话层、传输层、网络层、数据链路层、物理层。

![图 1](../../images/d023-02.png)

为简化协议实现并便于理解，五层模型和四层模型的概念也应运而生。其中四层模型提及较多，包括应用层、传输层、网络层和网络接口层。

![图 1](../../images/d023-03.png)

IP地址属于网络层，网络层负责将主机所有的网络数据转发到网卡，再由物理层电路传输到网络中。为便于阐述，下文将按照四层模型进行讲解。

### 传输层协议

IP地址解决了网络中两台主机如何相互寻址并进行报文收发的问题。然而，一台主机上可能运行多个应用程序，承担不同的网络任务。当该主机收到另一台主机发来的报文时，需要明确该报文应该递交给哪个应用程序。

为此，在网络层协议基础上引入了传输层协议。传输层协议通过端口号区分本地的不同网络应用：收到网络层报文后，根据端口号将数据递交给对应的应用。

为适应不同应用场景，传输层协议主要包括TCP和UDP两种。

TCP协议具有以下特点：

- 面向连接
- 每条连接只能有两个端点，即点对点
- 提供可靠的数据交付
- 全双工通信
- 面向字节流

根据不同的需求，基于TCP衍生出了一些应用层协议。不同的应用会默认指定一个端口号，端口号亦可根据实际情况更换。

常见的基于TCP的应用协议及端口如下：

![图 4](../../images/d023-04.png)

序列号：建立连接时生成的随机数，通过SYN包发送给主机，用来解决网络传输乱序的问题。

应答号：表示下一次期望收到的数据序列号，配合上面的序列号一同解决丢包和乱序的问题。

控制位：下面控制位的取值只能为0或1。

- ACK：表示此条消息为应答消息，除了最初建立连接的SYN包之外，该控制位均为1。
- RST：表示TCP连接出现异常，需要强制断开连接。
- SYN：表示希望建立连接，并在序列号字段中设置初始序列号。
- FIN：表示发送方不再发送数据，希望断开连接。

| 常见端口号 | 协议 | 说明 |
| --- | --- | --- |
| 0 | -- | 保留 |
| 7 | echo | 报文回送服务器 |
| 20 | FTP-DATA | 文件传输协议（数据） |
| 21 | FTP | 文件传输协议 |
| 23 | Telnet | 终端连接 |
| 25 | SMTP | 简单邮件传输协议 |
| 53 | DNS | 域名服务器 |
| 80 | HTTP | HTTP服务器 |
| 110 | POP3 | 邮局协议版本3 |
| 1080 | SOCKS | 代理服务器协议 |

TCP连接由五元组确定：协议类型（TCP）、本地IP、本地端口、远端IP、远端端口。

UDP协议具有以下特点：

- 无连接
- 支持一对一、一对多和多对多通信
- 不保证可靠交付
- 全双工通信
- 面向报文

根据不同的需求，基于UDP衍生出了一些应用层协议。不同的应用会默认指定一个端口号。端口号亦可根据实际情况更换。

常见的基于UDP的应用协议及端口如下：

![图 5](../../images/d023-05.png)

UDP采用无连接方式，且不提供复杂的控制机制，因此协议十分简短，头部仅8个字节（64位），包括源端口号、目的端口号、长度和校验和四个字段。其中，长度字段表示UDP首部和数据的总长度，校验和用于判断UDP首部和数据是否完整。

| 常见端口号 | 协议 | 说明 |
| --- | --- | --- |
| 0 | -- | 保留 |
| 7 | echo | 报文回送服务器 |
| 53 | nameserver | 域名服务器 |
| 67 | bootps | BOOT或DHCP服务器 |
| 68 | bootpc | BOOT或DHCP客户端 |
| 69 | TFTP | 简单文件传输协议 |
| 123 | NTP | 网络时间协议 |
| 161 | SNMP | 简单网络管理协议 |

## API说明

### 头文件

*qcm_socket_adp.h*

### 函数概览

| 函数 | 说明 |
| --- | --- |
| qcm_socket_create() | 创建Socket套接字，支持TCP和UDP协议 |
| qcm_socket_connect() | TCP客户端连接远程服务器 |
| qcm_socket_register_event() | 注册Socket事件 |
| qcm_socket_read() | 从已连接的Socket中接收TCP数据 |
| qcm_socket_send() | 发送TCP数据到已连接的服务器 |
| qcm_socket_listen() | 将Socket设置为监听模式（TCP服务器端） |
| qcm_socket_accept() | 接受Socket连接请求（TCP服务器端） |
| qcm_socket_close() | 关闭连接并释放Socket资源 |
| qcm_socket_sendto() | 发送UDP数据到指定目的地址和端口 |
| qcm_socket_recvfrom() | 接收UDP数据并获取发送方地址信息 |
| qcm_socket_set_opt() | 设置Socket选项 |
| qcm_socket_get_opt() | 获取Socket选项 |
| qcm_socket_ssl_config() | 配置要使用的SSL参数（仅TCP） |
| qcm_socket_ssl_connect() | SSL连接认证（仅TCP） |
| qcm_socket_ssl_is_init_already() | 检查SSL配置是否已初始化（仅TCP） |
| qcm_socket_ssl_clean() | 仅释放SSL资源而不关闭Socket句柄（仅TCP） |
| qcm_socket_shutdown() | 关闭Socket的读写通道 |
| qcm_socket_set_system_opt() | 设置系统选项 |
| qcm_socket_get_system_opt() | 获取系统选项 |
| qcm_socket_checkip_is_ip46() | 判断IP字符串类型（IPv4/IPv6/DNS） |
| qcm_inet_ntop() | 将网络IP地址转换为点分十进制的字符串 |
| qcm_socket_get_last_close_event() | 获取TCP最后关闭的原因 |

### 函数详解

#### qcm_socket_create

- **功能描述**：创建Socket，绑定本地IP地址和本地端口号并返回用户句柄。
- **函数原型**

```c
int qcm_socket_create(int family, int type, int protocol, int local_port, qosa_bool_t block);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| family | 输入 | int | 地址族。 QCM_AF_INET：IPv4地址族 QCM_AF_INET6：IPv6地址族 |
| type | 输入 | int | Socket类型。 QCM_SOCK_STREAM：TCP流式Socket QCM_SOCK_DGRAM：UDP数据报Socket |
| protocol | 输入 | int | 协议类型。 QCM_TCP_PROTOCOL：TCP协议 QCM_UDP_PROTOCOL：UDP协议 |
| local_port | 输入 | int | 本地端口号。设置为0时表示由系统自动分配。 |
| block | 输入 | qosa_bool_t | 阻塞模式标识。 QOSA_TRUE：阻塞模式 QOSA_FALSE：非阻塞模式 |

- **返回值说明**：Socket句柄：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_connect

- **功能描述**：TCP客户端连接远程服务器，需在DNS解析成功后执行。
- **函数原型**

```c
int qcm_socket_connect(int s, qosa_ip_addr_t *remote_ip, int remote_port);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待操作的Socket句柄，由[qcm_socket_create()](./001-Socket.md)创建。 |
| remote_ip | 输入 | qosa_ip_addr_t * | 远程服务器IP地址；详见[qosa_ip_addr_t](./001-Socket.md) |
| remote_port | 输入 | int | 要连接的远程端口号。 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_register_event

- **功能描述**：在非阻塞模式下监听对应的事件并设置回调函数。若产生了监听事件，则执行回调函数，用户参数会传入回调函数中。
- **函数原型**

```c
int qcm_socket_register_event(int s, int event_mask, qcm_socket_event_cb func, void *argv);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待操作的Socket句柄，由[qcm_socket_create()](./001-Socket.md)创建。 |
| event_mask | 输入 | int | 监听的事件，详见[qcm_sock_event_mask_opt_e](./001-Socket.md) |
| func | 输入 | qcm_socket_event_cb | 监听事件产生时执行的回调函数；详见[qcm_socket_event_cb](./001-Socket.md) |
| argv | 输入 | void * | 用户参数，传入事件回调函数中。 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

##### qcm_socket_event_cb

- **函数原型**

```c
typedef void (*qcm_socket_event_cb)(
    int sock_hndl,
    int event,
    int code,
    void *user_argv
);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| sock_hndl | 输入 | int | 产生事件的Socket句柄。 |
| event | 输入 | int | 发生的事件类型，详见[qcm_sock_event_mask_opt_e](./001-Socket.md)。 |
| code | 输入 | int | 事件结果或附加信息，含义取决于event。一般事件中，QCM_SOCK_SUCCESS表示成功，错误码表示异常；QCM_SOCK_SENDENDACK_EVENT表示本次收到TCP ACK确认的数据长度，单位为字节。 |
| user_argv | 输入 | void * | 用户自定义参数，与调用[qcm_socket_register_event()](./001-Socket.md)时传入的argv一致。 |

#### qcm_socket_read

- **功能描述**：从已连接的Socket中接收TCP数据。
- **函数原型**

```c
int qcm_socket_read(int s, char *data, int sz);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已连接的Socket文件描述符 |
| data | 输出 | char * | 接收数据缓冲区指针 |
| sz | 输入 | int | 接收缓冲区大小。单位：字节。 |

- **返回值说明**：实际接收的字节数：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

> [!TIP]
> 如果实际返回的字节数小于接收缓冲区的大小，则应再次调用qcm_socket_send()发送TCP数据，以触发底层的“会阻塞”状态报告。

#### qcm_socket_send

- **功能描述**：发送TCP数据至已连接的服务器。
- **函数原型**

```c
int qcm_socket_send(int s, char *data, int sz);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已连接的Socket文件描述符 |
| data | 输入 | char * | 待发送数据缓冲区指针 |
| sz | 输入 | int | 待发送数据长度。单位：字节。 |

- **返回值说明**：实际发送的字节数：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_listen

- **功能描述**：将Socket设置为监听模式，用于TCP服务器端等待客户端的连接请求。
- **函数原型**

```c
int qcm_socket_listen(int s, int backlog);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待操作的Socket句柄，由[qcm_socket_create()](./001-Socket.md)创建。 |
| backlog | 输入 | int | 等待连接队列的最大容量，用于处理同时到达的多个连接请求。 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_accept

- **功能描述**：接受Socket连接请求。新创建的Socket连接是否阻塞取决于监听Socket的阻塞参数配置。该函数需要在调用*qcm_socket_listen()*后执行。
- **函数原型**

```c
int qcm_socket_accept(int s, qosa_ip_addr_t *remote_addr, int *remote_port, qosa_ip_addr_t *local_addr, int *local_port);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待操作的Socket句柄（监听Socket） |
| remote_addr | 输入 | qosa_ip_addr_t * | 新连接的对端IP地址；详见[qosa_ip_addr_t](./001-Socket.md) |
| remote_port | 输入 | int * | 新连接的对端端口号 |
| local_addr | 输入 | qosa_ip_addr_t * | 本地IP地址；详见[qosa_ip_addr_t](./001-Socket.md) |
| local_port | 输入 | int * | 本地端口号 |

- **返回值说明**：新连接的Socket句柄：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_close

- **功能描述**：关闭TCP连接并释放Socket资源。
- **函数原型**

```c
int qcm_socket_close(int s);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待关闭的Socket文件描述符 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_sendto

- **功能描述**：发送UDP数据到指定目的地址和端口，主要用于UDP Socket的数据发送。
- **函数原型**

```c
int qcm_socket_sendto(int s, qosa_ip_addr_t *remote_addr, qosa_uint16_t remote_port, char *data, int sz);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（UDP类型） |
| remote_addr | 输入 | qosa_ip_addr_t * | 目的IP地址；详见[qosa_ip_addr_t](./001-Socket.md) |
| remote_port | 输入 | qosa_uint16_t | 目的端口号 |
| data | 输入 | char * | 待发送数据缓冲区指针 |
| sz | 输入 | int | 待发送数据长度。单位：字节。 |

- **返回值说明**：实际发送的字节数：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_recvfrom

- **功能描述**：从Socket接收数据，并将发送方的地址信息保存到指定位置，主要用于UDP Socket的数据接收。
- **函数原型**

```c
int qcm_socket_recvfrom(int s, qosa_ip_addr_t *remote_addr, qosa_uint16_t *remote_port, char *data, int sz);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |
| remote_addr | 输入 | qosa_ip_addr_t * | 接收到的数据的对端IP地址；详见[qosa_ip_addr_t](./001-Socket.md) |
| remote_port | 输入 | qosa_uint16_t * | 接收到的数据的远程端口号 |
| data | 输出 | char * | 接收数据的缓冲区指针 |
| sz | 输入 | int | 缓冲区大小。单位：字节。 |

- **返回值说明**：实际接收的字节数：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_set_opt

- **功能描述**：设置Socket选项。
- **函数原型**

```c
int qcm_socket_set_opt(int s, qcm_socke_option_e opt, void *value);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |
| opt | 输入 | qcm_socke_option_e | 选项名称，用于指定要设置的Socket选项。详见[qcm_socke_option_e](./001-Socket.md) |
| value | 输入 | void * | 存储选项值的缓冲区指针 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_get_opt

- **功能描述**：获取Socket选项。
- **函数原型**

```c
int qcm_socket_get_opt(int s, qcm_socke_option_e opt, void *value);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |
| opt | 输入 | qcm_socke_option_e | 选项名称，用于指定要获取的Socket选项。详见[qcm_socke_option_e](./001-Socket.md) |
| value | 输出 | void * | 存储选项值的缓冲区指针 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_ssl_config

- **功能描述**：配置要使用的SSL配置信息。此函数仅在CONFIG_QCM_VTLS_FUNC被定义了之后才可用。
- **函数原型**

```c
qcm_sock_err_code qcm_socket_ssl_config(int s, qcm_ssl_config_t *ssl_ptr, const char *hostname, qosa_bool_t block);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |
| ssl_ptr | 输入 | qcm_ssl_config_t * | SSL配置信息；详见**qcm_ssl_config_t** |
| hostname | 输入 | const char * | 主机名 |
| block | 输入 | qosa_bool_t | 配置SSL握手会话是阻塞模式还是非阻塞模式。 QOSA_TRUE：阻塞模式，等待握手成功或失败后返回。 QOSA_FALSE：非阻塞模式，握手未完成时返回QCM_SOCK_WODBLOCK，需后续再次调用本函数继续握手，直至成功或失败。 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_ssl_connect

- **功能描述**：连接SSL服务器。函数的阻塞模式和非阻塞模式由[qcm_socket_ssl_config()](./001-Socket.md)中配置的*block*参数控制。此函数仅在CONFIG_QCM_VTLS_FUNC被定义了之后才可用。
- **函数原型**

```c
qcm_sock_err_code qcm_socket_ssl_connect(int s);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

> [!TIP]
> 此函数执行时会使用此前调用qcm_socket_ssl_config()时保存的配置。在已建立的TCP连接上执行SSL握手。握手模式由qcm_socket_ssl_config()的block参数控制。

#### qcm_socket_ssl_is_init_already

- **功能描述**：查询SSL配置是否已经初始化。此函数仅在*CONFIG_QCM_VTLS_FUNC*被定义了之后才可用。
- **函数原型**

```c
qosa_bool_t qcm_socket_ssl_is_init_already(int s);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |

- **返回值说明**：*QOSA_TRUE*：SSL配置已初始化*QOSA_FALSE*：SSL配置未初始化

#### qcm_socket_ssl_clean

- **功能描述**：仅释放SSL资源而不关闭Socket句柄。此函数仅在*CONFIG_QCM_VTLS_FUNC*被定义了之后才可用。
- **函数原型**

```c
qcm_sock_err_code qcm_socket_ssl_clean(int s);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 已建立的Socket文件描述符（用于通信） |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_shutdown

- **功能描述**

关闭Socket的读写通道。

- 原始`socket shutdown`函数执行成功返回0，失败返回-1并设置全局`errno`值
- 错误码说明：`EBADF`：socket不是有效的socket描述符，通常发生在socket未打开或已关闭时
- `EINVAL`：how参数未设置为有效值
- `ENOBUFS`：没有足够的系统资源来完成此调用，通常发生在系统资源紧张时
- `ENOTCONN`：socket未连接，如果尝试关闭未连接的socket，将返回此错误
- `ENOTSOCK`：描述符指向文件而不是socket

**函数原型**

```c
int qcm_socket_shutdown(int s, int how);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 要操作的Socket句柄 |
| how | 输入 | int | 对应的操作。 QCM_SHUT_RD：关闭读取通道 QCM_SHUT_WR：关闭写入通道 QCM_SHUT_RDWR：同时关闭读取和写入通道 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_set_system_opt

- **功能描述**：设置系统选项。
- **函数原型**

```c
int qcm_socket_set_system_opt(qcm_socket_system_option_e opt, void *value);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| opt | 输入 | qcm_socket_system_option_e | 系统选项；详见[qcm_socket_system_option_e](./001-Socket.md) |
| value | 输入 | void * | 选项值指针 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_get_system_opt

- **功能描述**：获取系统选项。
- **函数原型**

```c
int qcm_socket_get_system_opt(qcm_socket_system_option_e opt, void *value);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| opt | 输入 | qcm_socket_system_option_e | 系统选项；详见[qcm_socket_system_option_e](./001-Socket.md) |
| value | 输出 | void * | 用于接收系统选项值的变量指针。所指向变量的类型由opt决定，调用者需提供类型匹配的有效存储空间。 |

- **返回值说明**：*0*：函数执行成功负值：函数执行失败；详见[qcm_sock_err_code](./001-Socket.md)

#### qcm_socket_checkip_is_ip46

- **功能描述**：查询输入的字符串（IPv4/IPv6/DNS）。
- **函数原型**

```c
int qcm_socket_checkip_is_ip46(char *ip_string);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ip_string | 输入 | char * | 要查询的字符串 |

- **返回值说明**：*QCM_AF_INE*：IPv4地址*QCM_AF_INET6*：表示IPv6地址*0*：未知类型*-1*：函数执行失败

#### qcm_inet_ntop

- **功能描述**：将网络IP地址转换为点分十进制的字符串。
- **函数原型**

```c
const char *qcm_inet_ntop(int af, const void *src, char *dst, int size);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| af | 输入 | int | 地址族。 AF_INET：IPv4地址族 AF_INET6：IPv6地址族 |
| src | 输入 | void * | 网络字节序的IP地址 |
| dst | 输出 | char * | 点分十进制字符串IP地址的缓冲区 |
| size | 输入 | int | 点分十进制字符串IP地址的缓冲区大小 |

- **返回值说明**：指向*dst*的指针：函数执行成功*NULL*：函数执行失败

> [!TIP]
> 输入参数是网络字节序，输出参数是点分十进制字符串，如"192.168.1.100"。

#### qcm_socket_get_last_close_event

- **功能描述**：获取TCP最后关闭的原因。
- **函数原型**

```c
int qcm_socket_get_last_close_event(int s);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| s | 输入 | int | 待操作的Socket句柄 |

- **返回值说明**

TCP关闭原因代码。

| 返回值 | 原因码 | 说明 |
| --- | --- | --- |
| 0 | CLOSE_EVENT_NORMAL | 普通TCP连接终止事件，未记录其他特定关闭原因。 |
| 1 | CLOSE_EVENT_FIN | 收到对端发送的FIN报文，连接正常关闭。 |
| 2 | CLOSE_EVENT_RST | 收到对端发送的RST报文，连接被复位。 |
| 3 | CLOSE_EVENT_SYN_TIMEOUT | SYN重传超时，连接建立失败。 |
| 4 | CLOSE_EVENT_ACK_TIMEOUT | ACK等待／重传超时，连接断开。 |

### 结构体定义

#### qosa_ip_addr_t

IP地址结构体，用于保存IPv4或IPv6地址。在指定远程服务器地址时，该结构体用于存储服务器的IP地址，不包含端口号。成员*ip_vsn*指定地址类型，联合体*addr*保存对应的二进制IP地址。

远程服务器IP地址结构体定义如下：

```c
struct qosa_ip_addr
{
    qosa_uint8_t ip_vsn;
    union
    {
        struct in_addr  ipv4_addr;
        struct in6_addr ipv6_addr;
    } addr;
};

typedef struct qosa_ip_addr qosa_ip_addr_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| ip_vsn | qosa_uint8_t | IP地址类型。 QOSA_IP_V4：IPv4地址 QOSA_IP_V6：IPv6地址 |
| addr | union | IP地址联合体，根据ip_vsn使用对应成员。 |
| addr.ipv4_addr | struct in_addr | IPv4地址，ip_vsn为QOSA_IP_V4时有效。 |
| addr.ipv4_addr | struct in6_addr | IPv6地址，ip_vsn为QOSA_IP_V6时有效。 |

#### qcm_socket_linger_t

Socket延迟关闭选项配置结构体定义如下：

```c
typedef struct
{
    int on_off;     /*!< option on/off */
    int linger_val; /*!< linger time in seconds */
} qcm_socket_linger_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| on_off | int | 开启/关闭选项 |
| linger_val | int | 延迟关闭时间；单位：秒。 |

### 枚举定义

#### qcm_sock_err_code

Socket错误码枚举定义如下：

```c
typedef enum
{
    QCM_SOCK_SUCCESS = 0,          /*!< Socket operation successful */
    QCM_SOCK_OUT_MEM = -1,         /*!< Memory allocation error */
    QCM_SOCK_WODBLOCK = -2,        /*!< Wouldblock error */
    QCM_SOCK_INVALID_PARAM = -3,   /*!< Invalid parameter */
    QCM_SOCK_DNS_FAIL = -4,        /*!< DNS resolution error */
    QCM_SOCK_NOT_ALLOW = -5,       /*!< Operation not allowed */
    QCM_SOCK_BROKEN = -6,          /*!< */
    QCM_SOCK_INTERNAL_ERROR = -7,  /*!< Internal error */
    QCM_SOCK_TIMEROUT = -8,        /*!< Timeout error */
#ifdef CONFIG_QCM_VTLS_FUNC
    QCM_SOCK_SSL_INIT_ERROR = -9,  /*!< SSL initialization error */
    QCM_SOCK_SSL_CONN_ERROR = -10, /*!< SSL connection error */
#endif
} qcm_sock_err_code;
```

| 成员 | 说明 |
| --- | --- |
| QCM_SOCK_SUCCESS | 对应取值0，表示函数执行成功 |
| QCM_SOCK_OUT_MEM | 对应取值-1，表示内存分配错误 |
| QCM_SOCK_WODBLOCK | 对应取值-2，表示当前操作无法立即完成，会阻塞 |
| QCM_SOCK_INVALID_PARAM | 对应取值-3，表示无效参数 |
| QCM_SOCK_DNS_FAIL | 对应取值-4，表示DNS解析错误 |
| QCM_SOCK_NOT_ALLOW | 对应取值-5，表示操作不允许 |
| QCM_SOCK_BROKEN | 对应取值-6，表示连接中断 |
| QCM_SOCK_INTERNAL_ERROR | 对应取值-7，表示内部错误 |
| QCM_SOCK_TIMEROUT | 对应取值-8，表示超时错误 |
| QCM_SOCK_PDP_NO_ACTIVE | 对应取值-9，表示PDP未激活 |
| QCM_SOCK_SSL_INIT_ERROR | 对应取值-10，表示SSL初始化错误 |
| QCM_SOCK_SSL_CONN_ERROR | 对应取值-11，表示SSL连接错误 |

#### qcm_sock_event_mask_opt_e

监听事件枚举定义如下：

```c
typedef enum
{
    QCM_SOCK_CONNECT_EVENT = 0x01,        /*!< TCP connection event notification */
    QCM_SOCK_READ_EVENT = 0x02,           /*!< Socket read event notification */
    QCM_SOCK_WRITE_EVENT = 0x04,          /*!< Socket write event notification */
    QCM_SOCK_ACCEPT_EVENT = 0x08,         /*!< Socket accept event notification */
    QCM_SOCK_CLOSE_EVENT = 0x10,          /*!< Socket close event notification */
    QCM_SOCK_SSL_HD_TIMEOUT_EVENT = 0x20, /*!< SSL handshake failure */
    QCM_SOCK_SENDENDACK_EVENT = 0x40,     /*!< TCP ACK response event notification */
 #if !(defined(CONFIG_QOSA_BK7238_PLATFORM_FUNC) ||defined(CONFIG_QOSA_BK7258_PLATFORM_FUNC) || defined(CONFIG_QOSA_ECR6600_PLATFORM_FUNC)) 
    QCM_SOCK_NET_DOWN_EVENT = 0x80,       /*!< Network initiated disconnection event notification */
 #endif
    QCM_SOCK_MAX
} qcm_sock_event_mask_opt_e;
```

| 成员 | 说明 |
| --- | --- |
| QCM_SOCK_CONNECT_EVENT | TCP连接事件通知 |
| QCM_SOCK_READ_EVENT | Socket读事件通知 |
| QCM_SOCK_WRITE_EVENT | Socket写事件通知 |
| QCM_SOCK_ACCEPT_EVENT | Socket接受连接事件通知 |
| QCM_SOCK_CLOSE_EVENT | Socket关闭事件通知 |
| QCM_SOCK_SSL_HD_TIMEOUT_EVENT | SSL握手失败 |
| QCM_SOCK_SENDENDACK_EVENT | TCP ACK响应事件通知 |
| QCM_SOCK_NET_DOWN_EVENT | 蜂窝网络主动断开连接事件通知 |

#### qcm_socke_option_e

Socket选项枚举定义如下：

```c
typedef enum
{
    QCM_SOCK_LINGER_OPT = 1,    /*!< Used to set delayed close time */
    QCM_SOCK_UNREAD_OPT = 2,    /*!< Used to get unread status in buffer */
    QCM_TCP_ACK_OPT = 3,        /*!< Used to get the number of ACKs in current socket connection */
    QCM_SOCK_REUSEADDR_OPT = 4, /*!< Used to configure whether to enable port address reuse option */
    QCM_IP_TTL_OPT = 5,         /*!< Used to set TTL field, indicating the maximum number of hops allowed for IP packet forwarding in the network */
#ifdef CONFIG_QOSA_LINUX_PLATFROM_CFG
    QCM_TCP_UNACK_OPT = 6,      /*!< Used to get the number of unacknowledged ACKs in current socket connection */
#endif
} qcm_socke_option_e;
```

| 成员 | 说明 |
| --- | --- |
| QCM_SOCK_LINGER_OPT | 用于配置Socket延迟关闭行为，包括是否启用及等待时间，配置值类型为[qcm_socket_linger_t](./001-Socket.md)。 |
| QCM_SOCK_UNREAD_OPT | 用于获取Socket接收缓冲区中未读取的数据长度，单位为字节。 |
| QCM_TCP_ACK_OPT | 用于获取当前TCP连接中累计已被对端ACK确认的数据长度，单位为字节。 |
| QCM_SOCK_REUSEADDR_OPT | 用于配置是否启用本地地址复用选项（SO_REUSEADDR）。 |
| QCM_IP_TTL_OPT | 用于设置IPv4报文的TTL值，限制报文在网络中转发时可经过的跳数。 |
| QCM_TCP_UNACK_OPT | 用于获取当前TCP连接中已发送但尚未被对端确认的报文段数量，单位为个。仅在定义CONFIG_QOSA_LINUX_PLATFROM_CFG时可用。 |

#### qcm_socket_state

Socket状态枚举定义如下：

```c
typedef enum
{
    QCM_SOC_STATE_NONE = 0,
    QCM_SOC_STATE_CONNECTING,                  /*!< Socket is in connecting state */
    QCM_SOC_STATE_CONNECT,                     /*!< Socket connection successful */
    QCM_SOC_STATE_LISTEN,                      /*!< Socket is in listening state */
    QCM_SOC_STATE_CLOSING,                     /*!< Socket encountered error and is preparing to close */
    QCM_SOC_STATE_CLOSED = QCM_SOC_STATE_NONE, /*!< Socket connection closed */
} qcm_socket_state;
```

| 成员 | 说明 |
| --- | --- |
| QCM_SOC_STATE_NONE | Socket初始状态，尚未建立连接或进入监听状态。 |
| QCM_SOC_STATE_CONNECTING | Socket正在建立连接。 |
| QCM_SOC_STATE_CONNECT | Socket连接已成功建立。 |
| QCM_SOC_STATE_LISTEN | Socket处于监听状态。 |
| QCM_SOC_STATE_CLOSING | Socket正在关闭或因发生错误而准备关闭。 |
| QCM_SOC_STATE_CLOSED | 表示Socket连接已关闭，与QCM_SOC_STATE_NONE的取值相同。 |

#### qcm_socket_system_option_e

系统选项枚举定义如下：

```c
typedef enum
{
    QCM_TCP_KEEPALIVE_OPT = 1,       /*!< Used to configure whether to enable TCP keepalive option function */
    QCM_TCP_KEEPIDLE_OPT = 2,        /*!< Used to configure keepalive IDLE idle time */
    QCM_TCP_KEEPINTVL_OPT = 3,       /*!< Used to configure keepalive probe packet interval time */
    QCM_TCP_KEEPCNT_OPT = 4,         /*!< Used to configure the number of keepalive probe packets sent */
    QCM_TCP_WINDOWS_SCALING_OPT = 5, /*!< Used to modify TCP Windows scale factor of system protocol stack */
    QCM_TCP_RETRY_TIME_OPT = 6,      /*!< Configure TCP retransmission interval time, must be configured together with QCM_TCP_MAX_BACKOFFS */
    QCM_TCP_RETRY_COUNT_OPT = 7,     /*!< Configure TCP retransmission count, must be configured together with QCM_TCP_RETRY_TIME_OPT */
    QCM_TCP_DELAY_ACK_OPT
            = 8, /*!< TCP protocol layer delayed sending, preventing TCP internal delay waiting for data packet sending, but still cannot completely avoid */
    QCM_TCP_TIMEWAIT_FAST_RELEASE_OPT = 9, /*!< Control underlying TCP close time wait state fast release action */
    QCM_TCP_RECV_WINDOWS_OPT = 10,         /*!< TCP protocol layer receive window size */
    QCM_TCP_SEND_WINDOWS_OPT = 11,         /*!< TCP protocol layer send window size */
    QCM_UDP_FILTER_OPT = 12,               /*!< Configure whether to filter UDP packets, preventing unrecorded UDP packet access */
    QCM_TCP_MSS_OPT = 13,                  /*!< TCP MSS configuration */
    QCM_DNS_CACHE_OPT = 14,                /*!< DNS cache configuration */
    QCM_DNS_RETRY_TIME_OPT = 15,           /*!< DNS retry time configuration */
    QCM_DNS_RETRY_COUNT_OPT = 16,          /*!< DNS retry count configuration */
} qcm_socket_system_option_e;
```

| 成员 | 说明 |
| --- | --- |
| QCM_TCP_KEEPALIVE_OPT | 用于配置是否启用TCP Keepalive保活功能。 0：禁用 1：启用。 |
| QCM_TCP_KEEPIDLE_OPT | 用于配置keepalive的空闲时间 |
| QCM_TCP_KEEPINTVL_OPT | 用于配置keepalive探测包的发送间隔时间 |
| QCM_TCP_KEEPCNT_OPT | 用于配置keepalive探测包的发送次数 |
| QCM_TCP_WINDOWS_SCALING_OPT | 用于修改系统协议栈的TCP窗口缩放因子 |
| QCM_TCP_RETRY_TIME_OPT | 用于配置TCP重传间隔时间，建议与QCM_TCP_RETRY_COUNT_OPT（TCP重传次数）一同配置。 |
| QCM_TCP_RETRY_COUNT_OPT | 用于配置TCP重传次数，建议与QCM_TCP_RETRY_TIME_OPT一同配置 |
| QCM_TCP_DELAY_ACK_OPT | TCP协议层延迟发送，避免TCP内部因等待数据包发送而产生延迟，但仍无法完全避免 |
| QCM_TCP_TIMEWAIT_FAST_RELEASE_OPT | 控制底层TCP关闭时TIME_WAIT状态的快速释放动作 |
| QCM_TCP_RECV_WINDOWS_OPT | TCP协议层接收窗口大小 |
| QCM_TCP_SEND_WINDOWS_OPT | TCP协议层发送窗口大小 |
| QCM_UDP_FILTER_OPT | 用于配置是否过滤UDP数据包，阻止未记录的UDP数据包接入。 0：禁用UDP过滤 1：启用UDP过滤 |
| QCM_TCP_MSS_OPT | 用于配置TCP MSS |
| QCM_DNS_CACHE_OPT | 用于配置DNS缓存 |
| QCM_DNS_RETRY_TIME_OPT | 用于配置DNS重试时间 |
| QCM_DNS_RETRY_COUNT_OPT | 用于配置DNS重试次数 |

