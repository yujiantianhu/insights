<h1 align="center">第22章 USB</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 硬件信号](#1-硬件信号)
- [2. 描述符](#2-描述符)
  - [2.1. 设备、配置、接口与端点](#21-设备配置接口与端点)
  - [2.2. HID](#22-hid)
- [3. 数据帧](#3-数据帧)
- [4. 枚举](#4-枚举)
- [5. Linux USB设备](#5-linux-usb设备)
  - [5.1. usb\_device与usb\_interface](#51-usb_device与usb_interface)
  - [5.2. usb\_driver](#52-usb_driver)
  - [5.3. usb\_hcd](#53-usb_hcd)
  - [5.4. hub](#54-hub)
  - [5.5. urb](#55-urb)

-----------------------------------------------------------------------------
#### 1. 硬件信号
USB共有4根线，从左到右依次为Vbus（+5V，Red Line）、D-（White Line）、D+（Green Line）、GND（Black Line）。
对于低速USB（LS），设备D-端上拉1.5K，主机D+、D-均下拉接地；LS设备接入时，主机D-被设备D-强制拉高。
对于高速（HS）和全速USB（FS），设备D+端上拉1.5K，主机D+、D-下拉接地，HS/FS设备接入时，主机D+被设备D+强制拉高。
检测D+或D-是否被拉高，即可分辨USB设备类型（LS or HS/FS），但也因此分辨不出是HS还是FS。故D+若被拉高，主机会先将其识别为FS设备，之后通过“Chirp序列”的总线握手机制来分辨FS和HS设备。
当主机检测到D+或D-电平拉高并保持了一段时间，就认为存在设备连接，主机必须在合适的时间对总线状态进行采样判断设备的速度（LS or HS/FS）。即：

```
对于LS USB:
    差分信号0: D+ == 0 && D- == 1, that is, D+ < 0.3V && D- > 2.8V
    差分信号1: D+ == 1 && D- == 0, that is, D+ > 2.8V && D- < 0.3V
    SE0: D+ == 0 && D- == 0, that is, D+ < 0.3V && D- < 0.3V
    J态: 差分信号0
    K态: 差分信号1
    空闲状态: J态

对于FS USB:
    差分信号0: D+ == 0 && D- == 1, that is, D+ < 0.3V && D- > 2.8V
    差分信号1: D+ == 1 && D- == 0, that is, D+ > 2.8V && D- < 0.3V
    SE0: D+ == 0 && D- == 0, that is, D+ < 0.3V && D- < 0.3V
    J态: 差分信号1
    K态: 差分信号0
    空闲状态: J态

对于HS USB:
    差分信号0: D+ == 0 && D- == 1, that is, (-0.01V < D+ < 0.01V) && ( 0.36V < D- > 0.44V)
    差分信号1: D+ == 1 && D- == 0, that is, ( 0.36V < D+ < 0.44V) && (-0.01V < D- > 0.01V)
    J态: 差分信号1
    K态: 差分信号0
    Chirp J态: ( 0.7V < D+ <  1.1V) && ( 0.7V < D- <  1.1V)
    Chirp K态: (-0.9V < D+ < -0.5V) && (-0.9V < D- < -0.5V)
    空闲状态: SE0 (D+ == 0 && D- == 0)
```

一般取D-为1而D+为0的状态为差分信号0，以D-为0而D+为1的状态为差分信号1。FS设备的差分信号0/1与LS设备相同，但J-K状态相反；实际上是由电平上拉决定的，谁上拉，谁就是J态，与其相反的即为K态。由于正常模式下，LS USB的D-是1.5K上拉，体现为高电平，而D+接地，故空闲状态为D- = 1且D+ = 0，即J态。SE0是一种悬空接地状态。
不过，HS模式下，D+会断开上拉，改为45欧姆电阻接地，故HS模式的空闲状态实际为SE0，而不是J态。
USB主机可以挂接最大127个USB设备，包括HUB在内；如果算上根集线器（root hub），即是最大128个USB设备。

-----------------------------------------------------------------------------
#### 2. 描述符
USB是一个接口，像我们之前看到的i2c，在对接具体设备时，需要知道设备的地址、设备中各个寄存器的地址、每个寄存器的含义和内容，才能依照i2c时序去读写设备。而作为usb设备（如u盘、usb摄像头等），也应能提供给主机这些信息。像我们之前看到的sd卡，它是mmc接口下的设备，拥有多个寄存器，支持多样的命令和参数访问方法，主机可以发送不同命令获取不同信息，或对其进行数据读写；如果将USB视为mmc接口，那USB设备也应与sd卡等量齐观。
USB也支持各种“命令”，不过需要在下一节“数据帧”中分析；本节主要聚焦“寄存器”，即sd卡中的CID、RCA等——说笑了，USB不使用寄存器，而是引入了描述符。

##### 2.1. 设备、配置、接口与端点
以Linux举例的话，在“include/linux/usb/ch9.h”中定义了4种基本描述符，分别为：

```
设备描述符: struct usb_device_descriptor
配置描述符: struct usb_config_descriptor
接口描述符: struct usb_interface_descriptor
端点描述符: struct usb_endpoint_descriptor
```

是的，它们可以表示为4个结构体：
- 1）设备描述符
```c
struct usb_device_descriptor {

    /*!< 本结构体大小 */
    uint8_t  bLength;
    /*!< 描述符类型: USB_DT_DEVICE */
    uint8_t  bDescriptorType;

    /*!<
     * usb版本号, 格式为0xJJMN(JJ-主要版本号; M: 次要版本号; N: 次要版本号).
     * 如USB3.11: 版本号 = 0x0311
     */
    uint16_t bcdUSB;

    /*!< 设备类 */
    uint8_t  bDeviceClass;
    /*!< 设备类子类 */
    uint8_t  bDeviceSubClass;
    /*!< 设备协议 */
    uint8_t  bDeviceProtocol;

    /*!< 端点0最大包大小(仅可为8/16/32/64其中之一) */
    uint8_t  bMaxPacketSize0;
    /*!< 厂家id, 由USB协议分配; 厂家需要向USB申请 */
    uint16_t idVendor;
    /*!< 产品id, 厂家自定义 */
    uint16_t idProduct;
    /*!< 设备出厂编号(版本号), 厂家自定义 */
    uint16_t bcdDevice;
    /*!< 设备厂商字符串索引. 为0表示无 */
    uint8_t  iManufacturer;
    /*!< 产品描述. 为0表示无 */
    uint8_t  iProduct;
    /*!< 设备序列号字符串索引. 为0表示无 */
    uint8_t  iSerialNumber;

    /*!< 配置的个数. 一般为1 */
    uint8_t  bNumConfigurations;

} __attribute__ ((packed));
```

一个USB设备对应一个设备描述符，描述设备的基本参数信息，如厂家编号、设备编号等，并记录配置描述符的个数。
其中，bLength成员表示设备描述符所占的字节数：
```c
/* sizeof(struct usb_device_descriptor) */
#define USB_DT_DEVICE_SIZE              18
```

bDescriptorType用于表征描述符的类型，以下为各种描述符：
```c
#define USB_DT_DEVICE                   0x01        /*!< 设备描述符 */
#define USB_DT_CONFIG                   0x02        /*!< 配置描述符 */
#define USB_DT_STRING                   0x03        /*!< 字符串描述符 */
#define USB_DT_INTERFACE                0x04        /*!< 接口描述符 */
#define USB_DT_ENDPOINT                 0x05        /*!< 端点描述符 */
#define USB_DT_DEVICE_QUALIFIER         0x06
#define USB_DT_OTHER_SPEED_CONFIG       0x07
#define USB_DT_INTERFACE_POWER          0x08

/* these are from a minor usb 2.0 revision (ECN) */
#define USB_DT_OTG                      0x09
#define USB_DT_DEBUG                    0x0a
#define USB_DT_INTERFACE_ASSOCIATION    0x0b

/* these are from the Wireless USB spec */
#define USB_DT_SECURITY                 0x0c
#define USB_DT_KEY                      0x0d
#define USB_DT_ENCRYPTION_TYPE          0x0e
#define USB_DT_BOS                      0x0f
#define USB_DT_DEVICE_CAPABILITY        0x10
#define USB_DT_WIRELESS_ENDPOINT_COMP   0x11
#define USB_DT_WIRE_ADAPTER             0x21
#define USB_DT_RPIPE                    0x22
#define USB_DT_CS_RADIO_CONTROL         0x23

/* From the T10 UAS specification */
#define USB_DT_PIPE_USAGE               0x24

/* From the USB 3.0 spec */
#define USB_DT_SS_ENDPOINT_COMP         0x30
```

bDeviceClass有如下取值，表示设备的种类：
```c
#define USB_CLASS_PER_INTERFACE         0           /* for DeviceClass */
#define USB_CLASS_AUDIO                 1           /* UAC */
#define USB_CLASS_COMM                  2
#define USB_CLASS_HID                   3           /* HID */
#define USB_CLASS_PHYSICAL              5
#define USB_CLASS_STILL_IMAGE           6
#define USB_CLASS_PRINTER               7
#define USB_CLASS_MASS_STORAGE          8
#define USB_CLASS_HUB                   9
#define USB_CLASS_CDC_DATA              0x0a
#define USB_CLASS_CSCID                 0x0b        /* chip+ smart card */
#define USB_CLASS_CONTENT_SEC           0x0d        /* content security */
#define USB_CLASS_VIDEO                 0x0e        /* UVC */
#define USB_CLASS_WIRELESS_CONTROLLER   0xe0
#define USB_CLASS_MISC                  0xef
#define USB_CLASS_APP_SPEC              0xfe
#define USB_CLASS_VENDOR_SPEC           0xff
```

bMaxPacketSize0表示端点0单次最大可传的字节数，即单包的大小。USB协议规定，端点0最低8字节，端点的最大传输大小和USB速度等级及传输类型有关。控制传输一般使用端点0，低速最大8字节，全速和高速最大传输64字节。
```c
#define USB_CTRL_HS_MAX_PACKET_SIZE     (64)        /* 控制传输, 高速设备 */
#define USB_CTRL_FS_MAX_PACKET_SIZE     (64)        /* 控制传输, 全速设备 */
#define USB_CTRL_LS_MAX_PACKET_SIZE     (8)         /* 控制传输, 低速设备 */
#define USB_BULK_HS_MAX_PACKET_SIZE     (512)
#define USB_BULK_FS_MAX_PACKET_SIZE     (64)
#define USB_INTR_HS_MAX_PACKET_SIZE     (1024)
#define USB_INTR_FS_MAX_PACKET_SIZE     (64)
#define USB_INTR_LS_MAX_PACKET_SIZE     (8)
#define USB_ISOC_HS_MAX_PACKET_SIZE     (1024)
#define USB_ISOC_FS_MAX_PACKET_SIZE     (1023)
```

- 2）配置描述符
```c
struct usb_config_descriptor {

    /*!< 本结构体大小: USB_DT_CONFIG_SIZE */
    uint8_t  bLength;
    /*!< 描述符类型: USB_DT_CONFIG */
    uint8_t  bDescriptorType;

    /*!< 该配置下, 信息的总长度 (配置描述符集合总长度) */
    uint16_t wTotalLength;
    /*!< 接口的个数 */
    uint8_t  bNumInterfaces;
    /*!< Set_Configuration命令所需的参数值, 用于表示当前是几个配置 */
    uint8_t  bConfigurationValue;
    /*!< 描述该配置的字符串的索引值. 0表示无字符串 */
    uint8_t  iConfiguration;
    /*!< 供电模式的选择 */
    uint8_t  bmAttributes;
    /*!< 设备从总线提取的最大电流, 单位: 2mA */
    uint8_t  bMaxPower;

} __attribute__ ((packed));
```

一个USB设备有多种配置，如供电方式、最大电流，主要是硬件的参数配置，并记录接口描述符的个数。bLength成员同样表示自己的长度：
```c
#define USB_DT_CONFIG_SIZE              9           /* 配置描述符长度 */
```

bmAttributes为供电模式，比如自供电、外部供电等。
```c
#define USB_CONFIG_ATT_ONE              (1 << 7)    /* must be set */
#define USB_CONFIG_ATT_SELFPOWER        (1 << 6)    /* self powered */
#define USB_CONFIG_ATT_WAKEUP           (1 << 5)    /* can wakeup */
#define USB_CONFIG_ATT_BATTERY          (1 << 4)    /* battery powered */
```

- 3）接口描述符
```c
struct usb_interface_descriptor {

    /*!< 本结构体大小 */
    uint8_t  bLength;
    /*!< 描述符类型: USB_DT_INTERFACE */
    uint8_t  bDescriptorType;

    /*!< 该接口的编号(从0开始) */
    uint8_t  bInterfaceNumber;
    /*!< 备用的接口描述符编号. 一般不用, 为0即可 */
    uint8_t  bAlternateSetting;
    /*!< 该接口使用的端点数，不包括端点0 */
    uint8_t  bNumEndpoints;

    /*!< 该接口使用的类 */
    uint8_t  bInterfaceClass;
    /*!< 该接口使用的子类 */
    uint8_t  bInterfaceSubClass;
    /*!< 该接口使用的协议 */
    uint8_t  bInterfaceProtocol;
    /*!< 描述该接口的字符串索引值. 0表示无 */
    uint8_t  iInterface;

} __attribute__ ((packed));
```

一个接口表示一个功能，如某个USB设备可以输出音乐，也可以播放视频，两个功能两个接口；对于HID设备而言，设备描述符不填写CLASS、SUBCLASS和PROTOCOL，而是在接口描述符填写（对应bInterfaceClass、bInterfaceSubClass和bInterfaceProtocol）。
一个接口包含多个端点，由成员变量bNumEndpoints来记录。

- 4）端点描述符
```c
struct usb_endpoint_descriptor {

    /*!< 端点描述符字节大小(USB_DT_ENDPOINT_SIZE) */
    uint8_t  bLength;
    /*!< 描述符类型编号: USB_DT_ENDPOINT */
    uint8_t  bDescriptorType;

    /*!< 端点地址及输入输出属性 */
    uint8_t  bEndpointAddress;
    /*!< 属性, 包含端点的传输类型: 控制, 中断, 批量, 同步 */
    uint8_t  bmAttributes;
    /*!< 端点收/发的最大包大小 */
    uint16_t wMaxPacketSize;
    /*!< 主机查询端点的时间间隔 */
    uint8_t  bInterval;

    /*!<
     * These two are only in audio endpoints,
     * use USB_DT_ENDPOINT_SIZE * _SIZE in bLength, instead of sizeof
     */
    uint8_t  bRefresh;
    uint8_t  bSynchAddress;

} __attribute__ ((packed));
```

端点可以体现数据的传输方向、传输方式、数据包的大小。从这些信息，明显端点就是传输过程中的重要角色，换句话说，USB协议就是两个端点之间的数据传递。
bLength依然用于表示自身长度，不过，可以选择是否抛弃最后两个成员（bRefresh和bSynchAddress），由此得到7和9两种长度：
```c
#define USB_DT_ENDPOINT_SIZE            7
#define USB_DT_ENDPOINT_AUDIO_SIZE      9       /* Audio extension */
```

bEndpointAddress表示端点的地址。每一个端点都有一个编号，也叫地址，范围为0 ~ 15。bEndpointAddress各字段意义为：
```
传输方向 (0: output; 1: input) (不包括控制端点) + 保留 (默认0)  + 端点编号 (0 ~ 15)
        bit7                                    bit[6:4]        bit[3:0]
```

即：
```c
#define USB_ENDPOINT_NUMBER_MASK        0x0f    /* 掩码, 端点编号 */
#define USB_ENDPOINT_DIR_MASK           0x80    /* 掩码, 传输方向 */
#define USB_DIR_OUT                     0       /* to device */
#define USB_DIR_IN                      0x80    /* to host */
```

至于bmAttributes，用来表示传输方式。USB有4种传输方式，分别为：

| 传输方式 | 作用及优缺点 |
| ------- | ----------- |
| 控制传输 | USB初始化时使用, 用于传输命令 |
| 同步传输 | 实时性较高, 但数据易丢帧; 视频流常用 |
| 批量传输 | 大数据交互, 不允许丢帧; U盘常用 |
| 中断传输 | 本质是等间隔轮询, 类似定时查询; 数据量小, 鼠标和键盘常用 |

对应的宏定义为：
```c
#define USB_ENDPOINT_XFERTYPE_MASK      0x03

#define USB_ENDPOINT_XFER_CONTROL       0       /* 控制传输 */
#define USB_ENDPOINT_XFER_ISOC          1       /* 同步传输 */
#define USB_ENDPOINT_XFER_BULK          2       /* 批量传输 */
#define USB_ENDPOINT_XFER_INT           3       /* 中断传输 */      

#define USB_ENDPOINT_MAX_ADJUSTABLE     0x80
```

##### 2.2. HID
    （敬请期待）

-----------------------------------------------------------------------------
#### 3. 数据帧
USB使用“反向不归零编码 + 位填充”的方式来表示每一位数据，之前提到的差分信号0和信号1并不能真正表示0和1，即USB并非单纯依靠差分电压来传送数据。所谓反向不归零，即：
```
逻辑 0: D+ and D- 电位翻转, 即: J state to K state, or K state to J state
逻辑 1: D+ and D- 电位不变, 即, J state to J state, or K state to K state
```

至于位填充，是指每当出现7次连续的1，将在第6个1后面插入1个0，接收方会自动移除这个多出来的0。
一条数据帧包括如下字段（并不是都要有这些字段，不同类型的帧，字段也会有所删减）：
```
SOP  +  SYNC  + PID + 地址 + 帧号 + 数据 + CRC  + EOP
 |        |      |     |      |      |     |      |
 |        |      |-------------------------|      |
起始     同步               数据包                结束
```

下面逐个字段描述它的功用。
```
字段                                意义
----------------------------------------------------------------------------------------------------
SOP             包起始, D+和D-从空闲状态变为相反状态 (J态 ---> K态)
SYNC            对于FS/LS设备, SYNC为0x01; 对于HS设备, SYNC取Chirp序列 0b00000001 (即: K-J-K-J-K-J-K-K)
PID             由两部分组成: 类型字段(bit[3:0])和检查字段(bit[7:4]), 且后者为前者的补码
Address         地址 = 端点地址 (bit[10:7]) + 设备地址 (bit[6:0])
Frame Number    帧号, 表示第几帧; 占11bits，最大可为0x7fff (4095)
Data            支持最大1024字节, LSB先行 
CRC             占5bits, 其中:
                    Token CRC = (x ^ 5) + (x ^ 2) + 1
                    Data  CRC = (x ^ 16) + (x ^ 15) + (x ^ 2) + 1
EOP             包结束, D+和D-返回到逻辑低电平 (SE0), 然后回到J态 (空闲态)
```

根据数据帧的用途，划分为4种类型：起始包、令牌包、数据包和握手包。各个包不一定同时具有字段PID、Address、帧号和数据Data，它们的结构如下：
```
1) SOF:         SOP + SYNC + PID + Frame_Number + CRC + EOP;        /* 起始包 */
2) Token:       SOP + SYNC + PID + Address + CRC + EOP;             /* 令牌包 */
3) Data:        SOP + SYNC + PID + Data + CRC + EOP;                /* 数据包 */
4) HandShake:   SOP + SYNC + PID + EOP                              /* 握手包 */
```

每个包都有PID，这是因为PID可以表示帧的类型，以此来区分数据帧是哪一种类型。PID共占8位，高4位为低4位取反，故实际有效位为低4位，最大可表示16种数据帧的类型，它们是：
```
    数据包类型     值 (PID低4位)        作用
-----------------------------------------------------------------------------------------
Super packet        0x00        保留
(bit[1:0] = 0b00)   0x04        Ping test (for Token Packet)
                    0x08        Split transaction (for Token Packet)
                    0x0c        Precursor (for Token Packet)
                    0x0c        Error (for HandShake Packet)

-----------------------------------------------------------------------------------------
Token packet        0x01        Out, 将要发数据
(bit[1:0] = 0b01)   0x09        In, 将要接收数据
                    0x05        Sof, 帧起始
                    0x0d        Setup, 控制传输将要开始

-----------------------------------------------------------------------------------------
Handshake packet    0x02        Ackonwledge(ACK), 传输wanc
(bit[1:0] = 0b10)   0x0a        Not Ackonwledge(NAK): 数据未准备好收/发
                    0x06        Not ready(NYET/ERR): just for HS device, not ready or error
                    0x0e        Stall/Suspend: can not transfer

-----------------------------------------------------------------------------------------
Data packet         0x03        Data0
(bit[1:0] = 0b11)   0x0b        Data1
                    0x07        Data2
                    0x0f        MData
```

假设现在是Setup令牌包，PID = 0x0d；由于高4位为低4位取反，即高4位 = 0x2，拼接后得到PID = 0x2d （0b00101101）。USB数据帧传送时LSB先行，看报文时，从左到右（时序图，时间早的在左）显示为：0b10110100 （0xb4）。
HandShake握手包类似于i2c的响应（ACK/NACK），4种传输方式中，同步传输不需要考虑数据的正确性（允许丢帧），没有握手包。

-----------------------------------------------------------------------------
#### 4. 枚举
USB从上电到正常运行，期间可能需经历7种状态：
```
1) 连接状态 (Attach):
    即USB设备是否与主机连接或断开

2) 上电状态 (Powered):
    USB设备电源若来自外部, 则称之为自供电设备(self-powerd); 
    USB设备电源若来自自身集线器, 则称之为总线供电设备(配置描述符的bmAttributes表示了供电方式). 只有当设备连接到USB总线上, 且Vbus电源给设备上电时设备才进入上电状态

3) 默认状态 (Default):
    a) 设备供电后, 在收到来自总线的复位信号之前, 不响应任何总线事务;
    b) 设备复位完成后, 设备进入默认状态;
    c) HS 和 FS设备的电气环境一样, 只是设备复位成功后, HS设备还必须要成功地响应特定描述符并返回正确信息

4) 地址状态 (Address):
    a) 所有USB设备在最初供电或设备被重置后使用默认地址;
    b) 每一个设备在正常复位后由主机分配一个唯一的地址, 分配完毕后, 设备进入地址状态;
    c) 当USB设备被挂起时, 设备的地址保持不变;
    d) 无论设备当前是否分配了唯一地址或正在使用默认地址, 在地址状态下, USB设备只响应其默认管道上的请求

5) 配置状态 (Configured):
    在使用USB设备的功能之前, 必须配置该设备; 配置完成后, 设备进入配置状态

6) 挂起状态 (Suspended):
    a) 设备在指定时间内没有观察到总线有数据传输时, 自动进入挂起状态;
    b) 挂起时, USB设备会保存任何之前的状态, 包括上电状态, 默认状态, 地址状态, 配置状态;
    c) 在所连接的集线器端口挂起时, USB设备自身也将进入挂起状态;
    d) USB设备可通过远程唤醒电信号请求主机, 让自己退出挂起状态. 在配置描述符中, USB设备会将是否支持远程唤醒的能力报告给主机

7) 正常运行 (Normal):
    正常运行, 此时主机和设备可以正常收发数据
```

从上电到配置状态，这一过程被称为USB设备的枚举，基本控制传输来完成。控制传输一般包括3个事务：
```
SETUP   : Token + DATA0 + HandShake, 一共3个包
DATA    : 0或多个IN/OUT事务
STATUS  : 1个IN/OUT事务
```

枚举由SETUP事务DATA0来完成，中间包含多种请求：
```c
SetupStdReqGetStatus        /* 请求获取状态 */
SetupStdReqCreateFeature    /* 请求创建功能 */
SetupStdReqResvd1           /* 保留 */
SetupStdReqSetFeature       /* 请求设置功能 */
SetupStdReqResvd2           /* 保留 */
SetupStdReqSetAddress       /* 请求设置地址  */
SetupStdReqGetDescriptor    /* 请求获取设备描述符 */
SetupStdReqSetDescriptor    /* 请求设置设备描述符 */
SetupStdReqGetConfig        /* 请求获取配置描述符 */
SetupStdReqSetConfig        /* 请求设置配置描述符 */
SetupStdReqGetInterface     /* 请求获取接口描述符 */
SetupStdReqSetInterface     /* 请求设置接口描述符 */
SetupStdReqSynchFrame       /* 请求同步帧 */
```

于是开始我们的枚举流程：
```shell
 1) 设备上电: USB插入端口或系统启动时设备上电
 2) Hub检测电压变化, 报告主机: hub利用自身中断端点将信息反馈给主机, 告诉主机有设备连接
 3) 主机了解连接设备: 主机发送一个"SetupStdReqGetStatus"请求给hub, 以了解本次状态改变的确切含义(连接 or 断开)
 4) 主机检测所插入的设备是全速还是低速
 5) 主机通过hub复位设备: 新设备连接后, 至少等待100ms以保证插入完成及设备稳定;
        主机之后向Hub发送"Set_Port_Frame"请求, 以复位该设备连接的端口(D+ = D- = 低电平, 持续至少10ms)
 6) 主机进一步检测全速设备是否支持高速模式: HS和FS均默认以FS运行, 若检测到其为FS设备, 将再次进行高速检测. 如支持HS, 则切换到HS
        (检测方法为KJ-Chirp序列, 要求主机和设备均支持HS; 切换至HS时, USB设备将断开D+的上拉电路)
        (第5步和第9步中, 主机通过发送SE0来复位设备, 若此时设备工作在HS模式, 将重新连接D+的上拉电路, 切换回FS模式)
 7) 通过Hub建立主机和设备之间的信息管道: 主机不停向hub发送"SetupStdReqGetStatus"请求, 以查询设备是否复位成功. 若成功, 设备进入默认状态. 
        当前通信采用控制传输, 默认管道为: 地址0, 端点0, 总线最大电流100mA
 8) 主机获取默认控制管道的最大数据包长度: 主机使用默认地址0和端点0向设备发送"SetupStdReqGetDescriptor"请求获取设备描述符, 得到bMaxPackSize0
 9) 主机请求Hub再次复位设备
10) 主机给设备分配一个新地址: 主机发送"SetupStdReqSetAddress"请求向设备发送一个唯一的地址. 设备进入地址状态
11) 主机获取并解析设备描述符信息: 主机发送"SetupStdReqGetDescriptor"请求读取设备描述符
12) 主机获取字符串描述符
13) 主机获取标准配置描述符: 主机发送"SetupStdReqGetConfig"请求来获取标准配置描述符
14) 主机获取配置描述符集合: 主机根据标准配置描述符的wTotalLength, 发送"SetupStdReqGetConfig"请求获取配置描述符集合
15) 主机为设备挂载驱动并选择一个配置: 主机发送"SetupStdReqSetConfig"请求来正式确定选择设备的哪个配置作为工作配置(一般只有一个配置被定义). 设备进入配置状态
```

-----------------------------------------------------------------------------
#### 5. Linux USB设备
##### 5.1. usb_device与usb_interface
usb_device表示一个usb设备：
```c
struct usb_device {

    int devnum;
    char devpath[16];
    u32 route;
    enum usb_device_state state;
    enum usb_device_speed speed;

    struct usb_tt *tt;
    int ttport;

    unsigned int toggle[2];

    struct usb_device *parent;
    struct usb_bus *bus;
    struct usb_host_endpoint ep0;

    struct device dev;

    struct usb_device_descriptor descriptor;
    struct usb_host_bos *bos;
    struct usb_host_config *config;

    struct usb_host_config *actconfig;
    struct usb_host_endpoint *ep_in[16];
    struct usb_host_endpoint *ep_out[16];

    char **rawdescriptors;

    unsigned short bus_mA;
    u8 portnum;
    u8 level;
    ...

    /* static strings from the device */
    char *product;
    char *manufacturer;
    char *serial;

    struct list_head filelist;
    int maxchild;
    u32 quirks;
    atomic_t urbnum;
    unsigned long active_duration;

    ...
    struct wusb_dev *wusb_dev;
    int slot_id;
    enum usb_device_removable removable;
    ...
};
```

usb_interface表示一个usb接口，一个usb设备有多个配置，一个配置有多个接口；内核给每个接口构建usb_interface，注册为接口设备。一般usb_interface伴随着usb_device注册而创建。
```c
struct usb_interface {

    /*!
     * array of alternate settings for this interface,
     * stored in no particular order
     */
    struct usb_host_interface *altsetting;

    /* the currently active alternate setting */
    struct usb_host_interface *cur_altsetting;
    /* number of alternate settings */
    unsigned num_altsetting;

    /*!
     * If there is an interface association descriptor
     * then it will list the associated interfaces
     */
    struct usb_interface_assoc_descriptor *intf_assoc;

    /* minor number this interface is bound to */
    int minor;
    /* state of binding */
    enum usb_interface_condition condition;
    /* the sysfs attributes exist */
    unsigned sysfs_files_created:1;
    /* endpoint "devices" exist */
    unsigned ep_devs_created:1;
    /* unregistration is in progress */
    unsigned unregistering:1;
    /* driver requires remote wakeup */
    unsigned needs_remote_wakeup:1;
    /* switch to altsetting 0 is pending */
    unsigned needs_altsetting0:1;
    /* needs delayed unbind/rebind */
    unsigned needs_binding:1;
    /* true: bandwidth alloc after reset */
    unsigned resetting_device:1;

    /* interface specific device info */
    struct device dev;
    struct device *usb_dev;
    /* usage counter for autosuspend */
    atomic_t pm_usage_cnt;
    /* for resets in atomic context */
    struct work_struct reset_ws;
};
```

##### 5.2. usb_driver
和spi、i2c、mmc一样，usb也由自己定义了总线：
```c
/* drivers/usb/core/driver.c */

struct bus_type usb_bus_type = {
    .name   = "usb",
    .match  = usb_device_match,
    .uevent = usb_uevent,
};
```

总线在“drivers/usb/core/usb.c”中注册：
```c
static int __init usb_init(void)
{
    int retval;

    if (usb_disabled()) {
        pr_info("%s: USB support disabled\n", usbcore_name);
        return 0;
    }
    usb_init_pool_max();

    retval = usb_debugfs_init();

    usb_acpi_register();

    /* 注册usb总线: usb_bus_type */
    retval = bus_register(&usb_bus_type);
    retval = bus_register_notifier(&usb_bus_type, &usb_bus_nb);

    /* 本质是调用register_chrdev占用主设备号USB_MAJOR(180), 操作函数为usb_fops */
    retval = usb_major_init();
    retval = usb_register(&usbfs_driver);
    retval = usb_devio_init();

    /* 初始化hub */
    retval = usb_hub_init();
    /* 注册通用usb驱动 */
    retval = usb_register_device_driver(&usb_generic_driver, THIS_MODULE);
    ...
}

subsys_initcall(usb_init);
```

熟悉的操作，usb_init函数完成了总线、主设备号的注册，并注册了首个usb设备：根集线器hub。hub也是usb设备，并且是各级usb设备的最顶层；注册了hub，即构建了usb的设备链。注册工作由usb_hub_init函数完成：
```c
int usb_hub_init(void)
{
    if (usb_register(&hub_driver) < 0) {
        printk(KERN_ERR "%s: can't register hub driver\n", usbcore_name);
        return -1;
    }

    /*!
     * 创建一个work_queue, hub_wq为全局变量
     * 后续应使用queue_work(hub_wq, &work)来添加一个工作项work (struct work_struct) 
     * schedule_work本质上也是queue_work的一个封装 ---> 只是工作队列为system_wq, 而非hub_wq
     */
    hub_wq = alloc_workqueue("usb_hub_wq", WQ_FREEZABLE, 0);
    if (hub_wq)
        return 0;

    /* 只有hub_wq申请失败才会走到这里 */
    usb_deregister(&hub_driver);
    pr_err("%s: can't allocate workqueue for usb hub\n", usbcore_name);

    return -1;
}
```

hub_wq是一个十分重要的变量，这里先留意一下，后续会再次看到它。hub_driver是一个usb驱动，是usb_driver结构类型：
```c
/* drivers/usb/core/hub.c */

static struct usb_driver hub_driver = {
    .name           = "hub",
    .probe          = hub_probe,
    .disconnect     = hub_disconnect,
    .suspend        = hub_suspend,
    .resume         = hub_resume,
    .reset_resume   = hub_reset_resume,
    .pre_reset      = hub_pre_reset,
    .post_reset     = hub_post_reset,
    .unlocked_ioctl = hub_ioctl,
    .id_table       = hub_id_table,
    
    .supports_autosuspend = 1,
};
```

故还需先认识一下usb的驱动结构。
usb驱动分为接口驱动和设备驱动，由usbdrv_wrap的for_devices成员进行区分；设备驱动和接口驱动结构体都应包含usbdrv_wrap成员。
```c
struct usbdrv_wrap {
    struct device_driver driver;
    
    /* 0: 接口驱动; 其他: 设备驱动 */
    int for_devices;
};
```

设备驱动用来匹配usb_device，接口驱动用来匹配usb_interface，前者定义如下：
```c
struct usb_device_driver {
    const char *name;

    int (*probe) (struct usb_device *udev);
    void (*disconnect) (struct usb_device *udev);

    int (*suspend) (struct usb_device *udev, pm_message_t message);
    int (*resume) (struct usb_device *udev, pm_message_t message);

    /* drvwrap.for_devices = 1 */
    struct usbdrv_wrap drvwrap;

    unsigned int supports_autosuspend:1;
};

struct usb_class_driver {
    char *name;
    char *(*devnode)(struct device *dev, umode_t *mode);
    const struct file_operations *fops;
    int minor_base;
};
```

接口驱动需要注意一下，它的各类成员，都是使用usb_interface作为设备参数，包括probe函数：
```c
struct usb_driver {
    const char *name;

    int (*probe) (struct usb_interface *intf, 
                                const struct usb_device_id *id);
    void (*disconnect) (struct usb_interface *intf);
    int (*unlocked_ioctl) (struct usb_interface *intf, 
                                unsigned int code, void *buf);

    int (*suspend) (struct usb_interface *intf, pm_message_t message);
    int (*resume) (struct usb_interface *intf);
    int (*reset_resume)(struct usb_interface *intf);

    int (*pre_reset)(struct usb_interface *intf);
    int (*post_reset)(struct usb_interface *intf);

    const struct usb_device_id *id_table;

    struct usb_dynids dynids;

    /* drvwrap.for_devices = 0 */
    struct usbdrv_wrap drvwrap;

    unsigned int no_dynamic_id:1;
    unsigned int supports_autosuspend:1;
    unsigned int disable_hub_initiated_lpm:1;
    unsigned int soft_unbind:1;
};

/* 其中 */
struct usb_dynids {
    spinlock_t lock;
    struct list_head list;
};
```

总结：
```c
设备                                    对应匹配的驱动
----------------------------------------------------------------------------
struct usb_device       struct usb_device_driver    drvwrap.for_devices = 1
struct usb_interface    struct usb_driver           drvwrap.for_devices = 0
```

不管是哪一种设备，都将挂接到usb_bus_type的设备链表中；不管是哪一种驱动，也都将挂接到usb_bus_type的驱动链表中。只有判断drvwrap.for_devices是否为0，才能区分并匹配对应的设备驱动。
因为hub_driver是一个usb_driver类型，所以它是一个接口驱动，由usb_register函数注册（挂接）到usb_bus_type总线驱动链表中。由于struct device_driver结构体实际是位于usb_driver的usbdrv_wrap成员，初始化时便有：
```c
/* 关联总线, 当调用bus_add_driver时挂接到usb总线上 */
hub_driver.drvwrap.driver.bus = &usb_bus_type;

/* 定义为接口驱动 */
hub_driver.drvwrap.for_devices = 0;
```

总线-设备-驱动匹配过程和platform、spi、i2c别无二致：
```c
usb_register(&hub_driver) 
    ---> bus_add_driver(&hub_driver.drv) 
        ---> driver_attach(&hub_driver.drv) 
            ---> __driver_attach(dev, &hub_driver.drv)

1) ---> driver_match_device(drv, dev) ---> usb_device_match(dev, drv);
2) ---> driver_probe_device(drv, dev) ---> really_probe(dev, drv);
    若usb_bus_type.probe有定义 ---> ret = usb_bus_type.probe(dev);
    否则 --->
        若drv->probe有定义 
            ---> drv->probe(dev), 即: usb_probe_interface(dev)
```

usb_probe_interface再往下调用，获得hub_driver的probe函数：
```c
/* drivers/usb/core/driver.c */

static int usb_probe_interface(struct device *dev)
{
    struct usb_driver *driver = to_usb_driver(dev->driver);
    struct usb_interface *intf = to_usb_interface(dev);
    struct usb_device *udev = interface_to_usbdev(intf);
    const struct usb_device_id *id;

    ...
    id = usb_match_dynamic_id(intf, driver);
    if (!id)
        id = usb_match_id(intf, driver->id_table);
    if (!id)
        return error;

    ...
    /* hub_driver.probe, 即: 
     *      static int hub_probe(struct usb_interface *intf, 
     *                          const struct usb_device_id *id)
     * 
     * id_table请看下文
     */
    error = driver->probe(intf, id);
    ...
}
```

对于usb而言，驱动往往可能是最先被注册，而设备会晚一些；这是因为usb和sd卡一样，是一个热插拔设备。usb_driver注册时可能会在总线上找不到设备，此时将由设备注册时找驱动。
先回过头看一下usb_bus_type.match，也就是usb_device_match函数，看看它是怎么匹配的：
```c
static int usb_device_match(struct device *dev, struct device_driver *drv)
{
    /* 1. 设备驱动 */
    /*!
     * is_usb_device: 判断dev->type是否等于&usb_device_type, 是, 则为usb_device
     * is_usb_device_driver: 判断drvwrap.for_devices是否为1 (0表示接口驱动, 1表示设备驱动)
     * 若设备和驱动都是"usb设备驱动", 无需任何匹配条件, 直接返回1, 匹配成功
     */
    if (is_usb_device(dev)) {
        if (!is_usb_device_driver(drv))
            return 0;

        return 1;
    } 
    
    /* 2. 接口驱动 */
    /*!
     * is_usb_interface: 判断dev->type是否等于usb_if_device_type
     * is_usb_device_driver: 判断drvwrap.for_devices是否为0 (0表示接口驱动, 1表示设备驱动)
     *
     * usb_match_id: 
     *  1) 比较id_table与usb_device(interface_to_usbdev(intf))的设备描述符, 
     *      包括Vendor, Product, Class, SubClass, Protocol..., 均需一致
     *  2) 比较id_table与intf->cur_altsetting的接口描述符, 包括: 
     *      Class, SubClass, Protocol..., 均需一致
     * 
     * usb_match_dynamic_id: 相当于id_table换成usb_dynid, 执行usb_match_id的步骤
     */
    else if (is_usb_interface(dev)) {
        struct usb_interface *intf;
        struct usb_driver *usb_drv;
        const struct usb_device_id *id;

        /* device drivers never match interfaces */
        if (is_usb_device_driver(drv))
            return 0;

        intf = to_usb_interface(dev);
        usb_drv = to_usb_driver(drv);

        id = usb_match_id(intf, usb_drv->id_table);
        if (id)
            return 1;

        id = usb_match_dynamic_id(intf, usb_drv);
        if (id)
            return 1;
    }

    return 0;
}
```

可见，对于接口驱动，需要通过usb_match_id函数，比较id_table与usb_interface中设备描述符/接口描述符的ID、class、protocol，当一致时匹配成功。我们以前platform总线是靠设备树compatible属性，或者设备的name属性来匹配驱动的；usb则独树一帜，因为不同usb设备，设备描述符或接口描述符不同，正好用于识别。
```c
struct usb_device_id {

    /* which fields to match against? */
    __u16 match_flags;

    /* Used for product specific matches; range is inclusive */
    __u16 idVendor;
    __u16 idProduct;
    __u16 bcdDevice_lo;
    __u16 bcdDevice_hi;

    /* Used for device class matches */
    __u8 bDeviceClass;
    __u8 bDeviceSubClass;
    __u8 bDeviceProtocol;

    /* Used for interface class matches */
    __u8 bInterfaceClass;
    __u8 bInterfaceSubClass;
    __u8 bInterfaceProtocol;

    /* Used for vendor-specific interface matches */
    __u8 bInterfaceNumber;

    /* not matched against */
    kernel_ulong_t driver_info __attribute__((aligned(sizeof(kernel_ulong_t))));
};
```

比如鼠标的usb_device_id可以这样定义（鼠标为HID设备，设备类不需要提供，只需填充接口类）：
```c
static struct usb_device_id usb_mouse_id_table [] = {
    { 
        USB_INTERFACE_INFO(USB_INTERFACE_CLASS_HID, 
                           USB_INTERFACE_SUBCLASS_BOOT, 
                           USB_INTERFACE_PROTOCOL_MOUSE) 
    },
    { }
};
```

USB_INTERFACE_INFO是一种简写方式，意思是填充成员bInterfaceClass、bInterfaceSubClass、bInterfaceProtocol。原型如下：
```c
/*!
 * @brief   interface_desc: 接口描述符, 位于usb_interface结构体
 * @param   cl: class, 类, 对应interface_desc->bInterfaceClass
 * @param   sc: subclass, 子类, 对应interface_desc->bInterfaceClass
 * @param   pr: protocol: 协议, 对应interface_desc->bInterfaceProtocol
 */
#define USB_INTERFACE_INFO(cl, sc, pr) \
    .match_flags = USB_DEVICE_ID_MATCH_INT_INFO, \
    .bInterfaceClass = (cl), \
    .bInterfaceSubClass = (sc), \
    .bInterfaceProtocol = (pr)

/* 其中 ===================================== */
/* 设备, 对应设备描述符与bDevice* */
#define USB_DEVICE_ID_MATCH_DEV_INFO    \
(   \
    USB_DEVICE_ID_MATCH_DEV_CLASS |     \
    USB_DEVICE_ID_MATCH_DEV_SUBCLASS |  \
    USB_DEVICE_ID_MATCH_DEV_PROTOCOL    \
)

/* 接口, 对应接口描述符与bInterface* */
#define USB_DEVICE_ID_MATCH_INT_INFO    \
(   \
    USB_DEVICE_ID_MATCH_INT_CLASS |     \
    USB_DEVICE_ID_MATCH_INT_SUBCLASS |  \
    USB_DEVICE_ID_MATCH_INT_PROTOCOL    \
)
```

usb_mouse_id_table作为id_table，将在上述的usb_device_match函数中完成匹配。到这里，usb_register的过程也就完整了。
usb驱动可以使用如下API进行注册或注销：
```c
/* 注册接口驱动, driver->drvwrap.for_devices = 0 */
#define usb_register(driver)    usb_register_driver(driver, THIS_MODULE, KBUILD_MODNAME)

/* 注销接口驱动 */
void usb_deregister(struct usb_driver *driver);

/* 注册设备驱动, driver->drvwrap.for_devices = 1 */
int usb_register_device_driver(struct usb_device_driver *new_udriver, struct module *owner);
/* 注销设备驱动 */
void usb_deregister_device_driver(struct usb_device_driver *udriver);

/* 分配并初始化usb设备(type = &usb_device_type, bus = &usb_bus_type) */
struct usb_device *usb_alloc_dev(struct usb_device *parent, struct usb_bus *bus, unsigned port1);
```

##### 5.3. usb_hcd
分析完了usb_driver，我们需要将hub_driver暂时搁置；虽然usb_hub_init函数已经注册了hub_driver，但它还需要一个usb接口设备和它进行匹配，不然无法继续进行。
以am4378处理器做个例子，先找到设备树，从它的源头——usb控制器开始分析。
```c
/* arch/arm/boot/dts/am4372.dtsi */

usb1: usb@48390000 {
    compatible = "synopsys,dwc3";
    reg = <0x48390000 0x10000>;
    interrupts = <GIC_SPI 168 IRQ_TYPE_LEVEL_HIGH>, 
                 <GIC_SPI 168 IRQ_TYPE_LEVEL_HIGH>, 
                 <GIC_SPI 172 IRQ_TYPE_LEVEL_HIGH>;
    interrupt-names = "peripheral", "host", "otg";
    ...

    dr_mode = "otg";
    ...
};
```

1）根据compatible属性，定位至：drivers/usb/dwc3/core.c。
```c
static const struct of_device_id of_dwc3_match[] = {
    {
        .compatible = "synopsys,dwc3"
    },
    { },
};
MODULE_DEVICE_TABLE(of, of_dwc3_match);

static struct platform_driver dwc3_driver = {
    .probe      = dwc3_probe,
    .remove     = dwc3_remove,
    .driver     = {
        .name   = "dwc3",
        .of_match_table   = of_match_ptr(of_dwc3_match),
        .acpi_match_table = ACPI_PTR(dwc3_acpi_match),
        .pm = &dwc3_dev_pm_ops,
    },
};

module_platform_driver(dwc3_driver);
```

匹配成功后执行dwc3_driver.probe ===> dwc3_probe，继而调用3个函数：
```c
dwc3_driver.probe(pdev)
    ---> dwc3_probe(pdev);
        ---> dwc3_cache_hwparams(dwc);
        ---> dwc3_get_dr_mode(dwc);
        ---> dwc3_core_init_mode(dwc);

其中, dwc为驱动内部私有资源结构

a) dwc3_cache_hwparams: 
        dwc->hwparams.hwparams0 = dwc3_readl(dwc->regs, DWC3_GHWPARAMS0);

b) dwc3_get_dr_mode: 
        dwc->dr_mode = (DWC3_GHWPARAMS0_MODE_HOST == dwc->hwparams.hwparams0) ? USB_DR_MODE_HOST : USB_DR_MODE_PERIPHERAL

c) dwc3_core_init_mode: 
    对于dwc->dr_mode的3种取值:
        USB_DR_MODE_HOST ===> dwc3_host_init(dwc);
        USB_DR_MODE_PERIPHERAL ===> dwc3_gadget_init(dwc);
        USB_DR_MODE_OTG ===> dwc3_drd_init(dwc);
```

其中：
```c
/* include/linux/usb/otg.h */

enum usb_dr_mode {
    USB_DR_MODE_UNKNOWN,
    USB_DR_MODE_HOST,
    USB_DR_MODE_PERIPHERAL,
    USB_DR_MODE_OTG,
};

/* drivers/usb/common/common.c */
static const char *const usb_dr_modes[] = {
    [USB_DR_MODE_UNKNOWN]       = "",
    [USB_DR_MODE_HOST]          = "host",
    [USB_DR_MODE_PERIPHERAL]    = "peripheral",
    [USB_DR_MODE_OTG]           = "otg",
};
```

虽然设备树有设置“dr_mode”这个属性为“otg”，使得dwc3->dr_mode的初值为USB_DR_MODE_OTG，但dwc3_get_dr_mode函数却能将它强制改变（除了USB_DR_MODE_UNKNOWN可以被强制改为USB_DR_MODE_OTG之外，另两种模式都只能在USB_DR_MODE_HOST和USB_DR_MODE_PERIPHERAL之间切换）。dwc3支持host模式，最终dwc->dr_mode由USB_DR_MODE_OTG强制转为USB_DR_MODE_HOST，内核打印“Configuration mismatch. dr_mode forced to host”。于是通过dwc3_core_init函数进入dwc3_host_init，初始化usb控制器dwc3。
```c
/* <drivers/usb/dwc3/host.c> */

int dwc3_host_init(struct dwc3 *dwc)
{
    struct platform_device *xhci;
    int ret, irq;
    struct platform_device *dwc3_pdev = to_platform_device(dwc->dev);
    ...

    /* irq = 168 */
    irq = platform_get_irq_byname(dwc3_pdev, "host");
    ...

    /* 创建platform_device */
    xhci = platform_device_alloc("xhci-hcd", PLATFORM_DEVID_AUTO);
    xhci->dev.parent = dwc->dev;
    dwc->xhci = xhci;
    ...

    /* 注册platform_device, name = "xhci-hcd" */
    ret = platform_device_add(xhci);
    ...
}
```

竟然创建了一个名为xhci的platform_device，挂接到了platform设备总线上。不经过设备树注册的platform_device，自然要靠name来匹配。查找得到其对应驱动程序为：“drivers/usb/host/xhci-plat.c”：
```c
/* drivers/usb/host/xhci-plat.c */

static struct platform_driver usb_xhci_driver = {
    .probe  = xhci_plat_probe,
    .remove = xhci_plat_remove,
    .driver = {
        .name = "xhci-hcd",
        .pm = DEV_PM_OPS,
        .of_match_table = of_match_ptr(usb_xhci_of_match),
        .acpi_match_table = ACPI_PTR(usb_xhci_acpi_match),
    },
};
MODULE_ALIAS("platform:xhci-hcd");

static int __init xhci_plat_init(void)
{
    /* 将xhci.c的static内部变量的地址, 传给xhci-plat.c的xhci_plat_hc_driver */
    xhci_init_driver(&xhci_plat_hc_driver, &xhci_plat_overrides);

    return platform_driver_register(&usb_xhci_driver);
}
module_init(xhci_plat_init);
```

而：
```c
xhci_plat_probe
    ---> struct usb_hcd *hcd;
    ---> hcd = __usb_create_hcd(driver, sysdev, &pdev->dev, dev_name(&pdev->dev), NULL);
    ---> hcd->driver = &xhci_plat_hc_driver;
    ---> usb_add_hcd(hcd, irq, IRQF_SHARED);
```

这里的usb_hcd结构体，本意为host-controller-driver，即主机控制器驱动。
先看__usb_create_hcd：
```c
struct usb_hcd *__usb_create_hcd(const struct hc_driver *driver,
                            struct device *sysdev, struct device *dev, 
                            const char *bus_name, struct usb_hcd *primary_hcd)
{
    struct usb_hcd *hcd;

    /* 分配一个usb_hcd */
    hcd = kzalloc(sizeof(*hcd) + driver->hcd_priv_size, GFP_KERNEL);
    ...

    usb_bus_init(&hcd->self);
    hcd->self.controller = dev;
    hcd->self.sysdev = sysdev;
    hcd->self.bus_name = bus_name;
    hcd->self.uses_dma = (sysdev->dma_mask != NULL);

    /* 初始化一个定时器, 超时函数为rh_timer_func */
    init_timer(&hcd->rh_timer);
    hcd->rh_timer.function = rh_timer_func;
    hcd->rh_timer.data = (unsigned long) hcd;

    /* driver = &xhci_plat_hc_driver */
    hcd->driver = driver;
    hcd->speed = driver->flags & HCD_MASK;
    hcd->product_desc = (driver->product_desc) ? driver->product_desc : "USB Host Controller";

    return hcd;
}
```

关于rh_timer_func超时函数，实际是调用usb_hcd_poll_rh_status，这是个重要的函数，下文会一起讨论。再看usb_add_hcd：
```c
/* hcd: 由__usb_create_hcd创建; irqnum: 控制器中断, 和dwc3_host_init的一样 */
int usb_add_hcd(struct usb_hcd *hcd, 
                        unsigned int irqnum, unsigned long irqflags)
{
    struct usb_device *rhdev;

    /* usb设备, 非usb_interface */
    rhdev = usb_alloc_dev(NULL, &hcd->self, 0);
    hcd->self.root_hub = rhdev;
    ...

    /* 选择速度 */
    switch (hcd->speed) {
        case HCD_USB11:
            rhdev->speed = USB_SPEED_FULL;
            break;
        case HCD_USB2:
            rhdev->speed = USB_SPEED_HIGH;
            break;
        case HCD_USB25:
            rhdev->speed = USB_SPEED_WIRELESS;
            break;
        case HCD_USB3:
            rhdev->speed = USB_SPEED_SUPER;
            break;
        case HCD_USB31:
            rhdev->speed = USB_SPEED_SUPER_PLUS;
            break;
        ...
    }
    ...

    /*!
     * 初始化tasklet, 作为中断的下半部. 
     * 绑定下半部函数: static void usb_giveback_urb_bh(unsigned long param) 
     */
    init_giveback_urb_bh(&hcd->high_prio_bh);
    init_giveback_urb_bh(&hcd->low_prio_bh);

    ...
    /* ===> hcd->irq = irqnum;  */
    if (usb_hcd_is_primary_hcd(hcd) && irqnum) {
        retval = usb_hcd_request_irqs(hcd, irqnum, irqflags);
    ...

    /* 1个host就是1个根hub */
    retval = register_root_hub(hcd);
    ...

    /* 目的是调用mod_timer(&hcd->rh_timer, (jiffies/(HZ/4) + 1) * (HZ/4)) */
    if (hcd->uses_new_polling && HCD_POLL_RH(hcd))
        usb_hcd_poll_rh_status(hcd);
    ...
}
```

usb_hcd_request_irqs函数本质是申请一个中断：
```c
request_irq(irqnum, &usb_hcd_irq, irqflags, hcd->irq_descr, hcd);
```

即最终以usb_hcd_irq作为中断上半部函数，与init_giveback_urb_bh初始化的下半部函数usb_giveback_urb_bh凑成一对。
上半部位于“drivers/usb/core/hcd.c”，该函数本质是调用：
```c
hcd->driver->irq(hcd)
---> xhci_plat_hc_driver->irq(hcd)
    ---> xhci_irq(hcd)
```

hcd->driver就是xhci_plat_hc_driver，在xhci_plat_probe函数中传递给了hcd。xhci_hc_driver原型位于“drivers/usb/host/xhci.c”，部分定义如下：
```c
/* drivers/usb/host/xhci.c */

static const struct hc_driver xhci_hc_driver = {
    
    .description        = "xhci-hcd",
    .product_desc       = "xHCI Host Controller",
    .hcd_priv_size      = sizeof(struct xhci_hcd),

    /* generic hardware linkage */
    .irq                = xhci_irq,
    .flags              = HCD_MEMORY | HCD_USB3 | HCD_SHARED,

    /* basic lifecycle operations */
    .reset              = NULL,         /* set in xhci_init_driver() */
    .start              = xhci_run,
    .stop               = xhci_stop,
    .shutdown           = xhci_shutdown,

    /*
     * managing i/o requests and associated device resources
     */
    .urb_enqueue        = xhci_urb_enqueue,
    .urb_dequeue        = xhci_urb_dequeue,
    .alloc_dev          = xhci_alloc_dev,
    .free_dev           = xhci_free_dev,
    .alloc_streams      = xhci_alloc_streams,
    .free_streams       = xhci_free_streams,
    .add_endpoint       = xhci_add_endpoint,
    .drop_endpoint      = xhci_drop_endpoint,
    .endpoint_reset     = xhci_endpoint_reset,
    .check_bandwidth    = xhci_check_bandwidth,
    .reset_bandwidth    = xhci_reset_bandwidth,
    .address_device     = xhci_address_device,
    .enable_device      = xhci_enable_device,
    .update_hub_device  = xhci_update_hub_device,
    .reset_device       = xhci_discover_or_reset_device,

    /* root hub support */
    .hub_control        = xhci_hub_control,
    .hub_status_data    = xhci_hub_status_data,
    .bus_suspend        = xhci_bus_suspend,
    .bus_resume         = xhci_bus_resume,
};
```

注意，这是个static变量，仅当前文件内可引用；我们需要将它传到xhci-plat.c：
```c
/* drivers/usb/host/xhci.c */

/* 由drivers/usb/host/xhci-plat.c的xhci_plat_init函数调用 */
void xhci_init_driver(struct hc_driver *drv, const struct xhci_driver_overrides *over)
{
    BUG_ON(!over);

    /* 变量地址传递 */
    *drv = xhci_hc_driver;

    /* xhci_plat_init函数, over不为NULL */
    if (over) {
        drv->hcd_priv_size += over->extra_priv_size;

        /* 使用xhci-plat.c定义的reset和start */
        if (over->reset)
            drv->reset = over->reset;
        if (over->start)
            drv->start = over->start;
    }
}
EXPORT_SYMBOL_GPL(xhci_init_driver);
```

xhci当然是USB3.0的控制器协议，比如USB2.0就常用ehci，USB1.1会用ohci。自xhci_irq被调用之后，后续的调用就比较复杂了，嵌套多层函数。其中会调用：
usb_hcd_poll_rh_status函数，它同时也是上文提到的，定时器超时处理函数中被调用的函数。该函数用于时刻检查hcd的状态，以便处理数据或插拔设备，它会调用tasklet_schdule，然后调度usb_giveback_urb_bh中断下半部。
暂时先跳回到usb_add_hcd函数，有几个关键内容需要进一步分析。首先是usb_alloc_dev：
```c
/* __usb_create_hcd创建hcd, hcd->self ===> usb_bus */
/* drivers/usb/core/usb.c */

struct usb_device *usb_alloc_dev(struct usb_device *parent, 
                            struct usb_bus *bus, unsigned port1)
{
    struct usb_device *dev;
    struct usb_hcd *usb_hcd = bus_to_hcd(bus);
    unsigned root_hub = 0;
    ...

    /* 为host创建usb_device, 类似于spi_master和i2c_adapter */
    dev = kzalloc(sizeof(*dev), GFP_KERNEL);

    /* 挂接usb总线, 指定type (之前match匹配函数中就是判断的这一项) */
    device_initialize(&dev->dev);
    dev->dev.bus = &usb_bus_type;
    dev->dev.type = &usb_device_type;
    dev->dev.groups = usb_device_groups;
    ...

    /* 端点0, 控制传输时需要使用此端点 */
    INIT_LIST_HEAD(&dev->ep0.urb_list);
    /* 端点描述符的大小: 7 */
    dev->ep0.desc.bLength = USB_DT_ENDPOINT_SIZE;
    /* 描述符类型: 端点描述符 */
    dev->ep0.desc.bDescriptorType = USB_DT_ENDPOINT;
    /* ep0 maxpacket comes later, from device descriptor */
    usb_enable_endpoint(dev, &dev->ep0, false);
    dev->can_submit = 1;

    /* 根集线器, parent为NULL: root_hub = 1 */
    if (unlikely(!parent)) {
        dev->devpath[0] = '0';
        dev->route = 0;

        dev->dev.parent = bus->controller;
        dev_set_name(&dev->dev, "usb%d", bus->busnum);
        root_hub = 1;
    } else {
        ...
    }
    ...

    dev->bus = bus;
    /* root_hub: parent = NULL */
    dev->parent = parent;
    ...

    /* 设备驱动的probe函数会判断authorized的值 */
    /* Root hub always ok [and always wired] */
    if (root_hub) 
        dev->authorized = 1;

    return dev;
}
```

然后是register_root_hub，在此之前，申请的usb_device已在usb_add_hcd函数中传递给了hcd->self.root_hub。
```c
/* drivers/usb/core/hcd.c */

static int register_root_hub(struct usb_hcd *hcd)
{
    struct device *parent_dev = hcd->self.controller;
    struct device *sysdev = hcd->self.sysdev;
    struct usb_device *usb_dev = hcd->self.root_hub;
    const int devnum = 1;

    ...

    usb_dev->devnum = devnum;
    usb_dev->bus->devnum_next = devnum + 1;
    ...

    /* host都会接一个根集线器(root_hub), 这里便是和root_hub通信 */
    /* 端点0可传输的最大packet大小: 64字节 */
    usb_dev->ep0.desc.wMaxPacketSize = cpu_to_le16(64);
    /* 获取设备描述符. 本质是usb_fill_control_urb, 并启动控制传输 */
    retval = usb_get_device_descriptor(usb_dev, USB_DT_DEVICE_SIZE);
    ...

    retval = usb_new_device(usb_dev);
    if (!retval) {
        /* 注册设备成功 */
        hcd->rh_registered = 1;
    }
}
```

貌似什么也没做，重点在usb_new_device：
```c
/* drivers/usb/core/hub.c */

int usb_new_device(struct usb_device *udev)
{
    int err;
    ...

    /* usb设备枚举 (根集线器上电前必已存在, 不是什么热插拔) */
    /* Read descriptors */
    err = usb_enumerate_device(udev);
    if (err < 0)
        goto fail;

    /* 次设备 = (hub的编号 - 1) * 128 + 设备地址(0 ~ 127) */
    /* bus->busnum = idr_alloc(&usb_bus_idr, bus, 1, USB_MAXBUS, GFP_KERNEL); */
    udev->dev.devt = MKDEV(USB_DEVICE_MAJOR, (((udev->bus->busnum-1) * 128) + (udev->devnum-1)));

    /* 打印设备描述符的内容(厂家, 产品信息等) */
    announce_device(udev);

    /* 若是root_hub, parent为NULL, 不可移动; 其他hub可以随意插拔 */
    if (udev->parent)
        set_usb_port_removable(udev);

    /* 注册设备, bus = &usb_bus_type; usb_device可以直接与"设备"驱动匹配 */
    err = device_add(&udev->dev);
    ...

    (void) usb_create_ep_devs(&udev->dev, &udev->ep0, udev);
    ...

fail:
    /* 失败, usb状态为"USB_STATE_NOTATTACHED" */
    usb_set_device_state(udev, USB_STATE_NOTATTACHED);
    return err;
}
```

先看device_add。udev是一个usb_device，它是由usb_alloc_dev分配，总线已指定为usb_bus_type。根据之前的匹配函数usb_device_match，只要usb总线上存在设备驱动（是设备驱动，不是接口驱动），二者即可牵手成功，不需要判断名字或其他属性；再根据之前的流程，设备驱动注册需使用usb_register_device_driver，并令drvwrap.for_devices = 1；搜索整个内核，使用到这个注册方法的，只有usb_init函数中注册的usb_generic_driver（见上文“usb_init”函数）：
```c
/* drivers/usb/core/generic.c */

struct usb_device_driver usb_generic_driver = {
    .name       = "usb",
    .probe      = generic_probe,
    .disconnect = generic_disconnect,

#ifdef CONFIG_PM
    .suspend = generic_suspend,
    .resume = generic_resume,
#endif

    .supports_autosuspend = 1,
};
```

最终hcd->self.root_hub与usb_generic_driver匹配成功，调用generic_probe函数。因为usb_device_match无条件匹配，故所有usb_device都将共用同一个驱动usb_generic_driver；和之前mmc_driver十分类似。
看完device_add，再往上分析usb_enumerate_device。enumerate即枚举，这里将用于获取描述符，完善usb_device结构体的各个成员：
```c
static int usb_enumerate_device(struct usb_device *udev)
{
    struct usb_hcd *hcd = bus_to_hcd(udev->bus);
    ...

    /* 获取配置描述符 */
    if (udev->config == NULL) {
        err = usb_get_configuration(udev);
        ...
    }

    /* 获取字符串描述符 */
    udev->product = usb_cache_string(udev, udev->descriptor.iProduct);
    udev->manufacturer = usb_cache_string(udev, udev->descriptor.iManufacturer);
    udev->serial = usb_cache_string(udev, udev->descriptor.iSerialNumber);

    /*!
     * 由于根集线器: udev->bus->root_hub == udev && udev->parent == NULL, 
     * 故此函数不执行 
     */
    err = usb_enumerate_device_otg(udev);
    ...

    /* 与usb_device_id: usb_interface_quirk_list尝试匹配 (这一段不知意义何在) */
    usb_detect_interface_quirks(udev);
    ...
}
```

usb_new_device还有一个端点设备创建函数：
```c
/*!
 * @brief   对于usb_new_device, root_hub的控制传输端点0
 * @param   parent: &udev->dev, 即host的usb_device::dev
 * @param   endpoint: &udev->ep0, 端点0
 * @param   udev: udev
 */
int usb_create_ep_devs(struct device *parent, 
                struct usb_host_endpoint *endpoint, struct usb_device *udev)
{
    struct ep_device *ep_dev;

    ep_dev = kzalloc(sizeof(*ep_dev), GFP_KERNEL);
    ...

    ep_dev->desc = &endpoint->desc;
    ep_dev->udev = udev;
    ep_dev->dev.groups = ep_dev_groups;
    ep_dev->dev.type = &usb_ep_device_type;
    ep_dev->dev.parent = parent;
    dev_set_name(&ep_dev->dev, "ep_%02x", endpoint->desc.bEndpointAddress);

    /* 未设置bus, 且type = usb_ep_device_type, 不会挂在usb总线 */
    retval = device_register(&ep_dev->dev);
    ...

    endpoint->ep_dev = ep_dev;
    ...
}
```

到这里usb_new_device便暂时看完了，梳理一下usb_hcd注册的整个过程：
```c
usb_add_hcd(hcd, irq, IRQF_SHARED);
    ---> hcd->self.root_hub = usb_alloc_dev(NULL, &hcd->self, 0);
        ---> dev->dev.bus = &usb_bus_type;
        ---> usb_enable_endpoint(dev, &dev->ep0, false);
    ---> register_root_hub(hcd);
        ---> struct usb_device *usb_dev = hcd->self.root_hub;
        ---> usb_get_device_descriptor(usb_dev, USB_DT_DEVICE_SIZE);
        ---> usb_new_device(usb_dev);
            ---> usb_enumerate_device(udev);
            ---> device_add(&udev->dev);
            ---> usb_create_ep_devs(&udev->dev, &udev->ep0, udev);
                ---> device_register(&ep_dev->dev);
```

##### 5.4. hub
根集线器root_hub是usb_hcd的第一个设备，也是一个被定义为usb_device类型的设备，它最终是与通用usb驱动usb_generic_driver完成匹配，调用generic_probe函数。
generic_probe函数函数主要做两件事情：
```c
1) c = usb_choose_configuration(udev): 
    根据供电和电流能力选择一个配置, c表示第几个配置. udev已在设备枚举过程中填充了配置描述符

2) usb_set_configuration(udev, c): 
    应用此配置, 并为该配置下所有接口创建接口设备(type = &usb_if_device_type; 最终可与接口驱动匹配)
```

看usb_set_configuration函数：
```c
int usb_set_configuration(struct usb_device *dev, int configuration判断)
{
    struct usb_host_config *cp = NULL;
    struct usb_interface **new_interfaces = NULL;
    struct usb_hcd *hcd = bus_to_hcd(dev->bus);
    int n, nintf;
    ...

    /* i为配置的索引, 由for循环和configuration判断得到 */
    cp = &dev->config[i];

    /* 该配置下的接口描述符个数, 也即接口数量; 为每个接口创建usb_interface */
    nintf = cp->desc.bNumInterfaces;
    new_interfaces = kmalloc(nintf * sizeof(*new_interfaces), GFP_NOIO);

    for (; n < nintf; ++n) {
        new_interfaces[n] = kzalloc( sizeof(struct usb_interface), GFP_NOIO);
        ...
    }
    ...

    for (i = 0; i < nintf; ++i) {
        struct usb_interface_cache *intfc;
        struct usb_interface *intf;
        struct usb_host_interface *alt;

        cp->interface[i] = intf = new_interfaces[i];
        intfc = cp->intf_cache[i];
        intf->altsetting = intfc->altsetting;
        intf->num_altsetting = intfc->num_altsetting;

        alt = usb_altnum_to_altsetting(intf, 0);
        if (!alt)
            alt = &intf->altsetting[0];

        intf->cur_altsetting = alt;
        intf->dev.parent = &dev->dev;
        intf->dev.driver = NULL;
        intf->dev.bus = &usb_bus_type;
        intf->dev.type = &usb_if_device_type;
        intf->dev.groups = usb_interface_groups;
        intf->minor = -1;
        device_initialize(&intf->dev);
    }
    ...

    for (i = 0; i < nintf; ++i) {
        struct usb_interface *intf = cp->interface[i];
        ...
        ret = device_add(&intf->dev);
        ...
    }

    ...
}
```

根据hub设备的设备描述符和接口描述符，这些接口intf将与内核中的hub驱动匹配，即上文中的usb_hub_init函数（这里注册了hub_driver）。
hub_driver的id_table如下：
```c
/* drivers/usb/core/hub.c */

static const struct usb_device_id hub_id_table[] = {
    { .match_flags = USB_DEVICE_ID_MATCH_VENDOR | USB_DEVICE_ID_MATCH_INT_CLASS,
      .idVendor = USB_VENDOR_GENESYS_LOGIC,
      .bInterfaceClass = USB_CLASS_HUB,
      .driver_info = HUB_QUIRK_CHECK_PORT_AUTOSUSPEND },

    { .match_flags = USB_DEVICE_ID_MATCH_DEV_CLASS,
      .bDeviceClass = USB_CLASS_HUB },

    { .match_flags = USB_DEVICE_ID_MATCH_INT_CLASS,
      .bInterfaceClass = USB_CLASS_HUB },
};
```

类Class均填充为USB_CLASS_HUB，仅hub设备可与之匹配。id_table匹配成功后触发hub_probe，如果是根集线器root_hub，这应该是内核的第一个接口驱动probe：
```c
static int hub_probe(struct usb_interface *intf, const struct usb_device_id *id)
{
    struct usb_host_interface *desc;
    struct usb_endpoint_descriptor *endpoint;
    struct usb_device *hdev;
    struct usb_hub *hub;

    /* desc: 当前的接口; hdev: 集线器/host的usb_device */
    desc = intf->cur_altsetting;
    hdev = interface_to_usbdev(intf);
    endpoint = &desc->endpoint[0].desc;

    /* hub为中断/输入端点 */
    if (!usb_endpoint_is_int_in(endpoint))
        goto descriptor_error;

    hub = kzalloc(sizeof(*hub), GFP_KERNEL);

    /* hub_event: 这是一个重要的函数, 对应工作项: hub->events */
    hub->intfdev = &intf->dev;
    hub->hdev = hdev;
    INIT_WORK(&hub->events, hub_event);

    usb_set_intfdata(intf, hub);

    /* 此处将调用hub_event */
    if (hub_configure(hub, endpoint) >= 0)
        return 0;
}
```

之前分析usb_hub_init函数时提到过一个十分重要的全局变量——工作队列hub_wq，它当时仅是创建，并没有任何work工作项挂接进来；而这里的hub->events正是一个工作项（回调函数为hub_event），最终在中断上半部hub_irq函数中被插入到hub_wq中：
```c
static void hub_irq(struct urb *urb)
    ---> kick_hub_wq(hub);
        ---> queue_work(hub_wq, &hub->events)
```

hub_event函数负责中断的下半部，当有usb设备插入或移除时，触发hub中断，在下半部中完成枚举及接口设备创建/销毁工作。如果是创建设备，还是调用的我们的老朋友usb_new_device函数。hub_event的下层调用稍为复杂，篇幅有限，就不做展开了。

最后总结一下整个流程（以USB3.0为例）：
```c
-------------------------------------------------------------------------------------------------
usb_init();
    ---> bus_register(&usb_bus_type);
    ---> usb_major_init();
    ---> usb_hub_init();
        ---> usb_register(&hub_driver);
        ---> alloc_workqueue("usb_hub_wq", WQ_FREEZABLE, 0);
---> usb_register_device_driver(&usb_generic_driver, THIS_MODULE);

-------------------------------------------------------------------------------------------------
/* 根据设备树compatible属性("synopsys,dwc3"): */

dwc3_probe(pdev);
    ---> dwc3_cache_hwparams(dwc);
        ---> dwc->hwparams.hwparams0 = DWC3_GHWPARAMS0_MODE_HOST;
    ---> dwc3_get_dr_mode(dwc);
        ---> dwc->dr_mode = USB_DR_MODE_HOST;
    ---> dwc3_core_init_mode(dwc);
        ---> dwc3_host_init(dwc);
            ---> platform_device_alloc("xhci-hcd", PLATFORM_DEVID_AUTO);
            ---> platform_device_add(xhci);

-------------------------------------------------------------------------------------------------
/* 根据platform_device::name("xhci-hcd"): */
xhci_plat_init();
    ---> xhci_init_driver(&xhci_plat_hc_driver, &xhci_plat_overrides);
        ---> *drv = xhci_hc_driver;
---> platform_driver_register(&usb_xhci_driver);

-------------------------------------------------------------------------------------------------
xhci_plat_probe(pdev);
    ---> driver = &xhci_plat_hc_driver;
    ---> irq = platform_get_irq(pdev, 0);
    ---> __usb_create_hcd(driver, sysdev, &pdev->dev, dev_name(&pdev->dev), NULL);
    ---> usb_add_hcd(hcd, irq, IRQF_SHARED);
        ---> rhdev = usb_alloc_dev(NULL, &hcd->self, 0);
            ---> dev->dev.bus = &usb_bus_type;
            ---> dev->dev.type = &usb_device_type;
        ---> hcd->self.root_hub = rhdev;
        ---> init_giveback_urb_bh(&hcd->high_prio_bh);
            ---> tasklet_init(&bh->bh, usb_giveback_urb_bh, (unsigned long)bh);
        ---> init_giveback_urb_bh(&hcd->low_prio_bh);
            ---> tasklet_init(&bh->bh, usb_giveback_urb_bh, (unsigned long)bh);
        ---> usb_hcd_request_irqs(hcd, irqnum, irqflags);
            ---> request_irq(irqnum, &usb_hcd_irq, irqflags, hcd->irq_descr, hcd);
        ---> register_root_hub(hcd);
            ---> usb_get_device_descriptor(usb_dev, USB_DT_DEVICE_SIZE);
            ---> usb_new_device(usb_dev);
                ---> usb_enumerate_device(udev);
                ---> device_add(&udev->dev);

-------------------------------------------------------------------------------------------------
/* 设备驱动匹配 */
driver_match_device(&generic_driver->driver, &udev->dev);
    ---> usb_device_match(dev, drv);
driver_probe_device(&generic_driver->driver, &udev->dev);
    ---> usb_probe_interface(dev, drv);
        ---> really_probe(dev, drv);
                ---> generic_probe(pdev);
                    ---> c = usb_choose_configuration(udev);
                    ---> usb_set_configuration(udev, c);
                        ---> device_add(&intf->dev);

-------------------------------------------------------------------------------------------------
/* 接口驱动匹配: */
driver_match_device(&hub_driver->driver, &udev->dev);
    ---> usb_device_match(dev, drv);

-------------------------------------------------------------------------------------------------
/* 匹配成功, 调用hub_driver->driver.probe */
driver_probe_device(&hub_driver->driver, &udev->dev);
    ---> usb_probe_interface(dev, drv);
        ---> really_probe(dev, drv);
            ---> usb_probe_interface(dev);
                ---> hub_probe(intf, id);

-------------------------------------------------------------------------------------------------
/* 执行hub_driver.probe */
hub_probe(intf, id);
    ---> hub_configure(hub, endpoint);
        ---> usb_fill_int_urb(hub->urb, hdev, pipe, *hub->buffer, maxp, hub_irq, hub, endpoint->bInterval);

-------------------------------------------------------------------------------------------------
/* 中断服务程序: */
usb_hcd_irq(irq, hcd);
    ---> hcd->driver->irq(hcd);
        ---> xhci_hc_driver.irq(hcd);
            ---> xhci_irq(hcd);

-------------------------------------------------------------------------------------------------
/* usb3.0控制器中断 */
xhci_irq(hcd);
    ---> xhci_handle_event(xhci);
        ---> handle_cmd_completion(xhci, &event->event_cmd);
        ---> handle_port_status(xhci, event);
            ---> usb_hcd_poll_rh_status(hcd);
                ---> usb_hcd_unlink_urb_from_ep(hcd, urb);
                ---> usb_hcd_giveback_urb(hcd, urb, 0);
                    ---> tasklet_hi_schedule(&bh->bh);
                        ---> usb_giveback_urb_bh(bh);
                            ---> __usb_hcd_giveback_urb(urb);
                                ---> unmap_urb_for_dma(hcd, urb);
                                ---> usbmon_urb_complete(&hcd->self, urb, status);
                                ---> urb->complete(urb);
                                    ---> hub_irq(urb);
        ---> handle_tx_event(xhci, &event->trans_event);
            ---> ep_ring = xhci_dma_to_transfer_ring(ep, le64_to_cpu(event->buffer));
            ---> trb_in_td(xhci, ep_ring->deq_seg, ep_ring->dequeue, td->last_trb, event_dma, false);
            ---> process_ctrl_td(xhci, td, event_trb, event, ep, &status);
            ---> process_isoc_td(xhci, td, event_trb, event, ep, &status);
            ---> process_bulk_intr_td(xhci, td, event_trb, event, ep, &status);
            ---> usb_hcd_giveback_urb(bus_to_hcd(urb->dev->bus), urb, status);
                ---> tasklet_hi_schedule(&bh->bh);
                                ---> ...
        ---> handle_device_notification(xhci, event);

-------------------------------------------------------------------------------------------------
/* 集线器中断: 有设备插入/移除 */
hub_irq(urb);
    ---> kick_hub_wq(hub);
        ---> queue_work(hub_wq, &hub->events)
            ---> hub_event(work);

-------------------------------------------------------------------------------------------------
/* 工作队列, 中断下半部 */
hub_event(work);
    ---> port_event(hub, i);
        ---> hub_port_connect_change(hub, port1, portstatus, portchange);
            ---> hub_port_connect(hub, port1, portstatus, portchange);
                ---> udev = usb_alloc_dev(hdev, hdev->bus, port1);
                ---> hub_port_init(hub, udev, port1, i);
                ---> usb_new_device(udev);
                    ---> ...
```

##### 5.5. urb
数据包用urb结构体表示，类似于input_event、i2c_msg、spi_message和sk_buff：
```c
struct urb {
    /* private: usb core and host controller only fields in the urb */
    /* reference count of the URB */
    struct kref kref;
    /* private data for host controller */
    void *hcpriv;
    /* concurrent submissions counter */
    atomic_t use_count;
    /* submissions will fail */
    atomic_t reject;
    /* unlink error code */
    int unlinked;

    /* public: documented fields in the urb that can be used by drivers */
    /* list head for use by the urb's current owner */
    struct list_head urb_list;
    /* the URB may be anchored */
    struct list_head anchor_list;
    struct usb_anchor *anchor;
    /* (in) pointer to associated device */
    struct usb_device *dev;
    /* (internal) pointer to endpoint */
    struct usb_host_endpoint *ep;
    /* (in) pipe information */
    unsigned int pipe;
    /* (in) stream ID */
    unsigned int stream_id;
    /* (return) non-ISO status */
    int status;

    /* (in) URB_SHORT_NOT_OK | ...*/
    unsigned int transfer_flags;
    /* (in) associated data buffer */
    void *transfer_buffer;
    /* (in) dma addr for transfer_buffer */
    dma_addr_t transfer_dma;

    /* (in) scatter gather buffer list */
    struct scatterlist *sg;
    /* (internal) mapped sg entries */
    int num_mapped_sgs;
    /* (in) number of entries in the sg list */
    int num_sgs;
    /* (in) data buffer length */
    u32 transfer_buffer_length;
    /* (return) actual transfer length */
    u32 actual_length;
    /* (in) setup packet (control only) */
    unsigned char *setup_packet;
    /* (in) dma addr for setup_packet */
    dma_addr_t setup_dma;
    /* (modify) start frame (ISO) */
    int start_frame;
    /* (in) number of ISO packets */
    int number_of_packets;
    /* (modify) transfer interval (INT/ISO) */
    int interval;
    /* (return) number of ISO errors */
    int error_count;
    /* (in) context for completion */
    void *context;
    /* (in) completion routine */
    usb_complete_t complete;
    /* (in) ISO ONLY */
    struct usb_iso_packet_descriptor iso_frame_desc[0];
};
```

其中transfer_flags有如下选择：
```c
/*!
 * report short reads as errors. 
 * 从IN端点读到的数据, 若 < wMaxPacketSize, 认为错误 
 */
#define URB_SHORT_NOT_OK                0x0001
                     
/* iso-only; use the first unexpired slot in the schedule */
#define URB_ISO_ASAP                    0x0002         
            
/* urb->transfer_dma valid on submit. 即无需再次映射DMA, 驱动已完成此操作 */
#define URB_NO_TRANSFER_DMA_MAP         0x0004                
     
/* UHCI-specific */
#define URB_NO_FSBR                     0x0020  
                   
/* Finish bulk OUT with short packet */
#define URB_ZERO_PACKET                 0x0040  
                   
/* HINT: no non-error interrupt needed. urb完成后, complete函数不会被立即调用 */
#define URB_NO_INTERRUPT                0x0080    
                 
/* Free transfer buffer with the URB */
#define URB_FREE_BUFFER                 0x0100     
                
/* Transfer from device to host */
#define URB_DIR_IN                      0x0200                     
#define URB_DIR_OUT                     0
```

usb的内容十分庞杂，这里提取几个重要的函数接口稍作说明。
1）拼接管道号
```c
#define usb_rcvintpipe(dev, endpoint)   \
            ((PIPE_INTERRUPT << 30) | __create_pipe(dev, endpoint) | USB_DIR_IN)

/* 其中 */
#define PIPE_ISOCHRONOUS             0
#define PIPE_INTERRUPT               1
#define PIPE_CONTROL                 2
#define PIPE_BULK                    3

#define USB_DIR_OUT                  0                   /* to device */
#define USB_DIR_IN                   0x80                /* to host */

#define usb_pipein(pipe)            ((pipe) & USB_DIR_IN)
#define usb_pipeout(pipe)           (!usb_pipein(pipe))
```

管道（pipe）其实就是一个编号，可以将宏usb_rcvintpipe翻译成汉字：
```c
(传输方式 << 30) + (端点地址 << 15) + (设备号 << 8) + 传输方向
```

2）获取数据包size
```c
static inline __u16 usb_maxpacket(struct usb_device *udev, int pipe, int is_out);
```

3）分配缓存区
```c
void *usb_alloc_coherent(struct usb_device *dev, size_t size, gfp_t mem_flags, dma_addr_t *dma);
```

4）释放缓存区
```c
void usb_free_coherent(struct usb_device *dev, size_t size, void *addr, dma_addr_t dma);
```

5）分配urb
```c
struct urb *usb_alloc_urb(int iso_packets, gfp_t mem_flags);
```

6）释放urb
```c
void usb_free_urb(struct urb *urb);
```

7）保存私有变量
```c
static inline void usb_set_intfdata(struct usb_interface *intf, void *data);
```

8）取出私有变量
```c
static inline void *usb_get_intfdata(struct usb_interface *intf);
```

9）中断传输：初始化urb
```c
/*!
 * @brief   初始化为中断传输
 * @param   urb: usb数据帧, 由usb_alloc_urb分配得到
 * @param   dev: usb设备, 若为接口驱动, 从interface_to_usbdev(intf)获取 ===> 
 *                          to_usb_device(intf->dev.parent);
 * @param   pipe: 管道号, usb_rcvintpipe: 
 *                          (1 << 30) | (endpoint->bEndpointAddress << 15) | 
 *                          (dev-> devnum << 8) | USB_DIR_IN
 * @param   transfer_buffer: 传输缓冲区, 由usb_alloc_coherent分配得到
 * @param   buffer_length: 由usb_maxpacket返回, 本质是endpoint->wMaxPacketSize. 
 *                          注意buffer_lenth不得大于transfer_buffer的长度
 * @param   complete_fn: 中断处理函数(本质是一个轮询中断, 或者定时中断), 
 *                          usb_fill_int_urb类似于request_irq
 * @param   context: 私有变量地址, 传递给中断处理函数
 * @param   interval: 中断时间间隔, 填充endpoint->bInterval即可
 * 
 * @note    本质就是填充urb的各个成员; 
 *          complete_fn会在usb控制器中断的tasklet中被回调, 上文已经说过了
 */
static inline void usb_fill_int_urb(struct urb *urb, struct usb_device *dev, 
                                    unsigned int pipe, void *transfer_buffer,
                                    int buffer_length, usb_complete_t complete_fn, 
                                    void *context, int interval);

/* 其中 */
typedef void (*usb_complete_t)(struct urb *urb);
```

这是一个中断传输的初始化函数；其他几种传输方式也都对应一个（不一定非要调用这个函数，自己填充urb结构体也不错）。

10）控制传输：初始化urb
```c
static inline void usb_fill_control_urb(struct urb *urb, struct usb_device *dev, 
                                    unsigned int pipe, unsigned char *setup_packet,
                                    void *transfer_buffer, int buffer_length, 
                                    usb_complete_t complete_fn, void *context)
```

11）批量传输：初始化urb
```c
static inline void usb_fill_bulk_urb(struct urb *urb, struct usb_device *dev, 
                                    unsigned int pipe, void *transfer_buffer,
                                    int buffer_length, 
                                    usb_complete_t complete_fn, void *context);
```

12）提交urb
```c
int usb_submit_urb(struct urb *urb, gfp_t mem_flags);
```

13）结束urb
```c
/* 只有urb执行完成后才能返回, 内部调用wait_event, 会引起睡眠. 需注意其使用场合 */
void usb_kill_urb(struct urb *urb);
/* 立即返回, 不会引起睡眠. 可在中断中使用 */
int usb_unlink_urb(struct urb *urb);
```

既然有了函数接口，直接看示例便能大概清楚它们的用法了。根据内核自带的鼠标和键盘的例子，稍微改改，提供个简单例程。

1）鼠标 <drivers/hid/usbhid/usbmouse.c>
```c
#define MOUSE_DATA_NUMBER                   8
#define MOUSE_KEY_MASK(val, nr)             (!!(((val) >> (nr)) & 0x01))

struct template_hid {
    char *name;

    struct usb_device *usb_dev;
    struct input_dev *input;
    struct urb *urb;

    signed char *buf;
    int size;

    dma_addr_t data_dma;
};

void template_mouse_handler(struct urb *urb)
{
    struct template_hid *priv;
    int ret;

    priv = (struct template_hid *)urb->context;
    if (IS_ERR_OR_NULL(priv))
        goto out;

    if (urb->status)
        goto out;

    input_report_key(priv->input, BTN_LEFT,   MOUSE_KEY_MASK(priv->buf[0], 0));
    input_report_key(priv->input, BTN_RIGHT,  MOUSE_KEY_MASK(priv->buf[0], 1));
    input_report_key(priv->input, BTN_MIDDLE, MOUSE_KEY_MASK(priv->buf[0], 2));
    input_report_key(priv->input, BTN_SIDE,   MOUSE_KEY_MASK(priv->buf[0], 3));
    input_report_key(priv->input, BTN_EXTRA,  MOUSE_KEY_MASK(priv->buf[0], 4));

    input_report_rel(priv->input, REL_X, priv->buf[1]);
    input_report_rel(priv->input, REL_Y, priv->buf[2]);
    input_report_rel(priv->input, REL_WHEEL, priv->buf[3]);

    input_sync(priv->input);

out:
    ret = usb_submit_urb(priv->urb, GFP_ATOMIC);
    if (ret)
        dev_err(&priv->usb_dev->dev, "template mouse recv urb error!\n");
}

int template_open(struct input_dev *dev)
{
    struct template_hid *priv;
    int ret;

    priv = (struct template_hid *)input_get_drvdata(dev);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    priv->urb->dev = priv->usb_dev;

    ret = usb_submit_urb(priv->urb, GFP_KERNEL);
    return ret ? (-EIO) : 0;
}

void template_close(struct input_dev *dev)
{
    struct template_hid *priv;

    priv = (struct template_hid *)input_get_drvdata(dev);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;
    
    usb_kill_urb(priv->urb);
    priv->urb->dev = NULL;
}

static int template_probe(struct usb_interface *intf, const struct usb_device_id *id)
{
    struct usb_host_interface *h_intf;
    struct usb_device *usbdev;
    struct usb_endpoint_descriptor *ep;
    struct template_hid *priv;
    int pipe;
    int ret;

    /* usbdev = container_of(h_intf->dev.parent, typeof(*dev), dev) */
    usbdev = interface_to_usbdev(intf);

    /* 当前运行的接口 */
    h_intf = intf->cur_altsetting;
    ep = &h_intf->endpoint[0].desc;

    /* 中断传输, 鼠标只有一个输入端点 */
    if (h_intf->desc.bNumEndpoints != 1)
        return -ENODEV;

    /* 必须为输入端点 */
    if (!usb_endpoint_is_int_in(ep))
        return -ENODEV;

    priv = (struct template_hid *)
                devm_kzalloc(sizeof(struct template_hid), GFP_KERNEL);
    if (IS_ERR(priv))
        return PTR_ERR;

    priv->usb_dev = usbdev;
    pipe = usb_rcvintpipe(priv->usb_dev, ep);
    priv->size = usb_maxpacket(priv->usb_dev, pipe, usb_pipeout(pipe));
    priv->size = priv->size < MOUSE_DATA_NUMBER ? priv->size : MOUSE_DATA_NUMBER;

    /* 申请buffer, 数据包将存储于此 */
    priv->buf = usb_alloc_coherent(priv->usb_dev, 
                            priv->size, GFP_ATOMIC, &priv->data_dma);
    if (IS_ERR(priv->buf))
        return -ENOMEM;

    /* 申请urb */
    priv->urb = usb_alloc_urb(0, GFP_KERNEL);
    if (IS_ERR(priv->urb)) {
        ret = PTR_ERR(priv->urb);
        goto out1;
    }

    /* 初始化urb */
    usb_fill_int_urb(priv->urb, priv->usb_dev, pipe, 
            priv->buf, priv->size, template_mouse_handler, priv, ep->bInterval);

    /* 手动填充其他成员 */
    priv->urb->transfer_flags |= URB_NO_TRANSFER_DMA_MAP;
    priv->urb->transfer_dma = priv->data_dma;

    priv->input = input_allocate_device();
    if (IS_ERR(priv->input)) {
        ret = PTR_ERR;
        goto out2;
    }

    /* 鼠标事件类型: 按键(KEY), 坐标(REL) */
    priv->input->evbit[0] = BIT_MASK(EV_KEY) | BIT_MASK(EV_REL);
    /* 鼠标键: 左键, 右键, 中键, 侧键, 其他键 */
    priv->input->keybit[BIT_WORD(BTN_MOUSE)] = (BIT_MASK(BTN_LEFT) | 
                            BIT_MASK(BTN_RIGHT) | BIT_MASK(BTN_MIDDLE) |
                            BIT_MASK(BTN_SIDE)  | BIT_MASK(BTN_EXTRA));
    /* 相对坐标: x, y, 滚轮 */
    priv->input->relbit[0] = (BIT_MASK(REL_X) | BIT_MASK(REL_Y) | BIT_MASK(REL_WHEEL));

    priv->input->name = "template";
    priv->input->phy = "/input0";
    priv->input->id.bus = BUS_USB;
    priv->input->dev.parent = &intf->dev;
    priv->input->open = template_open;
    priv->input->close = template_close;

    ret = input_register_device(priv->input);
    if (ret < 0)
        goto out3;

    input_set_drvdata(priv->input, priv);
    usb_set_intfdata(intf, priv);

    return 0;

out3:
    input_free_device(priv->input);
out2:
    usb_free_urb(priv->urb);
out1:
    usb_free_coherent(priv->usb_dev, priv->size, priv->buf, &priv->data_dma);

    return ret;
}

static int template_remove(struct usb_interface *intf)
{
    struct template_hid *priv;

    priv = (struct template_hid *)usb_get_intfdata(intf);

    input_unregister_device(priv->input);
    input_free_device(priv->input);
    usb_free_urb(priv->urb);
    usb_free_coherent(priv->usb_dev, priv->size, priv->buf, &priv->data_dma);
    kfree(priv);

    usb_set_intfdata(intf, NULL);

    return 0;
}

static struct usb_device_id usb_template_idtable[] = {
    { 
        USB_INTERFACE_INFO(USB_INTERFACE_CLASS_HID, 
                           USB_INTERFACE_SUBCLASS_BOOT, 
                           USB_INTERFACE_PROTOCOL_MOUSE) 
    },
    {}
};

/* 热插拔定义; 另外, 接口驱动不匹配设备树, 指定of_device_id毫无用处 */
MODULE_DEVICE_TABLE(usb, usb_template_idtable);

static struct usb_driver template_driver = {
    .probe = template_probe,
    .disconnect = template_remove,

    .id_table = usb_template_idtable,
    .drvwrap = {
        .driver = {
            .name = "template",
        },
    },
};

static int __init template_init(void)
{
    return usb_register(&template_driver);
}

static void __exit template_exit(void)
{
    usb_deregister(&template_driver);
}

module_init(template_init);
module_exit(template_exit);
```

2）键盘 <drivers/hid/usbhid/usbkbd.c>
除id_table定义的协议不同外，其他注册方法与鼠标基本一样。

```c
static struct usb_device_id usb_template_idtable[] = {
    { USB_INTERFACE_INFO(USB_INTERFACE_CLASS_HID, 
                         USB_INTERFACE_SUBCLASS_BOOT, 
                         USB_INTERFACE_PROTOCOL_KEYBOARD) },
    {}
};
```
