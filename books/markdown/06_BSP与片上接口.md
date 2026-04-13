<h1 align="center">第6章 BSP与片上接口</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 时钟树](#1-时钟树)
- [2. 寄存器与内存](#2-寄存器与内存)
- [3. GPIO](#3-gpio)
- [4. 中断控制器](#4-中断控制器)
  - [4.1. Distributor](#41-distributor)
  - [4.2. Cpu Interface](#42-cpu-interface)
- [5. 定时器](#5-定时器)
- [6. 看门狗](#6-看门狗)
- [7. PWM](#7-pwm)
- [8. UART](#8-uart)
- [9. I2C](#9-i2c)
  - [9.1. 协议](#91-协议)
  - [9.2. I2C设备](#92-i2c设备)
    - [9.2.1. EEPROM](#921-eeprom)
- [10. SPI](#10-spi)
  - [10.1. 协议](#101-协议)
  - [10.2. QSPI](#102-qspi)
  - [10.3. SPI设备](#103-spi设备)
    - [10.3.1. Flash](#1031-flash)
- [11. ADC \& DAC](#11-adc--dac)
- [12. DMA](#12-dma)
- [13. LCD](#13-lcd)
  - [13.1. 时序](#131-时序)
  - [13.2. 帧率与显存](#132-帧率与显存)

-----------------------------------------------------------------------------
#### 1. 时钟树
    （敬请期待）

#### 2. 寄存器与内存
    （敬请期待）

#### 3. GPIO
    （敬请期待）

#### 4. 中断控制器
GIC（Generic Interrupt Controller）为通用中断控制器，用于接收硬件中断信号，并经过一定处理后，分发给对应的CPU进行处理。
包括以下中断类型：

| 类型 | 中断号范围 | 描述 |
| ----- | --------- | ---- |
| SGI   | 0 ～ 15 | Software Generated Interrupt，软件触发的中断。软件可通过写GICD_SGIR寄存器来触发一个中断事件，一般用于核间通信 |
| PPI   | 16 ～ 31 | Private Peripheral Interrupt，私有外设中断。这是每个核心私有的中断，PPI会送达到指定的CPU上，比如每个核心的私有定时器 |
| SPI   | 32 ～ 1019 | Shared Peripheral Interrupt，公用的外部设备中断，也定义为共享中断。中断产生后，可以分发到某一个CPU上。如按键中断，串口接收完成中断 |
| LPI   | >= 8192 | Locality-Specific Peripheral Interrupt，LPI 是GICv3的新特性，是一种基于消息的中断，配置一般保存在表中，而非寄存器。如PCIe的MSI/MSI-x中断 |

中断号1020 ~ 1023保留，如果不算LPI，当发现中断号大于1019时，即可认为中断号错误。
GIC的中断号只是用于ARM处理器的宏观层面，实际上还有下级中断号，比如GPIO，每个引脚都可能用来接收输入中断，但GPIO也只是占用GIC的一个中断号，无法区分是哪个引脚；故GPIO自身也将作为一个中断控制器，管理下属的各个引脚中断，具体由GPIO寄存器决定。
中断一般都允许嵌套和优先级抢占，即中断A发生后，在未退出前又发生了另一个中断B，如果中断B优先级高于A，将打断A的运行，转而先执行B，即发生了中断嵌套。由于中断函数执行前需要保存上下文，并切换ARM工作模式（USER/SYS/SVC ---> IRQ），所幸的是，IRQ模式的栈区和用户模式的大概率不是同一个，上下文存储在用户模式的栈区，不会挤压IRQ的栈空间；但对于中断A，被中断B打断后，A的上下文将存储在IRQ栈区中，而中断B也还要继续使用IRQ栈区，如果中断B又被中断C打断，一直嵌套下去，IRQ栈恐怕难以承受，最终引发栈溢出。所以一般嵌套层数都有限制，不允许嵌套过深；而像著名的Linux内核，直接禁止了中断嵌套，不允许高优先级中断抢占，任何时候只能有一个中断服务函数执行。
一个中断响应流程如下：

中断号1020 ~ 1023保留，如果不算LPI，当发现中断号大于1019时，即可认为中断号错误。
GIC的中断号只是用于ARM处理器的宏观层面，实际上还有下级中断号，比如GPIO，每个引脚都可能用来接收输入中断，但GPIO也只是占用GIC的一个中断号，无法区分是哪个引脚；故GPIO自身也将作为一个中断控制器，管理下属的各个引脚中断，具体由GPIO寄存器决定。

中断一般都允许嵌套和优先级抢占，即中断A发生后，在未退出前又发生了另一个中断B，如果中断B优先级高于A，将中断A的运行，转而先执行B，即发生了中断嵌套。
中断触发时将自动切换ARM工作模式（USER/SYS/SVC ---> IRQ），此时中断处于关闭状态（cpsr寄存器中断位置1），即使有其他中断发生，也无法进来。IRQ模式的r0～r12寄存器与用户模式（USR/SYS/SVC）共用，为了防止寄存器被覆盖，需要先保存它们（压入栈中），等中断要退出时，再将寄存器还原，就好像中断从未发生过。
根据《汇编与ARM架构基础》可知，IRQ模式的栈与SVC、USR/SYS有别，上下文（寄存器）存储在IRQ模式的栈中。比如以下代码：
```nasm
/* 保存上下文 */
.macro _exception_save_params
    sub sp, sp, #68                     @ 栈寄存器sp_irq自减68, 空出来的区域用于保存上下文

    stmia sp, {r0 - r12}                @ 将r0 ~ r12存入栈中, 从下向上, r0在末. 占有大小: 13 * 4 = 52
    add r8, sp, #60                     @ r8 = sp + 60, 该位置用来保存pc寄存器
    add r7, sp, #64                     @ r7 = sp + 64, 该位置用来保存spsr寄存器
    stmdb r8, {sp, lr}                  @ [sp + 56]: 存储lr寄存器; [sp + 52]: 存储此时的sp寄存器, 其实也可以不存储, 无特别意义
    str lr, [r8]                        @ 将lr当成未来的pc寄存器值, 存入到[sp + 60]的位置
    mrs r5, spsr                        @ 取出spsr
    str r5, [r7]                        @ 存储spsr
.endm

/* 上下文保存后, 由下至上分别是: r0, r1, ..., r12, sp, lr, lr (pc), spsr */

/* 恢复上下文 */
.macro _exception_restore_params
    ldr r0, [sp, #64]                   @ 从[sp + 64]读出spsr
    msr spsr, r0                        @ 更新spsr

    ldmia sp, {r0 - r12}                @ 由下至上, 弹出r0 ~ r12, 恢复各寄存器的值
    ldr lr, [sp, #60]                   @ 从[sp + 60]读出pc寄存器值, 暂时放到lr寄存器中
    add sp, sp, #68                     @ 还原sp寄存器值: sp自增68; 到这里, sp就跟刚进中断时一样了
.endm
```

若要支持中断嵌套，需在中断服务程序中手动切回用户模式，并开启中断，此时若新中断触发，将重新自动切回IRQ模式，保存上下文，周而复始。每嵌套一层中断，sp_irq都要被用掉一段，一旦嵌套层数过深，sp_irq可能用尽，引发栈溢出，导致难以预料的后果。况且，由于新中断总是优先执行，最里层的旧中断将陷入等待，破坏中断的实时性。故一般禁止嵌套层数过深。

一个中断响应流程如下：
```
中断开始 ---> 中断源产生中断, 发送给GIC ---> GIC将中断发送给CPU Core ---> Core响应该中断 ---> 中断完毕, GIC更新中断状态 ---> 结束
```

所谓的中断状态，一般有4种：
| 状态 | 描述 |
| ---- | ---- |
| inactive | 中断处于无效状态 |
| pending | 中断处于有效状态，但core没有响应该中断，相当于一种等待状态 |
| active | core正在响应该中断 |
| active and pending | core正在响应该中断，但该中断源又发送中断过来 |

Core表示CPU的核心，如4核处理器，即有4个核心。GICv2支持最大8个Core核心（见于多核处理器），由distribute和cpu interface组成。
distribute和cpu interface都有各自的寄存器，一般distribute的寄存器使用D_开头，而cpu interface的寄存器名使用C_开头，很容易区分。

##### 4.1. Distributor
中断分发器，主要两个作用：
- a）实现中断分发，即将中断分发到目的CPU，PPI、SGI是各个Core独有的中断，不参与目的Core的仲裁，SPI是所有核共享的，根据配置决定中断发往的Core。最后选择最高优先级中断发送给Core。
- b）收集所有的中断来源，并且为每个中断源设置中断优先级、中断分组、以及中断发往的CPU核心。

```shell
D_CTLR          # 全局中断使能
D_ISENABLER     # 每个中断的使能。对于SPI和PPI, 每一个bit对应一个中断, 写0无任何效果, 写1时使能该中断; 可读, 读到0表示该中断处于关闭状态, 读到1表示该中断处于使能状态
D_ICENABLER     # 对于SPI和PPI, 每一个bit对应一个中断, 写0无任何效果, 写1时关闭该中断
D_IPRIORITYR    # 中断优先级。GICv2最大支持256级优先级，如果两个或多个中断具有相同的优先级，则仲裁取决于类型中断: 由中断ID来确定，中断号越小，优先级越高。
                #   若最大优先级 = 256, bit[7:0]全部使用;
                #   若最大优先级 = 128, bit[7:1]使用, bit0清0保留;
                #   若最大优先级 = 64, bit[7:2]使用, bit[1:0] 清0保留;
                #   若最大优先级 = 32, bit[7:3]使用, bit[2:0]清0保留;
                #   若最大优先级 = 16, bit[7:4]使用, bit[3:0]清0保留

D_IGROUPR       # 中断分组。GICv2将中断分为group0(安全中断, 由IRQ和FIQ驱动)和group1(由IRQ驱动). 默认情况下, 所有中断都是group0中断(对应bit写0), 并使用IRQ向连接的处理器发送信号中断请求。
                # CPU接口可以配置为使用FIQ向连接的处理器发送组0中断信号中断请求; group0 或者group1都可以分别被disable, 但是可能存在group1的中断优先级大于group0, 而group1失能, group0使能的情况, 这时候如果产生一个中断在group1中, 那么distribution将不会发送任何中断给cpu interface; 所以需要建议总要保持高优先级的中断组是enable的, 并且一个group中的中断优先级应该都大于或小于另外一个组

D_ITARGETSR     # 目的CPU
D_ISPENDR       # Set pending. 每一个bit对应一个中断, 写0无任何效果, 写1时修改为pending状态; 可读
D_ICPENDR       # Clr pending. 每一个bit对应一个中断, 写0无任何效果, 写1时取消其pending状态
D_ISACTIVER     # Set active. 每一个bit对应一个中断, 写0无任何效果, 写1时修改为active状态; 可读
D_ICACTIVER     # Clr active. 每一个bit对应一个中断, 写0无任何效果, 写1时取消其active状态
D_SGIR          # 软中断, 可以指定产生中断, 发往指定的Core, 也可以发送多个Core. 各字段结构如下：
                # bit[25:24]:   TargetListFilter;
                #               00: 按照CPUTargetList的指定, 来发送软中断;
                #               01: 按照CPUTargetList的指定, 来发送软中断, 但是不能发送给自己;
                #               10: 软中断，只能发送给自己;
                # bit[23:16]:   CPUTargetFilter; 对于多核处理器, 会给每个core一个编号. GICv2支持最多8个core, 因此core的编号就是0-7, 刚好8个bit. 如要给Core1和Core3发送软中断, 这里填入0x06即可
                # bit15:        NSATT; 0: group0, 安全中断FIQ or IRQ; 1: group1, 非安全中断IRQ. 仅Core处于安全状态时方能写bit15, 非安全状态下该位忽略
                # bit[3:0]:     SGIINTID; 发送的软中断的中断号(0 ~ 15)
```

用一个结构体表示：
```c
typedef unsigned char   kuint8_t;
typedef unsigned int    kuint32_t;

struct gic_dist
{
    kuint32_t D_CTLR;                               /*!< Offset: 0x1000 (R/W) Distributor Control Register */
    kuint32_t D_TYPER;                              /*!< Offset: 0x1004 (R/ )  Interrupt Controller Type Register */
    kuint32_t D_IIDR;                               /*!< Offset: 0x1008 (R/ )  Distributor Implementer Identification Register */
    kuint32_t RESERVED1[29];
    kuint32_t D_IGROUPR[16];                        /*!< Offset: 0x1080 - 0x0BC (R/W) Interrupt Group Registers */
    kuint32_t RESERVED2[16];
    kuint32_t D_ISENABLER[16];                      /*!< Offset: 0x1100 - 0x13C (R/W) Interrupt Set-Enable Registers */
    kuint32_t RESERVED3[16];
    kuint32_t D_ICENABLER[16];                      /*!< Offset: 0x1180 - 0x1BC (R/W) Interrupt Clear-Enable Registers */
    kuint32_t RESERVED4[16];
    kuint32_t D_ISPENDR[16];                        /*!< Offset: 0x1200 - 0x23C (R/W) Interrupt Set-Pending Registers */
    kuint32_t RESERVED5[16];
    kuint32_t D_ICPENDR[16];                        /*!< Offset: 0x1280 - 0x2BC (R/W) Interrupt Clear-Pending Registers */
    kuint32_t RESERVED6[16];
    kuint32_t D_ISACTIVER[16];                      /*!< Offset: 0x1300 - 0x33C (R/W) Interrupt Set-Active Registers */
    kuint32_t RESERVED7[16];
    kuint32_t D_ICACTIVER[16];                      /*!< Offset: 0x1380 - 0x3BC (R/W) Interrupt Clear-Active Registers */
    kuint32_t RESERVED8[16];
    kuint8_t  D_IPRIORITYR[512];                    /*!< Offset: 0x1400 - 0x5FC (R/W) Interrupt Priority Registers */
    kuint32_t RESERVED9[128];
    kuint8_t  D_ITARGETSR[512];                     /*!< Offset: 0x1800 - 0x9FC (R/W) Interrupt Targets Registers */
    kuint32_t RESERVED10[128];
    kuint32_t D_ICFGR[32];                          /*!< Offset: 0x1C00 - 0xC7C (R/W) Interrupt configuration registers */
    kuint32_t RESERVED11[32];
    kuint32_t D_PPISR;                              /*!< Offset: 0x1D00 (R/ ) Private Peripheral Interrupt Status Register */
    kuint32_t D_SPISR[15];                          /*!< Offset: 0x1D04 - 0xD3C (R/ ) Shared Peripheral Interrupt Status Registers */
    kuint32_t RESERVED12[112];
    kuint32_t D_SGIR;                               /*!< Offset: 0x1F00 ( /W) Software Generated Interrupt Register */
    kuint32_t RESERVED13[3];
    kuint8_t  D_CPENDSGIR[16];                      /*!< Offset: 0x1F10 - 0xF1C (R/W) SGI Clear-Pending Registers */
    kuint8_t  D_SPENDSGIR[16];                      /*!< Offset: 0x1F20 - 0xF2C (R/W) SGI Set-Pending Registers */
    kuint32_t RESERVED14[40];
    kuint32_t D_PIDR4;                              /*!< Offset: 0x1FD0 (R/ ) Peripheral ID4 Register */
    kuint32_t D_PIDR5;                              /*!< Offset: 0x1FD4 (R/ ) Peripheral ID5 Register */
    kuint32_t D_PIDR6;                              /*!< Offset: 0x1FD8 (R/ ) Peripheral ID6 Register */
    kuint32_t D_PIDR7;                              /*!< Offset: 0x1FDC (R/ ) Peripheral ID7 Register */
    kuint32_t D_PIDR0;                              /*!< Offset: 0x1FE0 (R/ ) Peripheral ID0 Register */
    kuint32_t D_PIDR1;                              /*!< Offset: 0x1FE4 (R/ ) Peripheral ID1 Register */
    kuint32_t D_PIDR2;                              /*!< Offset: 0x1FE8 (R/ ) Peripheral ID2 Register */
    kuint32_t D_PIDR3;                              /*!< Offset: 0x1FEC (R/ ) Peripheral ID3 Register */
    kuint32_t D_CIDR0;                              /*!< Offset: 0x1FF0 (R/ ) Component ID0 Register */
    kuint32_t D_CIDR1;                              /*!< Offset: 0x1FF4 (R/ ) Component ID1 Register */
    kuint32_t D_CIDR2;                              /*!< Offset: 0x1FF8 (R/ ) Component ID2 Register */
    kuint32_t D_CIDR3;                              /*!< Offset: 0x1FFC (R/ ) Component ID3 Register */
};
```

使能一个中断：
```c
struct gic_dist *sptr_dist = get_gic_distributor();
*((volatile kuint32_t *)(&sptr_dist->D_ISENABLER[0]) + (hwirq / 32)) |= (1 << (hwirq % 32));
```

关闭一个中断：
```c
struct gic_dist *sptr_dist = get_gic_distributor();
*((volatile kuint32_t *)(&sptr_dist->D_ICENABLER[0]) + (hwirq / 32)) |= (1 << (hwirq % 32));
```

##### 4.2. Cpu Interface
cpu接口用于将Distributor发送的中断信息，通过IRQ、FIQ管脚传输给CPU核心。寄存器使用GICC_作为前缀，每个Core均有一个cpu interface。主要以下几个作用：
- a）启用向处理器发出中断请求的信号；
- b）中断认可（读C_IAR寄存器）；
- c）中断完成应答。中断一旦被应答，分发器就会把该中断的状态从pending状态修改成active或者pending and active（电平中断一般是pending and active，用于信号保持）；
- d）设置中断优先级屏蔽；
- e）定义中断抢占策略；
- f）决定当前处于pending状态最高优先级中断。

寄存器包括：
```shell
C_IAR           # Interrupt Acknowledge, 隶属于group0的只读寄存器, 存储当前pending的最高优先级中断号, 访问后可对中断进行认可
C_AIAR          # 隶属于group1的只读寄存器, 访问后认可group1中断
C_EOIR          # End of Interrupt, 隶属于group0的只写寄存器, 中断处理完成后需要将当前中断号写入该寄存器, 将使当前中断优先级降低(常用于中断上半部和下半部配合)
C_AEOIR         # 隶属于group1的只写寄存器, 效果同C_EOIR
C_DIR           # Deacticve, 使中断无效, 中断状态从active变成inactive. 控制寄存器C_CTLR的EOImode位, 可决定是否将中断分为"优先级下降"和"deactive"两步
```

用一个结构体表示：
```c
typedef unsigned char   kuint8_t;
typedef unsigned int    kuint32_t;

struct gic_cpu
{
    /*!< cpu interface */
    kuint32_t C_CTLR;                               /*!< Offset: 0x2000 (R/W) CPU Interface Control Register */
    kuint32_t C_PMR;                                /*!< Offset: 0x2004 (R/W) Interrupt Priority Mask Register */
    kuint32_t C_BPR;                                /*!< Offset: 0x2008 (R/W) Binary Point Register */
    kuint32_t C_IAR;                                /*!< Offset: 0x200C (R/ ) Interrupt Acknowledge Register */
    kuint32_t C_EOIR;                               /*!< Offset: 0x2010 ( /W) End Of Interrupt Register */
    kuint32_t C_RPR;                                /*!< Offset: 0x2014 (R/ ) Running Priority Register */
    kuint32_t C_HPPIR;                              /*!< Offset: 0x2018 (R/ ) Highest Priority Pending Interrupt Register */
    kuint32_t C_ABPR;                               /*!< Offset: 0x201C (R/W) Aliased Binary Point Register */
    kuint32_t C_AIAR;                               /*!< Offset: 0x2020 (R/ ) Aliased Interrupt Acknowledge Register */
    kuint32_t C_AEOIR;                              /*!< Offset: 0x2024 ( /W) Aliased End Of Interrupt Register */
    kuint32_t C_AHPPIR;                             /*!< Offset: 0x2028 (R/ ) Aliased Highest Priority Pending Interrupt Register */
    kuint32_t RESERVED15[41];
    kuint32_t C_APR0;                               /*!< Offset: 0x20D0 (R/W) Active Priority Register */
    kuint32_t RESERVED16[3];
    kuint32_t C_NSAPR0;                             /*!< Offset: 0x20E0 (R/W) Non-secure Active Priority Register */
    kuint32_t RESERVED17[6];
    kuint32_t C_IIDR;                               /*!< Offset: 0x20FC (R/ ) CPU Interface Identification Register */
    kuint32_t RESERVED18[960];
    kuint32_t C_DIR;                                /*!< Offset: 0x3000 ( /W) Deactivate Interrupt Register */
};
```

获取当前触发的中断号：
```c
struct gic_cpu *sptr_cpu = get_gic_interface();
kuint32_t hwirq = sptr_cpu->C_IAR & 0x1fffU;
```

结束本次中断：
```c
struct gic_cpu *sptr_cpu = get_gic_interface();
sptr_cpu->C_EOIR = hwirq;
```

#### 5. 定时器
    （敬请期待）

#### 6. 看门狗
    （敬请期待）

#### 7. PWM
    （敬请期待）

#### 8. UART
异步串行通信接口（UART）只需要两根线便能完成通信，一根是TX，用于发送数据；另一根是RX，用于接收数据。同一时刻，两根线可以同时工作，收发一起进行，故属于全双工通信。
由于传输数据只能单线，一个字节的数据需要按位逐个传送，故属于串行通信；又由于没有时钟线，收发双方无法约定哪一个时刻读写数据，故属于异步通信。异步传输需要依靠波特率来识别数据，即每秒传输的码元个数。由于串行通信每次只能传1bit，无法多个bit组合，故1bit数据即1码元。

一帧UART数据包括：
```
起始位(1bit) + 数据段(8bit) + 奇偶校验位(1bit; 可选, 无校验时占0bit) + 停止位(1bit)
```

常采用无奇偶校验的方式，故数据帧长度 = 1 + 8 + 1 = 10bit。
当设置波特率9600baud/s时，每秒可传输：9600码元 = 9600bit = （9600 / 10）帧 = 960帧；反过来推导每个bit所需的传输时间：1/9600 = 0.0001042s = 0.104ms = 104us，一帧数据需要的时间为104（us/bit） * 10（bit） = 1.04ms。
或者根据每帧数据传输时间推导波特率：1/（1.04ms/10bit） = 9600bit/s。

UART一般低位先发，时序为：
```
起始位 ---> LSB ---> MSB ---> 奇偶校验 ---> 停止位
```

起始位：下降沿（低电平）表示起始位，故空闲时数据线应在高电平；
停止位：上升沿（高电平）表示停止位，回到空闲状态；
奇偶校验：并不是检查校验的意思，而是自动地设置该值，使得（数据段所有1的数量 + 校验位1的数量）满足奇数或偶数。举个例子：
```
配置设为奇校验: 
    若数据段为0x10110011, 则1的数量为5, 则校验位将自动设为0, 使得最终1的数量仍为5, 满足奇数的要求; 
    若数据段为0x10110111, 则1的数量为6, 则校验位将自动设为1, 使得最终1的数量变为7, 满足奇数的要求;

配置设为偶校验: 
    若数据段为0x10110011, 则1的数量为5, 则校验位将自动设为1, 使得最终1的数量变为6, 满足偶数的要求; 
    若数据段为0x10110111, 则1的数量为6, 则校验位将自动设为0, 使得最终1的数量仍为6, 满足偶数的要求
```

目前UART在电气硬件上有几种表现形式，一种是以TTL为代表的电平信号，另一种则是RS485为代表的差分信号。
| 电气方式 | 逻辑0      | 逻辑1     |
| ------- | ---------- | --------- |
| TTL     | 输入低电平 <= 0.8V，输出低电平 <= 0.4V，典型值0.2V | 输入高电平 >= 2V, 输出高电平 >= 2.4V, 典型值3.4V |
| RS232   | +3V ~ +15V, 即正向幅值 | -3V ~ -15V, 及反向幅值 |
| RS485   | 电压差值位于-2V ~ -6V | 电压差值位于+2V ~ +6V |
| CAN     | 显性电平, +2V | 隐性电平, 0V |

#### 9. I2C
##### 9.1. 协议
I2C与UART一样，只有两根线，但与UART不同，I2C并非两根线都是数据线，而是一根数据线（SDA）和一根时钟线（SCL）。故I2C是半双工通信，同一时刻只能发或者收，不能同时进行。之前UART没有时钟线，需要波特率来识别数据，因而被称为异步串行通信；I2C不需要波特率，数据直接通过时钟信号来识别，只需要发送方和接收方时钟信号保持一致，就能按照时序收发数据，因而被称为同步串行通信。不论是UART还是I2C，都是串行通信接口，即只能按位传输数据，如果一帧数据恰好1个字节，则需要传8次才能传完。
I2C和RS485一样，可以挂接多个设备（理论上最大可支持127个），每个设备都需要拥有一个独一无二的器件地址，I2C控制器可以根据不同器件地址来识别对方。
I2C有多种传输速率，如下：
| 模式   | 速度 |
| ------ | ---- |
| 标准模式 | 100Kbps |
| 快速模式 | 400Kbps |
| 高速模式 | 3.4Mbps |
| 超高速模式 | 5Mbps |

UART通过波特率、起始位、停止位实现收发的“同步”，而I2C由时钟线实现同步，既然是时钟线，自然要讲究一定的“时序”。
SDA和SCL由于开漏输出的关系，只能产生低电平；故每条线上还需外置上拉电阻，使二者空闲时均为高电平。故：
```
空闲状态：SCL高电平、SDA高电平；
开始信号：当SCL处于高电平时，SDA变为低电平（下降沿）；
结束信号：当SCL处于高电平时，SDA变为高电平（上升沿）；
数据采集：由于SCL高电平时，SDA变化表示开始和结束，故数据采集只能在SCL低电平时进行。即SCL处于低电平时，SDA变化（高电平为1，低电平为0）表示数据，每个SCL的上升沿确认数据（当SCL上升沿时，SDA如果是高电平，即逻辑1；否则为逻辑0）；
数据应答：发送数据（8位）后，数据线控制权交给接收方，由接收方返回0（ACK，接收数据成功）或1（NACK，不成功）。
```

时序如下：
```
数据发送:
    1, 发送开始信号: 将SCL拉高, 再将SDA拉低;
    2, 发送从设备的设备地址. 地址为高7位, 第0位表示读写: 0为写, 1为读; 此处应置0, 以发送数据: (地址 << 7) | 0x00;
    3, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    4, 发送要操作的从设备寄存器地址;
    5, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    6, 发送数据;
    7, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    8, 若还需发送数据, 重复4 ~ 7的步骤即可;
    9, 发送结束信号: 将SCL拉高, 再将SDA拉高

数据接收:
    1, 发送开始信号: 将SCL拉高, 再将SDA拉低;
    2, 发送从设备的设备地址. 地址为高7位, 第0位表示读写: 0为写, 1为读; 此处应置0, 以发送数据: (地址 << 7) | 0x00;
    3, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    4, 发送要操作的从设备寄存器地址;
    5, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    6, 发送从设备的设备地址, 以读取数据: (地址 << 7) | 0x01;
    7, 等待从设备应答, 若接收到低电平(逻辑0), 表示发送成功;
    8, 接收数据;
    9, 应答位写0(低电平), 表示接收成功;
    10, 若还需接收数据, 重复4 ~ 9的步骤即可;
    11, 发送结束信号: 将SCL拉高, 再将SDA拉高
```

不管是收还是发，首先都应在发送开始信号后，指定要操作的i2c设备（发送设备地址），因为接下来还得明确要操作哪一个寄存器，需要给设备发（写）数据（寄存器地址），等设备响应后才能进行读写流程。如果是写，上一个步骤已经发了写数据的指令，那么这次直接写数据就好了；但如果是读，需要再发一次设备地址（最低位是读写控制位），将传输方向改到读数据，然后才能正常读取。写数据是传给设备的，需要设备提供响应：是否收到；读数据是传给主机自己的，需要主机自己响应：是否收到。
简单总结：
```
写:
    起始信号 ---> [发送"设备地址 + 读写位(0)" ---> 接收应答位] ---> [发送"寄存器地址(命令)" ---> 接收应答位] ---> [发送数据 ---> 接收应答位] ---> 结束信号

读:
    起始信号 ---> [发送"设备地址 + 读写位(0)" ---> 接收应答位] ---> [发送"寄存器地址(命令)" ---> 接收应答位] ---> [重新发送"设备地址 + 读写位(1)" ---> 接收应答位] ---> [接收数据 ---> 发送应答位] ---> 结束信号
```

##### 9.2. I2C设备
###### 9.2.1. EEPROM
最经典的莫过于EEPROM，比如AT24C02。
AT24C02，表示大小为2Kbits =（2 * 1024）/ 8（bits）= 256Bytes；而AT24C04表示大小为4Kbits，其它型号同理。
EEPROM完全按照I2C时序，比如写数据：
```
起始信号 ---> 发送"设备地址 + 读写位" ---> 接收应答位 ---> 发送EEPROM存储地址 ---> 接收应答位 ---> 发送数据 ---> 接收应答位 ---> 结束信号
```

存储地址：256Bytes转化16进制为0x100，故存储地址范围为0x00 ~ 0xFF。

#### 10. SPI
##### 10.1. 协议
UART是两根数据线（TX、RX），I2C是一根数据线（SDA）和一根时钟线（SCL），SPI升级加码，不但有一根时钟线，还有两根数据线，以及一根片选线。故SPI不仅是同步串行通信接口，也是全双工通信。
下面介绍这4根线：
| 接口  | 术语简写  |
| ----- | -------- |
| 片选  | CS / NSS |
| 时钟线 | SCK |
| 主机发送、从机接收 | MOSI |
| 主机接收、从机发送 | MISO |

SPI设备没有器件地址，不需要像I2C一样挨个询问地址；挂接在SPI主机上的各个设备由片选CS来选择，一般CS电平拉低（低电平有效）时，表示该SPI设备接入主机；否则等待。SPI也不需要上拉电阻来保持空闲状态处于什么电平，而是由CPU的SPI寄存器（CKP和CKE）控制。
- CKP：Clock polarity，时钟极性寄存器，即电平的幅值。也可简写为CPOL；为0表示低电平，为1表示高电平；
- CKE：Clock phase，时钟相位寄存器，即时间刻度。也可简写为CPHA；为0表示第一个边沿，为1表示第二个边沿。

假设CKP = x，CKE = y，那二者的配合关系可以表示为：
```
SCK空闲时为x电平(x为0就是低电平, 为1就是高电平), 在第y个边沿采样数据(y为0就是第1个边沿, 为1就是第2个边沿)
```

两两有4种组合：
|         | CKP = 0 | CKP = 1 |
| ------- | ------- | ------- |
| CKE = 0 | 空闲时SCK为低电平, 并在SCK的第一个跳变沿时采样数据; 第一个跳变沿即低电平变高电平的时刻, 即SCK的上升沿 | 空闲时SCK为高电平, 并在SCK的第一个跳变沿时采样数据; 第一个跳变沿即高电平变低电平的时刻, 即SCK的下降沿 |
| CKE = 1 | 空闲时SCK为低电平, 并在SCK的第二个跳变沿时采样数据; 第二个跳变沿即高电平变低电平的时刻, 即SCK的下降沿 | 空闲时SCK为高电平, 并在SCK的第二个跳变沿时采样数据; 第二个跳变沿即低电平变高电平的时刻, 即SCK的上升沿 |

数据是高位先发还是低位先发，一般可以由SPI寄存器设置，不强制固定。

##### 10.2. QSPI
Q是4倍的意思，相比SPI，数据线一共4根。

##### 10.3. SPI设备
###### 10.3.1. Flash
W25Q256为Nor（或非门） Flash，读写数据时最小单位为字节，读数据时可以连续读取，但写数据时一次最多写一页，不能跨页写入；擦除数据最小单位为扇区，可以选择擦除一个扇区，或者半个块，一个块，整个芯片。
但如果是Nand（与非门）Flash，读写数据时最小单位为块或扇区。
W25Q256，表示大小为256Mbits = 256 / 8 = 32Mbytes，其它型号计算同理。可做如下划分：

| 页块 | 描述 |
| ---- | ---- |
| 字节 | 总大小32MBytes = 33554432Bytes, 转化16进制为0x2000000, 故FLASH存储地址为0x0000000 ~ 0x1FFFFFF, 32位(4字节)寻址 |
| 页   | 每个页为256Bytes, 故总的页数为(32MB / 256Bytes) = 137072页 |
| 扇区 | 每16页为一个扇区, 即每个扇区大小为4KB, 故总的扇区数为(32MB / 4KB) = 8192个 |
| 块 | 每16个扇区为一个块, 即每个块大小为64KB, 故总的块数为(32MB / 64KB) = 512个 |

计算某扇区的地址：已知是Block3（第4个块）的Sector2（第3个扇区），则起始地址 = （3 * 64KB） + （2 * 4KB）= 204800 = 0x32000。
需要注意的是，FLASH只能写0，不能写1，故写数据前应先进行擦除操作。
下面是W25Q256的一些重要指令，简单看一下就行：
```
进入4字节模式: B4h, 默认3字节, 但W25Q256存储地址最大0x1FFFFFF, 需4个字节方能表示
退出4字节模式: E9h
扇区擦除(Erase Sector): 20h, 在发送指令后还需连续传入4个字节, 用来指定擦除的地址
页编程(Page Program): 02h, 在一页上写数据
读数据(Read Data): 03h
读寄存器状态(Read Status Register): 05h
写使能(Write Enable): 06h
整个芯片擦除(Chip Erase): C7h, 或者60h
读取芯片ID(JEDEC ID): 9Fh, 生产厂商 + 存储类型 + 容量
其它可查阅芯片手册...
```

#### 11. ADC & DAC
    （敬请期待）

#### 12. DMA
    （敬请期待）

#### 13. LCD
液晶（LCD）介于固体与液体之间，常态时为液体，分子排列却如固体，若配合偏振光片和彩色滤光片，并外加电场，则可通过改变液晶电压的大小来改变颜色透光量，得出红、绿、蓝三种颜色，那么分别混合三种颜色，可得到不同的色彩。
液晶有几种规格方面的术语：
```
dpi:                点每英寸
lpi:                线每英寸
ppi:                像素每英寸
ppd:                像素每度
```

##### 13.1. 时序
显示屏通用参数：
```shell
PCLK                # Pixel Clock, 像素时钟, 下降沿采样
P_DATA              # 像素数据
ENABEL              # V_DEN, 数据使能信号, 高电平有效
HSYNC               # Horizontal Sync, 水平同步信号, 当产生此信号(脉冲)时表示开始显示新的一行, 低电平有效
VSYNC               # Vertical Sync, 垂直同步信号, 当产生此信号(脉冲)时表示要显示一屏图像, 低电平有效
HSPW                # Horizontal Sync Pulse Width, 水平同步信号脉宽
VSPW                # Vertical Sync Pulse Width, 垂直同步信号脉宽
HFP                 # Horizontal front porch timing, 水平前沿, ENABLE下降沿与HSYNC上升沿的时间间隔, 位于HSYNC左侧, 故称前沿, 即产生水平信号前的延时时间, 一般用CLK表示单位, 即多少个PCLK时钟
HBP                 # Horizontal back porch timing, 水平后沿, ENABLE上升沿与HSYNC下降沿的时间间隔, 位于HSYNC右侧, 故称后沿, 即产生水平信号后的延时时间, 一般用CLK表示单位, 即多少个PCLK时钟
VFP                 # Vertical front porch timing, 垂直前沿, ENABLE下降沿与VSYNC上升沿的时间间隔, 即产生垂直信号前的延时时间, 一般用行表示单位, 即多少个HSYNC周期
VBP                 # Vertical back porch timing, 垂直后沿, ENABLE上升沿与VSYNC下降沿的时间间隔, 即产生垂直信号后的延时时间, 一般用行表示单位, 即多少个HSYNC周期
```

随便看个例子：
```c
clock-frequency = <33201000>;   /* 时钟频率PCLK: 33201000Hz */
hactive = <800>;                /* 水平分辨率: 800个像素点 */
vactive = <480>;                /* 垂直分辨率: 480个像素点 */

hfront-porch = <210>;           /* 水平前沿HFP: 210个clk */
hback-porch = <1>;              /* 水平后沿HBP: 1个clk */
hsync-len = <43>;               /* 水平同步信号脉宽HSPW: 43个clk */
vback-porch = <1>;              /* 垂直后沿VBP: 1行 */
vfront-porch = <22>;            /* 垂直前沿VFP: 22行 */
vsync-len = <22>;               /* 垂直同步信号脉宽VSPW: 22行, 即包含22个HSYNC */

hsync-active = <0>;             /* 水平同步HSYNC极性: 0, 低电平有效 */
vsync-active = <0>;             /* 垂直同步VSYNC极性: 0, 低电平有效 */
de-active = <1>;                /* 数据线ENABLE极性: 1, 高电平有效 */

pixelclk-active = <0>;          /* 时钟线PCLK极性: 0, 低电平有效 ===> 下降沿采样; 也可以设为1, 上升沿采样 */
```

时序如下：
```
a) LCD工作时, PCLK不断产生时钟脉冲, 当产生VSYNC脉冲时, 表示要显示一帧数据; 随即VSYNC置低电平, 等待HSYNC和ENABLE信号;
b) 当产生HSYNC脉冲时, 表示要显示一行数据; 随即HSYNC置低电平(HSYNC的脉宽一般比VSYNC短), 等待ENABLE信号;
c) 经过一段时间(水平后沿HBP)后, ENABLE置1, 此时P_DATA的数据才会被认为有效; 在ENABLE的脉宽范围内, 每过一个PCLK时钟下降沿, 采集一次数据; 直到一行数据显示完成;
d) ENABLE置0后, 经过一段时间(水平前沿HFP), HSYNC再次产生脉冲, 重复b ~ d的工作;
e) 当各行数据显示完毕, 一帧图像完成; ENABLE置0后, 经过一段时间(垂直前沿VFP)后, VSYNC再次产生脉冲, 准备下一帧图像的显示, 重复a ~ e的工作.

    水平方向:
         HSPW   HBP                       行[有效]数据显示                      HFP
        |<--->|<------>|<------------------------------------------------->|<------>|
        |-----|--------|---------------------------------------------------|--------|
        |     |        |                                                   |        |
    HSYNC=1 HSYNC=0 ENABLE=1                                           ENABLE=0   HSYNC=1

    垂直方向:
         VSPW    VBP               水平方向各行[有效]数据显示                     VFP
        |<--->|<------>|<----------........................--------------->|<------>|
        |-----|--------|---------------------------------------------------|--------|
        |     |        |                                                   |        |
    VSYNC=1 VSYNC=0 ENABLE=1                                           ENABLE=0   VSYNC=1      

    在[VSPW + VBP]之间可能会包含多个HSYNC, 由于每个HSYNC信号显示一行数据(不过此时ENABLE = 0, 数据无效), 故相当于表示: VBP为跳过的行数; VFP同理
```

##### 13.2. 帧率与显存
LCD的屏幕上分布着许多像素点，每一个像素点都是一个显示单位，亦即三原色混合成像最小的点。在2.8寸和3.2寸的显示屏上，像素点的排列均是320×240，即屏幕上共分布着的像素点个数为76800个。每个像素点在LCD中均是数据，而在LCD内部，常使用显存以将像素点数据进行缓存，方便显示器进行数据的提取。
每个PCLK时钟脉冲到来后显示一个像素点，假设LCD分辨率为HOZVAL * LINE，那显示一行有效数据需要的时间为HOZVAL个PCLK，加上水平同步前肩HFP，后肩HBP，水平同步脉宽HSPW，每行共需使用：（HSPW + HBP + HOZVAL + HFP）个PCLK；算上垂直方向，显示一帧图像需要花费的时间为（行数 * 每行的时钟数）：（VSPW + VBP + LINE + VFP）* （HSPW + HBP + HOZVAL + HFP）个PCLK。
还是前面那个例子（时钟频率 = 33201000Hz），已知LCD刷新率为60Hz（即每秒钟可刷新60帧图像）：
```
LCD显示1帧图像所需时钟数 ===>
= (VSPW + VBP + LINE + VFP) * (HSPW + HBP + HOZVAL + HFP) 
= (22 + 1 + 480 + 22) * (43 + 1 + 800 + 210) 
= 553350个PCLK

每帧图像需要的时间为: (1 / 60)s
===> PCLK的宽度 = ((1 / 60) / 553350)s = (1 / (60 * 553350))s
===> PCLK的频率 = 1 / (1 / (60 * 553350)) = 60 * 553350 = 33201000Hz

故LCD每个像素点时钟 ===>
= PCLK的频率 
= 553350 * 60Hz 
= (VSPW + VBP + LINE + VFP) * (HSPW + HBP + HOZVAL + HFP) * 刷新率 
= 33201000Hz
```

介绍完帧率，再来分析显存。 一块LCD所需的显存大小 = 水平分辨率（水平方向的像素点个数)）* 垂直分辨率（垂直方向的像素点个数）* 每个像素点所需的字节数= HOZVAL * LINE * BPP（Bytes-Per-Pixel）。
比如分辨率为1024 * 600，采用ARGB888格式（透明度 + R + G + B，每个像素点32位，即4字节），则显存 = 1024 * 600 * 4 = 2457600Bytes = 2.46MBytes。
一般将LCD寄存器CUR_BUF赋值为DDR的某个地址，即可将其作为显存；又或者定义一个全局数组，将数组地址传入LCD寄存器；又或者从堆中申请一块内存……。
