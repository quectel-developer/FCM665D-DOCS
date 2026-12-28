<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# DES_3DES加解密

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-12-14 | Brice Ning | 文档创建 |
| 0.0.1 | 2026-12-14 | Brice Ning | 临时版本 |

## 功能概述

提供DES（Data Encryption Standard）与3DES（Triple DES）数据加解密功能。DES/3DES属于安全强度较低的加密算法，为兼容旧系统及部分特殊行业的网关，系统保留了对这两种算法的支持；在无兼容性要求的场景下，建议优先使用安全性更高的AES算法。

## DES/3DES加解密API

### 头文件

*mbedtls/des.h*

### 函数概览

| 函数 | 说明 |
| --- | --- |
| mbedtls_des3_init() | 初始化3DES上下文 |
| mbedtls_des3_free() | 清除密钥数据并释放3DES上下文 |
| mbedtls_des3_set3key_enc() | 设置3DES加密密钥（168位） |
| mbedtls_des3_set3key_dec() | 设置3DES解密密钥（168位） |
| mbedtls_des3_crypt_ecb() | 执行3DES ECB模式的数据块加解密 |

### 函数详解

#### mbedtls_des3_init

- **功能描述**：初始化3DES上下文。调用其他任何3DES函数前，必须先调用本函数完成初始化。
- **函数原型**

```c
void mbedtls_des3_init(mbedtls_des3_context *ctx);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ctx | 输出 | mbedtls_des3_context * | 待初始化的3DES上下文指针；详见mbedtls_des3_context |

- **返回值说明**：无

#### mbedtls_des3_free

- **功能描述**：清除上下文中的密钥数据并释放3DES上下文。
- **函数原型**

```c
void mbedtls_des3_free(mbedtls_des3_context *ctx);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ctx | 输入/输出 | mbedtls_des3_context * | 已初始化的3DES上下文指针；详见mbedtls_des3_context |

- **返回值说明**：无

#### mbedtls_des3_set3key_enc

- **功能描述**：设置3DES加密密钥（168位，24字节），并生成加密所用的内部轮密钥。
- **函数原型**

```c
int mbedtls_des3_set3key_enc(mbedtls_des3_context *ctx, const unsigned char key[24]);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ctx | 输入/输出 | mbedtls_des3_context * | 已初始化的3DES上下文指针；详见mbedtls_des3_context |
| key | 输入 | const unsigned char[24] | 24字节的加密密钥 |

- **返回值说明**：*0*：函数执行成功其他值：函数执行失败

#### mbedtls_des3_set3key_dec

- **功能描述**：设置3DES解密密钥（168位，24字节），并生成解密所用的内部轮密钥。
- **函数原型**

```c
int mbedtls_des3_set3key_dec(mbedtls_des3_context *ctx, const unsigned char key[24]);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ctx | 输入/输出 | mbedtls_des3_context * | 已初始化的3DES上下文指针；详见mbedtls_des3_context |
| key | 输入 | const unsigned char[24] | 24字节的解密密钥 |

- **返回值说明**：*0*：函数执行成功其他值：函数执行失败

#### mbedtls_des3_crypt_ecb

- **功能描述**：执行3DES ECB模式的数据块加解密，单次固定处理8字节数据块。执行加密还是解密，由此前设置的密钥类型决定。
- **函数原型**

```c
int mbedtls_des3_crypt_ecb(mbedtls_des3_context *ctx, const unsigned char input[8], unsigned char output[8]);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| ctx | 输入/输出 | mbedtls_des3_context * | 已初始化并成功设置密钥的3DES上下文指针；详见mbedtls_des3_context |
| input | 输入 | const unsigned char[8] | 8字节输入数据块（明文或密文） |
| output | 输出 | unsigned char[8] | 存放8字节输出结果的缓冲区 |

- **返回值说明**：*0*：函数执行成功其他值：函数执行失败

