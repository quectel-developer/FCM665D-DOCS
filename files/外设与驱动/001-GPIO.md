<!--
适用硬件: 移远 FCM665D 双网开发板（板载 FCM665D + EG800ZCN）
软件框架: UniRTOS
来源: 飞书知识库（2026-12-25 同步）
-->

# GPIO

***Copyright © Quectel Wireless Solutions Co., Ltd. 2026. All rights reserved.***

---

## 修订记录

| 版本 | 日期 | 作者 | 变更描述 |
| --- | --- | --- | --- |
| - | 2026-12-11 | Brice Ning | 文档创建 |
| 0.0.1 | 2026-12-11 | Brice Ning | 临时版本 |

## 功能概述

GPIO（General Purpose Input/Output，通用输入输出）是一种通用的数字输入/输出接口，广泛应用于微处理器、微控制器及其他嵌入式系统中，用于与外部电子元件或设备进行通信。

### 物理结构

GPIO物理电路结构如下图所示：

![图 1](../images/d073-01.png)

**I/O引脚**：微控制器或微处理器上的硬件接口，用于外接设备。每一个GPIO引脚均可通过软件配置为输入模式或输出模式。

**保护二极管(Protection Diode)**：专用二极管，用于保护微控制器或微处理器的I/O引脚免受电压反冲或静电放电的影响。

**上拉/下拉电阻**：用于定义GPIO引脚在空闲或无输入信号时的状态。上拉电阻将GPIO引脚连接至正电源，使其默认处于高电平状态；下拉电阻将GPIO引脚连接至地线，使其默认处于低电平状态。相关配置由软件通过寄存器控制。

**P-MOS管和N-MOS管**：由P-MOS管和N-MOS管组成的单元电路，支撑GPlO实现推挽输出、开漏输出两种工作模式。

**TTL施密特触发器**：用于处理噪声或不稳定的输入信号。通过设定两个不同的阈值（上阈值和下阈值）消除数字信号的噪声，从而提供更准确的数字信号。

**输出驱动器**：控制GPIO引脚在输出模式下的电压和电流。

**输入接收器**：处理来自GPIO引脚的输入信号。在大多数情况下，它可能包括一个TTL施密特触发器，用于消除数字信号的噪声。

### 工作模式

#### 输入模式

##### 浮空输入

浮空输入模式也称为Hi-Z或高阻抗状态。该模式下，GPIO引脚不会被拉至任何逻辑电平，处于悬空状态。浮空输入模式下，GPIO引脚容易拾取电噪声并可能读取电平随机值，若无特殊技术需求，一般不推荐使用。

如下图所示，红色高亮部分为数据传输通道：外部电平信号通过编号① I/O引脚进入芯片内部，由编号②TTL施密特触发器整形后，送至③“输入数据寄存器”，在“输入数据寄存器”的另一端，即编号④，CPU可通过内部数据总线随时读取I/O引脚的电平变化状态。

![图 2](../images/d073-02.png)

##### 上拉输入

上拉电阻连接在GPIO 引脚与电源电压(VDD)之间。当引脚没有外部驱动信号时，电平将被上拉至逻辑高电平。若需要GPIO引脚默认保持高电平，可配置为上拉输入模式。相比浮空输入模式，上拉输入在信号通路中接入上拉电阻，阻值通常为30kQ2~50 kQ。1O端口无输入信号时，引脚维持高电平(由VDD通过上拉电阻提供);当I/O端口接入低电平信号时，引脚电平变为低电平。

![图 3](../images/d073-03.png)

##### 下拉输入

下拉电阻连接在GPIO引脚与地(VSS)之间。当引脚没有外部驱动信号时，电平将被拉至逻辑低电平。若需要GPIO引脚默认保持低电平，可配置为下拉输入模式。下拉输入模式在信号通路接入下拉电阻，阻值通常为30kQ~50kQ。

![图 4](../images/d073-04.png)

##### 模拟输入

该模式无上下拉电阻，电信号不经过TTL施密特触发器，直接进入模拟输入通道，一般用于ADC数据采集。

![图 5](../images/d073-05.png)

#### 输出模式

##### 开漏输出

开漏(Open-Drain)输出模式下，GPIO引脚仅可主动将电平拉至地，无法主动输出高电平;如需拉高电平，需外接上拉电阻至电源。

开漏输出常用于I2C通信，支持多个设备共用同一条数据线。

![图 6](../images/d073-06.png)

CPU在①端通过置位/清除寄存器或输出数据寄存器写入数据后，该数据位经②端输出控制电路并送至④端的I/O引脚。若CPU写入逻辑”1”,则③端的N-MOS管处于关闭状态，I/O引脚电平由外部上拉电阻决定;若CPU写入逻辑”O”，则③端的N-MOS管处于开启状态，I/O引脚电平被拉至低电位。

如上图所示，TTL施密特触发器处于开启状态，因此CPU可通过输入数据寄存器实时采集I/O引脚电平。利用该机制，可实现I/O引脚虚拟双向通信:当CPU输出逻辑”1"时，③端N-MOS管处于关闭状态，I/O引脚电平由外部电路决定。此时CPU从输入数据寄存器读取到的是外部信号，而非自身输出的逻辑”1"。

##### 推挽输出

推挽（Push‑Pull）输出模式下，GPIO 引脚可主动输出高电平或低电平：既能将电平 “推” 至高电平，也能将电平 “拉” 至低电平。推挽输出驱动能力较强，适合驱动 LED、电机等负载。

> [!TIP]
> 推挽输出最主要的特点是可稳定输出高电平与低电平，并且在两种电平状态下均具备驱动能力。

![图 7](../images/d073-07.png)

### GPIO中断框图

![图 8](../images/d073-08.png)

**中断屏蔽寄存器**：用于屏蔽或禁用特定的中断，阻止其触发中断服务例程。当某个位设置为1时，对应的中断将被屏蔽。  
**请求挂起寄存器**：用于存储当前挂起的中断请求。如果对应位为1，则表明相应的中断是挂起状态。  
**软件中断事件寄存器**：支持软件触发中断。向该寄存器写入数据，即可触发对应中断源的中断服务程序。

**上升沿触发选择寄存器**：配置中断在信号上升沿触发。  
**下降沿触发选择寄存器**：配置中断在信号下降沿触发。  
**边沿检测电路**：硬件电路，检测信号边沿变化(上升沿或下降沿)，以此触发中断。  
**事件屏蔽寄存器**：用于屏蔽在特定时间内发生的中断，通常用于消除误触发的中断。  
**脉冲发生器**：在硬件中，脉冲发生器可以生成一系列的脉冲，用于触发定时或同步的事件，包括中断。  
**NVIC**：属于 ARM Cortex-M 内核组件，负责中断管理。支持中断优先级嵌套，维护中断向量(指向中断服务程序的入口指针)。

### 引脚复用

在多数微控制器和处理器中，一些特定的物理引脚可以配置成不同的功能，该机制称为引脚复用（Pin Multiplexing）。引脚复用的核心是让单个引脚可在不同硬件模块之间切换，为硬件设计带来更高的灵活性。引脚复用主要用于节约空间、降低成本，减少芯片所需物理引脚数量。

![图 9](../images/d073-09.png)

嵌入式芯片的物理引脚可配置为多种功能，例如:

- 作为GPIO，实现通用数字输入/输出；
- 作为SPI接口引脚，与其他SPI设备通信；
- 作为UART接口引脚，实现串行通信；
- 或是承担其他专用功能，如ADC输入、PWM输出等。

进行嵌入式系统设计时，可依据软硬件需求配置引脚功能。部分嵌入式平台支持在运行阶段动态切换引脚功能，大幅提升设计灵活性。

引脚复用同样存在限制:单个引脚无法同时实现多项功能，系统设计时需要重点考虑该约束。此外，引脚复用会增加系统复杂度，往往需要配套软件完成引脚的配置与管理。

### 按键消抖

按键消抖是电子系统处理机械按键输入时的常用处理机制。受机械触点特性影响，按键按下或松开瞬间，触点会反复通断，短时间内产生多次电平跳变，该现象称为按键抖动。若不作处理，系统会误判为多次按键动作，因此需要采取手段消除或抑制抖动带来的影响。

按键消抖方案主要分为硬件消抖和软件消抖。

#### 硬件消抖

硬件消抖旨在抑制机械按键的抖动，让电路获得稳定、无干扰的电平信号。常用硬件消抖方式如下:

##### RC滤波器

**构成：**

- **电阻(R)**： 连接至按键一端。
- **电容(C)**： 从按键的另一端连接到地线。

**特性：**

- **低通滤波器**： 允许低频信号通过，过滤高频信号。

**工作原理：**

- 按键按下或松开时，电容开始充电或放电。对于触点抖动带来的快速电压跳变，RC滤波器可以平滑电压波形，避免按键误识别。
- 平滑效果由RC时间常数(T= RxC)决定;该时间常数代表电容充电至目标电压的63.2%所需要的时间。

**常用参数：**

- **电阻(R)**： 一般取值范围：1 kΩ~10 kΩ
- **电容(C)**： 一般取值范围：0.1 µF~10 µF

**优点：**

1. **简单性**： 仅需要两个基本组件。
2. **经济性**： 电阻和电容均为低成本元件。
3. **有效性**： 可满足大多数常规场景的消抖需求。

**缺点：**

1. **响应延迟**： RC时间常数过大时，会造成按键响应滞后。
2. **环境敏感性**： 温湿度变化可能会改变电容容量，消抖效果随之变化。
3. **场景受限**： 对响应速度要求很高的场合，RC滤波并非最优方案。

采用RC滤波实现按键硬件消抖时，需要合理选取R、C参数，在滤除抖动和控制响应延迟之间取得平衡。设计过程中可通过测试不同阻容组合，确定最优消抖参数。

##### TTL施密特触发器

TTL施密特触发器本质是具备双阈值的电压比较器，既可以是独立器件，也可集成在微控制器内部。

**特性：**

- **双阈值**： TTL施密特触发器的主要特性是其拥有两个阈值，即上阈值(Vt+)和下阈值(Vt-)。

**工作原理：**

- 输入电压上升至超过上阈值(Vt+)时，输出电压切换为高电平。
- 输入电压下降至低于下阈值(Vt-)时，输出电压切换为低电平 。
- 该特性保证输入小幅波动(例如信号抖动)不会改变输出状态，可有效滤除抖动。

**常用参数：**

- **上阈值(Vt+)** 和 **下阈值(Vt-)**： 两个阈值的差值称为滞回电压(滞后区间)

**优点：**

1. **抗抖动能力强**: 依靠双阈值滞回特性，对输入噪声、信号抖动有良好抑制能力。
2. **输出电平稳定**: 输出为确定的高/低电平，不会出现浮空不定的中间状态。
3. **普及度高**: 大量微控制器的GPIO输入内置可配置的TTL施密特触发器。

**缺点：**

1. **存在信号延迟**:  输入信号变化缓慢时，会引入少量延时。
2. **高频场景受限**:  对于高频信号，TTL施密特触发器可能造成信号畸变，并非最优方案。
3. **额外成本**:  微控制器内部集成时一般无额外开销;若使用独立外部器件，会增加物料成本。

##### 电容并联

**构成：**

- **电容 (C)**： 直接与按键并联，一端连接按键，另一端连接地线。

**特性：**

- **充放电延迟**： 由于电容的特性，电容充放电均需要一定时间。

**工作原理：**

- 按键未按下时，电容处于放电状态。
- 按键按下时，电容开始充电，但需要一定的时间才能完全充满。这种充电行为有助于滤除按键按下时可能出现的短时抖动。
- 按键松开时，电容也会在一定的时间内放电，滤除可能的释放抖动。

**常用参数：**

- **电容值**： 一般取值范围：1 nF~10 µF。具体值取决于系统的特定需求和按键抖动的频率。

**优点：**

1. **结构简单**：仅需单个电容，布线简便。
2. **成本低廉**： 电容为通用低成本器件。
3. **消抖效果良好**： 对绝大多数常规按键抖动有较好抑制作用

**缺点：**

1. **响应延迟**： 过大的电容可能导致按钮响应的明显延迟。
2. **环境敏感**： 温湿度变化会改变电容容量，影响消抖效果。
3. **易耦合电源噪声**： 大容量并联电容可能放大系统内其他模块产生的电源噪声。
4. **适用场景受限:** 不适合对响应速度要求极高的应用。

##### RS触发器

**构成：**

- RS触发器通常是由两个NAND门或NOR门构成的基础双稳态电路。
- 包含两路输入： R（Reset）和S（Set）。
- 包含两路输出： Q 和~Q（Q的反相信号）。

**特性：**

- 双稳态： RS触发器始终具备两种稳定输出状态。

**工作原理：**

- S为1、R为0时，Q输出1，~Q输出0。
- R为1、S为0时，Q输出0，~Q输出1。
- S、R均为0时，RS触发器维持原有状态不变。
- S、R同时为1属于非法输入状态，会造成输出不确定。

为了消除按键抖动，RS触发器可以配置为只有在按键真正按下或释放时才改变其状态。与按键相关的任何短暂抖动都不会导致RS触发器的输出发生更改，以此实现消抖。

**常用参数：**

- 输入逻辑级别： 对于NAND版本的RS触发器，正常逻辑级别为1，对于NOR版本的RS触发器，正常逻辑级别为0。

**优点：**

1. **高效消抖**： 即使输入信号噪声大，也能输出稳定电平。
2. **明确的输出状态**： 任意时刻输出为明确的高电平或低电平。
3. **低成本**：可由基础逻辑门搭建实现。

**缺点：**

1. **复杂性**： 相比电容并联或TTL施密特触发器方法，所需器件更多、布线更复杂。
2. **不允许的状态**： RS触发器有一个不允许的输入状态，需要谨慎设计以避免该状态。
3. **电源需求**： 需要为触发器提供适当的电源。

##### 专用消抖电路

市场上也有一些专用的消抖IC，例如MAX6816、MAX6817和MAX6818。这些IC内部包含了滤波和TTL施密特触发器，可以直接连接到按键并输出稳定的数字信号。

> [!TIP]
> 选择的消抖方法和组件值应考虑按键的抖动频率和持续时间。如果使用RC滤波器，需要确保RC时间常数既可以消除抖动，又不会过度延迟按键响应。处于噪音环境时，还需额外考虑外部电磁干扰等影响因素。测试尤为重要:设计完成后，应对系统开展充分验证，保证消抖电路在全部预期工况下均可正常工作。

#### 软件消抖

软件消抖依靠软件算法与逻辑处理来消除按键抖动。相较于硬件消抖，软件消抖对各类应用场景具备更高的灵活性，但会占用一定的处理器资源。

以下为嵌入式中常用的软件消抖方案:

##### 软件延时

**工作原理：**

程序检测到按键状态跳变(例如由未按下变为按下)时，不会立刻响应，而是先等待一段预设延时。延时结束后再次采样按键电平;若状态保持不变，则判定为有效的按键动作并执行对应处理;若状态发生变化，则判定为抖动或误触发，不执行响应。

**优点：**

1. **实现简单**：延时消抖是最简单和直接的软件消抖技术，只需在按键状态改变后添加一个延迟函数，然后再次检测按键状态。
2. **资源开销小**：对比计数器或有限状态机等方案，延时消抖不需要额外的存储或计数资源。

**缺点：**

1. **响应延迟**：需要等待预设延时确认按键事件，带来可感知的响应延迟。
2. **CPU资源浪费**：若采用忙等待（busy-waiting）方式延时，此期间CPU无法处理其他任务，在资源紧张的嵌入式设备上不适用。
3. **可靠性有限**: 若抖动持续时间长于设定延时，仍会出现误判;延时设置过长时，还可能丢失快速连续按键。

##### 计数器

**工作原理：**

检测到按键状态改变时，系统不会立即确认该变化，而是启动计数器。在连续的几次检测中，如果按键状态持续保持改变状态，则计数器累加；如果按键恢复至原始状态，则计数器重置。只有当计数器值达到预设阈值时，才判定为真实按键动作，系统做出响应。短时抖动无法让计数器达到阈值，因此不会被误判为有效按键事件。

**优点：**

1. **可靠性高**：与简单的延时消抖相比，计数器消抖能够更可靠地滤除短时间的抖动。
2. **响应性好**：按键持续按下时，系统可较快确认动作，兼顾响应速度。
3. **灵活性**：可调整计数阈值，适配不同按键以及抖动特性。

**缺点：**

1. **资源消耗**：需要为每个按键使用一个计数器或为系统使用一个全局计数器，可能会额外消耗存储资源和计时资源。
2. **复杂性增加**：比延时消抖实现逻辑更复杂，多按键场景下尤为明显。
3. **存在延迟风险**：阈值设置过高时，会带来按键响应滞后，影响使用体验。

##### 有限状态机(FSM)

**工作原理：**

基于有限状态机(FSM)的消抖，是为按键定义多种状态，依据当前状态与输入信号决定下一个状态。

典型的按键FSM可能包含如下状态：未按下、可能按下、已按下、可能释放。初始状态为未按下。

- 当按键按下时，FSM切换至可能按下状态，并启动计时器。
- 如果计时器达到指定时间且按键仍保持按下状态，则FSM切换至已按下状态。
- 按键释放时，FSM切换至可能释放状态，再次启动计时器。
- 如果计时器达到指定时间且按键仍保持释放状态，FSM切换至未按下状态。

只有按键稳定维持同一状态达到设定时长，才会被系统确认;短时抖动不会触发有效状态跳转，以此实现消抖。

**优点：**

1. **可靠性高**：FSM能够准确地识别和滤除短暂的抖动。
2. **灵活性**：FSM结构允许开发者添加更多的状态和逻辑，例如双击、长按等特殊情况。
3. **清晰的逻辑结构**：FSM为按键处理提供了清晰、结构化的框架，便于理解和维护。

**缺点：**

1. **实现复杂度高**：相比其他软件消抖方式，代码逻辑更繁琐。
2. **资源占用**：通常需要定时器/中断资源，同时占用存储空间保存当前状态。
3. **可能的响应延迟**：基于FSM结构和使用的计时器，可能导致按键响应延迟。

### 注意事项

#### 电源和地

- 确保GPIO引脚连接的设备和主控制器共享同一个地（GND）。
- 避免将GPIO引脚连接至超出其指定电压范围的电压，否则可能造成器件损坏。

#### 电流限制

- 每个GPIO引脚都有一个最大源电流和沉电流限制，超出这些限制可能会损坏引脚或整个芯片。
- 使用适当的电阻以限制连接至GPIO引脚的电流。

#### 输入模式

- GPIO配置为输入模式时，请勿向该引脚施加驱动电压。
- 悬空的输入引脚会读到随机电平，因此一般建议使用上拉电阻或下拉电阻。

#### 输出模式

- 禁止将两个GPIO输出引脚直接相连，否则当它们输出不同的电平时，可能会导致短路。
- 当引脚设置为输出模式时，避免对其施加外部电压。

#### 防抖动

- 使用GPIO读取机械开关或按键时，可能会出现按键抖动现象，需采用硬件或软件消抖方案进行处理，详见[按键消抖](#按键消抖)。

#### 中断

- 对响应时效要求高的应用，建议采用GPIO中断，而非轮询GPIO状态。
- 中断服务程序(ISR)应尽量精简，禁止在内部执行耗时操作。

#### 保护电路

- 可搭配合适的保护器件(如瞬态电压抑制器TVS二极管)，保护GPIO引脚免受电压尖峰冲击。
- 处理模拟信号的应用场景，可考虑使用RC滤波器。

#### 外设冲突

- 部分微控制器的GPIO引脚存在功能复用(PWM、ADC、通信接口等)，设计时需留意潜在功能冲突。

#### 热设计

- 大电流流经GPIO引脚时，需评估温升风险，防止引脚过热。

#### 固件/软件考虑因素

- 改GPIO配置或状态前，务必确认当前配置。
- 启动阶段将所有GPIO初始化至确定状态，避免出现不确定行为。

#### EMI/RFI

- GPIO走线可能成为电磁干扰(EMI)、射频干扰(RFI)的干扰源或受扰对象，可通过合理布局、接地与屏蔽措施降低干扰。

## GPIO API

### 头文件

*qosa_gpio.h*

*qosa_pinctrl.h*

### 函数概览

| 函数 | 说明 |
| --- | --- |
| qosa_gpio_init() | 初始化GPIO配置 |
| qosa_gpio_deinit() | 去初始化GPIO配置 |
| qosa_get_pin_default_cfg() | 获取对应GPIO引脚的默认配置 |
| qosa_pinctrl_set_option() | 配置指定引脚的功能选择、上拉/下拉以及驱动强度等属性 |
| qosa_pin_set_func() | 用于配置对应模块引脚的功能 |
| qosa_pin_get_func() | 用于获取对应模块引脚的功能 |
| qosa_gpio_set_level() | 设置指定GPIO的引脚电平 |
| qosa_gpio_get_level() | 获取指定GPIO的引脚电平 |
| qosa_gpio_set_direction() | 设置GPIO的输入/输出模式 |
| qosa_gpio_get_direction() | 获取指定GPIO引脚的输入/输出模式 |
| qosa_gpio_set_pull() | 配置指定GPIO引脚的上下拉模式 |
| qosa_gpio_get_pull() | 获取指定GPIO引脚的上下拉模式 |
| qosa_interrupt_register() | 为指定的GPIO引脚注册中断配置 |
| qosa_interrupt_unregister() | 取消注册中断回调函数 |
| qosa_interrupt_enable() | 使能中断回调函数 |
| qosa_interrupt_disable() | 禁用中断回调函数 |

### 函数定义

#### qosa_gpio_init

- **功能描述**

     初始化GPIO配置，包括方向、上拉/下拉和输出电平。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_init(qosa_gpio_num_e gpio_num, qosa_gpio_direction_e gpio_direction, qosa_gpio_pull_e gpio_pull, qosa_gpio_level_e gpio_level);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要初始化的GPIO引脚号 |
| gpio_direction | 输入 | qosa_gpio_direction_e | 输入/输出模式 |
| gpio_pull | 输入 | qosa_gpio_pull_e | 上拉/下拉模式 |
| gpio_level | 输入 | qosa_gpio_level_e | 引脚电平 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_gpio_deinit

- **功能描述**

去初始化GPIO配置。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_deinit(qosa_gpio_num_e gpio_num);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要取消初始化的GPIO引脚号 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_get_pin_default_cfg

- **功能描述**

获取对应GPIO引脚的默认配置。

- **函数原型**

```c
qosa_gpio_error_e qosa_get_pin_default_cfg(qosa_uint8_t pin_num, qosa_pin_cfg_t *pin_cfg);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| pin_num | 输入 | qosa_uint8_t | 需要获取默认配置的pin脚号 |
| pin_cfg | 输出 | qosa_pin_cfg_t * | 用于接收获取的默认配置 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_pinctrl_set_option

- **功能描述**

配置指定引脚的功能选择、上拉/下拉以及驱动强度等属性。

- **函数原型**

```c
qosa_pinctrl_error_e qosa_pinctrl_set_option(qosa_pin_num_e pin_num, pinctrl_option_t option)
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| pin_num | 输入 | qosa_pin_num_e | 需要配置功能的引脚号 |
| option | 输入 | pinctrl_option_t | 引脚配置选项结构 func(bit0~bit3)：引脚功能选择；范围：0~6 pull(bit4~bit5)：配置上下拉模式 0：关闭 1：下拉 2：上拉 driver(bit6~bit8)：引脚的驱动强度；范围：0~3 smit(bit9)：TTL施密特触发器配置 0：关闭 1：开启 reserved(bit10~bit31)：保留位，必须设置为0 |

- **返回值说明**

*QOSA_PINCTRL_SUCCESS*：函数执行成功

    其他值（详见*qosa_pinctrl_error_e*）：函数执行失败

#### qosa_pin_set_func

- **功能描述**

配置对应模块引脚的功能。

- **函数原型**

```c
qosa_pinctrl_error_e qosa_pin_set_func(qosa_pin_num_e pin_num, qosa_uint8_t func_sel);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| pin_num | 输入 | qosa_pin_num_e | 需要配置功能的引脚号 |
| func_sel | 输入 | qosa_uint8_t | 需要配置的功能 |

- **返回值说明**

*QOSA_PINCTRL_SUCCESS*：函数执行成功

其他值（详见*qosa_pinctrl_error_e*）：函数执行失败

> [!TIP]
> 对于FCM665D模块，使用非默认外设引脚时，外设初始化完成后，需先调用上述函数将默认引脚恢复为普通引脚，再参照硬件设计手册中的 GPIO 复用表配置目标引脚。

#### qosa_pin_get_func

- **功能描述**

获取对应模块引脚的功能。

- **函数原型**

```c
qosa_pinctrl_error_e qosa_pin_get_func(qosa_pin_num_e pin_num, qosa_uint8_t *func_sel);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| pin_num | 输入 | qosa_pin_num_e | 需要获取配置功能的pin脚号 |
| func_sel | 输出 | qosa_uint8_t* | 接收获取到的配置功能 |

- **返回值说明**

*QOSA_PINCTRL_SUCCESS*：函数执行成功

     其他值（详见*qosa_pinctrl_error_e*）：函数执行失败

#### qosa_gpio_set_level

- **功能描述**

设置指定GPIO的引脚电平。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_set_level(qosa_gpio_num_e gpio_num, qosa_gpio_level_e gpio_level);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要设置引脚电平的GPIO引脚号，仅对输出引脚有效 |
| gpio_level | 输入 | qosa_gpio_level_e | 需要设置的输出电平 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

> [!TIP]
> 设置输出电平前，需确保引脚已配置为输出模式。

#### qosa_gpio_get_level

- **功能描述**

     获取指定GPIO的引脚电平。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_get_level(qosa_gpio_num_e gpio_num, qosa_gpio_level_e *gpio_level);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要获取引脚电平的GPIO引脚号 |
| gpio_level | 输出 | qosa_gpio_level_e* | 用于接收当前引脚电平 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_gpio_set_direction

- **功能描述**

设置GPIO引脚输入/输出模式。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_set_direction(qosa_gpio_num_e gpio_num, qosa_gpio_direction_e gpio_direction);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要设置输入/输出模式的GPIO引脚号 |
| gpio_direction | 输入 | qosa_gpio_direction_e | 需要设置的配置模式 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_gpio_get_direction

- **功能描述**

获取指定GPIO引脚的输入/输出模式。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_get_direction(qosa_gpio_num_e gpio_num, qosa_gpio_direction_e *gpio_direction);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要获取配置模式的GPIO引脚号 |
| gpio_direction | 输出 | qosa_gpio_direction_e* | 用于接收获取的配置模式值 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_gpio_set_pull

- **功能描述**

     配置指定GPIO引脚的上下拉模式，仅对输入引脚有效。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_set_pull(qosa_gpio_num_e gpio_num, qosa_gpio_pull_e gpio_pull);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要设置的GPIO引脚号 |
| gpio_pull | 输入 | qosa_gpio_pull_e | 需要设置的上下拉模式 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_gpio_get_pull

- **功能描述**

获取指定GPIO引脚的上下拉模式。

- **函数原型**

```c
qosa_gpio_error_e qosa_gpio_get_pull(qosa_gpio_num_e gpio_num, qosa_gpio_pull_e *gpio_pull);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 需要获取上下拉模式的GPIO引脚号 |
| gpio_pull | 输出 | qosa_gpio_pull_e* | 用于接收获取的上下拉模式 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_interrupt_register

- **功能描述**：为指定的GPIO引脚注册中断配置，包括中断触发模式和中断回调函数。注册后，当GPIO引脚产生中断时，系统将调用相应的回调函数进行处理。
- **函数原型**

```c
qosa_gpio_error_e qosa_interrupt_register(qosa_int_cfg_t *int_cfg);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| int_cfg | 输入 | qosa_int_cfg_t * | 指向中断配置结构体的指针 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

> [!TIP]
> 该函数会初始化GPIO为输入模式，并根据配置设置上拉/下拉电阻。完成中断注册后，还需调用对应的中断使能函数，中断方可正常触发。该函数应在qosa_interrupt_enable()之前调用，完成中断配置。

##### gpio_interrupt_cb

GPIO中断回调函数。

```c
typedef void (*gpio_interrupt_cb)(void *argv);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| argv | 输入 | void * | 用户参数 |

#### qosa_interrupt_unregister

- **功能描述**

     取消注册中断回调函数，仅对输入引脚有效。

- **函数原型**

```c
qosa_gpio_error_e qosa_interrupt_unregister(qosa_gpio_num_e gpio_num);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 待配置的GPIO引脚 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_interrupt_enable

- **功能描述**

使能中断回调函数。

- **函数原型**

```c
qosa_gpio_error_e qosa_interrupt_enable(qosa_gpio_num_e gpio_num, qosa_gpio_trigger_e pin_edge);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 配置要操作的GPIO引脚 |
| pin_edge | 输入 | qosa_gpio_trigger_e | 更新中断触发边沿配置 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

#### qosa_interrupt_disable

- **功能描述**

     禁用中断回调函数。

- **函数原型**

```c
qosa_gpio_error_e qosa_interrupt_disable(qosa_gpio_num_e gpio_num);
```

- **参数说明**

| 参数名 | 输入/输出 | 类型 | 说明 |
| --- | --- | --- | --- |
| gpio_num | 输入 | qosa_gpio_num_e | 配置要操作的GPIO引脚 |

- **返回值说明**

*QOSA_GPIO_SUCCESS*：函数执行成功

    其他值（详见[qosa_gpio_error_e](#qosa_gpio_error_e)）：函数执行失败

### 回调类型定义

### 结构体定义

#### qosa_pin_cfg_t

GPIO引脚对应的默认配置结构体定义如下：

```c
typedef struct
{
    qosa_uint8_t          pin_num;      
    qosa_uint8_t          default_func; 
    qosa_uint8_t          gpio_func;    
    qosa_gpio_num_e       gpio_num;     
    qosa_gpio_direction_e gpio_dir;     
    qosa_gpio_pull_e      gpio_pull;    
    qosa_gpio_level_e     gpio_lvl;     
} qosa_pin_cfg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| pin_num | qosa_uint8_t | 要操作的GPIO引脚号 |
| default_func | qosa_uint8_t | 要操作的GPIO引脚号的默认功能 |
| gpio_func | qosa_uint8_t | 要操作的GPIO引脚号对应的GPIO功能 |
| gpio_num | qosa_gpio_num_e | 要操作的GPIO引脚号对应的GPIO编号 |
| gpio_dir | qosa_gpio_direction_e | 要操作的GPIO引脚号的方向（输入或输出） |
| gpio_pull | qosa_gpio_pull_e | 要操作的GPIO引脚号的默认上拉/下拉设置。 |
| gpio_lvl | qosa_gpio_level_e | 要操作的GPIO引脚号的默认输出电平。 |

#### qosa_int_cfg_t

GPIO中断配置结构体定义如下：

```c
typedef struct
{
    qosa_gpio_num_e      gpio_num;      
    qosa_gpio_debounce_e gpio_debounce; 
    qosa_gpio_pull_e     gpio_pull;     
    gpio_interrupt_cb    interrupt_cb;  
    qosa_uint32_t        options;       
    void                *user_ctx;      
} qosa_int_cfg_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| gpio_num | qosa_gpio_num_e | GPIO引脚号 |
| gpio_debounce | qosa_gpio_debounce_e | GPIO中断去抖处理（暂不支持） |
| gpio_pull | qosa_gpio_pull_e | 上拉下拉模式 |
| interrupt_cb | gpio_interrupt_cb | 中断回调函数 |
| options | qosa_uint32_t | 中断模式 |
| *user_ctx | void | 用户自定义参数，在触发中断回调函数时传入 |

#### qosa_gpio_basic_isr_info_t

GPIO中断回调函数信息结构体定义如下：

```c
typedef struct
{
    qosa_gpio_num_e   gpio_num;      
    qosa_gpio_level_e trigger_level; 
} qosa_gpio_basic_isr_info_t;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| gpio_num | qosa_gpio_num_e | GPIO引脚号 |
| trigger_level | qosa_gpio_level_e | GPIO引脚电平 |

### 枚举定义

#### qosa_gpio_num_e

GPIO引脚号枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_0 = 0,
    QOSA_GPIO_1,
    QOSA_GPIO_2,
    QOSA_GPIO_3,
    QOSA_GPIO_4,
    QOSA_GPIO_5,
    QOSA_GPIO_6,
    ......
    QOSA_GPIO_MAX
}qosa_gpio_num_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_0 | GPIO引脚号0 |
| QOSA_GPIO_1 | GPIO引脚号1 |
| QOSA_GPIO_2 | GPIO引脚号2 |
| QOSA_GPIO_3 | GPIO引脚号3 |
| QOSA_GPIO_4 | GPIO引脚号4 |
| QOSA_GPIO_5 | GPIO引脚号5 |
| QOSA_GPIO_6 | GPIO引脚号6 |
| QOSA_GPIO_MAX | GPIO引脚号的最大值 |

#### qosa_gpio_direction_e

GPIO引脚的输入输出模式枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_DIRECTION_INPUT, 
    QOSA_GPIO_DIRECTION_OUTPUT 
} qosa_gpio_direction_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_DIRECTION_INPUT | 输入模式 |
| QOSA_GPIO_DIRECTION_OUTPUT | 输出模式 |

#### qosa_gpio_pull_e

GPIO引脚的上拉和下拉模式枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_PULL_NONE, 
    QOSA_GPIO_PULL_DOWN, 
    QOSA_GPIO_PULL_UP    
} qosa_gpio_pull_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_PULL_NONE | 关闭内部上拉模式和下拉模式 |
| QOSA_GPIO_PULL_DOWN | 启用内部下拉模式 |
| QOSA_GPIO_PULL_UP | 启用内部上拉模式 |

#### qosa_gpio_level_e

GPIO引脚的高低电平枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_LEVEL_LOW, 
    QOSA_GPIO_LEVEL_HIGH 
} qosa_gpio_level_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_LEVEL_LOW | 逻辑低电平 |
| QOSA_GPIO_LEVEL_HIGH | 逻辑高电平 |

#### qosa_gpio_error_e

GPIO操作相关的错误码枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_SUCCESS = 0,                                       
    QOSA_GPIO_EXECUTE_ERR = 1 | (QOSA_COMPONENT_BSP_GPIO << 16), 
    QOSA_GPIO_CFG_NOT_SUPPORT_ERR,                              
    QOSA_GPIO_INVALID_PARAM_ERR,                                 
    QOSA_GPIO_OPEN_ERR,                                          
    QOSA_GPIO_CONFIG_ERR,                                        
    QOSA_GPIO_CALLBACK_ERR,                                      
    QOSA_GPIO_LEVEL_TRIGGER_ERR,                                 
    QOSA_GPIO_MEM_NULL_ERR,                                      
    QOSA_GPIO_SET_DRVING_ERR,                                    
} qosa_gpio_error_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_SUCCESS | 执行成功 |
| QOSA_GPIO_EXECUTE_ERR | 执行失败 |
| QOSA_GPIO_CFG_NOT_SUPPORT_ERR | 不支持参数 |
| QOSA_GPIO_INVALID_PARAM_ERR | 参数无效 |
| QOSA_GPIO_OPEN_ERR | 打开失败 |
| QOSA_GPIO_CONFIG_ERR | 配置失败 |
| QOSA_GPIO_CALLBACK_ERR | 回调配置失败 |
| QOSA_GPIO_LEVEL_TRIGGER_ERR | 中断使能失败 |
| QOSA_GPIO_MEM_NULL_ERR | 参数指针为空 |
| QOSA_GPIO_SET_DRVING_ERR | 设置失败 |

#### qosa_gpio_trigger_e

GPIO中断触发模式枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_TRIGGER_DISABLED,     
    QOSA_GPIO_TRIGGER_LOW_LEVEL,    
    QOSA_GPIO_TRIGGER_HIGH_LEVEL,   
    QOSA_GPIO_TRIGGER_FALLING_EDGE, 
    QOSA_GPIO_TRIGGER_RISING_EDGE,  
    QOSA_GPIO_TRIGGER_BOTH_EDGE     
} qosa_gpio_trigger_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_TRIGGER_DISABLED | 禁用中断（暂不支持），可通过调用qosa_interrupt_disable()禁用中断 |
| QOSA_GPIO_TRIGGER_LOW_LEVEL | 低电平触发 |
| QOSA_GPIO_TRIGGER_HIGH_LEVEL | 高电平触发 |
| QOSA_GPIO_TRIGGER_FALLING_EDGE | 下降沿触发 |
| QOSA_GPIO_TRIGGER_RISING_EDGE | 上升沿触发 |
| QOSA_GPIO_TRIGGER_BOTH_EDGE | 上升沿和下降沿均触发（暂不支持） |

#### qosa_gpio_debounce_e

GPIO中断去抖方式枚举定义如下：

```c
typedef enum
{
    QOSA_GPIO_DEBOUNCE_DIS,
    QOSA_GPIO_DEBOUNCE_EN   
} qosa_gpio_debounce_e;
```

| 成员 | 说明 |
| --- | --- |
| QOSA_GPIO_DEBOUNCE_DIS | 不启用 GPIO 去抖。 |
| QOSA_GPIO_DEBOUNCE_EN | 启用 GPIO 去抖（暂不支持） |

## 应用逻辑流程图

## 示例代码

完整示例代码请查看[https://github.com/UniRTOS/UniRTOS-Doc-Examples/blob/main/peripheral/gpio/gpio_demo.c](https://github.com/UniRTOS/UniRTOS-Doc-Examples/blob/main/peripheral/gpio/gpio_demo.c)

