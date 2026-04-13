<h1 align="center">第9章 Linux固件配置</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 固件结构](#1-固件结构)
  - [1.1. am4378](#11-am4378)
  - [1.2. zynq7010](#12-zynq7010)
  - [1.3. rk3588s](#13-rk3588s)
- [2. Kconfig](#2-kconfig)
- [3. 镜像制作](#3-镜像制作)
  - [3.1. rootfs](#31-rootfs)
  - [3.2. kernel](#32-kernel)
  - [3.3. dtb](#33-dtb)
  - [3.4. uboot](#34-uboot)
  - [3.5. 其他](#35-其他)
    - [3.5.1. PetaLinux](#351-petalinux)
- [4. 系统烧录与启动](#4-系统烧录与启动)
  - [4.1. SD启动卡制作](#41-sd启动卡制作)
  - [4.2. uboot启动](#42-uboot启动)
  - [4.3. 镜像更新：flash](#43-镜像更新flash)
  - [4.4. 镜像更新：mmc](#44-镜像更新mmc)

-----------------------------------------------------------------------------
从本章开始，我们进入到Linux的研究和应用阶段，事先在此声明，全文内所引用的Linux内核，如无特殊说明，默认版本均为4.1.15，现在大多数功能出现在4.2之后，或4.1之前的，可能存在函数名称、使用上的差异，而与本文所引用的代码产生矛盾。如要保证引用代码与内核源码一致，请使用Linux4.1.15。部分代码可能引用其他版本的源码，文中会做特别标注。
本文关于Linux源码的研究不针对任何任何芯片和单板，如要对某一芯片（寄存器地址、电气特性等）做进一步了解，请移步该芯片数据手册；如要对某一型号单板（外设资源、引脚分布等）有专门应用场合，需联系板厂提供硬件资料。

-----------------------------------------------------------------------------
#### 1. 固件结构
##### 1.1. am4378
    （敬请期待）

##### 1.2. zynq7010
    （敬请期待）

##### 1.3. rk3588s
    （敬请期待）

-----------------------------------------------------------------------------
#### 2. Kconfig
buildroot、uboot、linux，乃至rt-thread都可以通过menuconfig进行配置，但我们之前并未细细追究，只是配置完后编译镜像就草草了事，却不曾关注最终配置的是什么，对我们的代码又有什么妙用。
menuconfig只是一个界面，它各个菜单和选项都来自于本章的主角——Kconfig。
先来个示例开开眼（“#”表示注释）：
```shell
mainmenu "U-Boot $UBOOTVERSION Configuration"

config UBOOTVERSION
    string
    option env="UBOOTVERSION"

# Allow defaults in arch-specific code to override any given here
source "arch/Kconfig"

menu "General setup"

config LOCALVERSION
    string "Local version - append to U-Boot release"
    help
      Append an extra string to the end of your U-Boot version.

config LOCALVERSION_AUTO
    bool "Automatically append version information to the version string"
    default y
    help
      This will try to automatically determine if the current tree is a
      release tree by looking for Git tags that belong to the current
      top of tree revision.

config SYS_MALLOC_F
    bool "Enable malloc() pool before relocation"
    default y if DM
    help
      Before relocation, memory is very limited on mf needed.

config SYS_MALLOC_F_LEN
    hex "Size of malloc() pool before relocation"
    depends on SYS_MALLOC_F
    default 0x400
    help
      Before relocation, memory is very limited on many platforms. 

menuconfig EXPERT
    bool "Configure standard U-Boot features (expert users)"
    default y
    help
      This option allows certain base U-Boot options and settings
      to be disabled or tweaked. 

if EXPERT
    config SYS_MALLOC_CLEAR_ON_INIT
    bool "Init with zeros the memory reserved for malloc (slow)"
    default y
    help
      This setting is enabled by default.
endif
endmenu    # General setup

menu "Boot images"

config SUPPORT_SPL
    bool

config SPL
    bool
    depends on SUPPORT_SPL
    prompt "Enable SPL"
    help
      If you want to build SPL as well as the normal image, say Y.

menu "SPL Media Loading Support"
    depends on SPL

source "common/spl/Kconfig"

endmenu

config SPL_DFU_SUPPORT
    bool "Enable SPL with DFU to load binaries to memory device"
    depends on USB
    help
      Currently the SPL does not have capability to load the
      binaries or boot images to boot devices like ram,eMMC,SPI,etc.

choice
    bool "DFU device selection"
    depends on SPL_DFU_SUPPORT

config SPL_DFU_RAM
    bool "RAM device"
    depends on SPL_DFU_SUPPORT
    help
     select RAM/DDR memory device for loading binary images
     (u-boot/kernel) to the selected device partition using
     DFU and execute the u-boot/kernel from RAM.

endchoice

config SYS_CLK_FREQ
    depends on ARC || ARCH_SUNXI
    int "CPU clock frequency"
    help
      TODO: Move CONFIG_SYS_CLK_FREQ for all the architecture

endmenu    # Boot images
```

help是帮助信息，在menuconfig界面敲“/”可以查看它们；忽略掉这些帮助信息，不需要管它们写了什么，反正对我们的源代码用处不大。
前面这段代码最终生成如下菜单（假设uboot版本为2016.05，则UBOOTVERSION将被解析为：2016.05）：
```shell
                            U-Boot 2016.05 Configuration
                    
    Architecture select (ARM architecture) --->

    ARM architecture --->
        ---> ...
        ---> Target select (AM43XX SOC)
        ---> Support rain_am437x
        ---> ...

    General setup --->
        ---> () Local version - append to U-Boot release
        ---> [*] Automatically append version information to the version string
        ---> [*] Enable malloc() pool before relocation
        ---> (0x400) Size of malloc() pool before relocation
        ---> [*] Configure standard U-Boot features (expert users)
            ---> [*] Init with zeros the memory reserved for malloc (slow)

    Boot images --->
        ---> [*] Enable SPL
        ---> SPL Media Loading Support
            ---> [ ] SPL Support for loading next stage from UART
            ---> [ ] SPL Support for loading next stage from SD/MMC/eMMC
            ---> ...
        ---> [*] Enable SPL with DFU to load binaries to memory device
            ---> DFU device selection (RAW device)
```

逐个拆解一下。
1）mainmenu
主菜单，大标题名称。如：
```shell
mainmenu "U-Boot 2016.05 Configuration"
```

2）source
调用其它Kconfig，如：
```shell
source "arch/Kconfig"
```

如果被调用的Kconfig也有菜单项，也将一并显示，如“Architecture select”、“ARM architecture”，都来源于arch/Kconfig。

3）变量类型
```shell
类型            作用
------------------------------------
string      可输入字符串数据
bool        二值变量, 只能为y和n
tristate    值只能为y, m, n
```

4）help
```shell
显示帮助信息。在menuconfig界面敲下“/”可查看当前config的help。
```

5）comment
插入注释，如：
```shell
comment "Generic NAND options"
```

6）menu/endmenu
menu用于生成菜单，endmenu表示菜单结束。如：
```shell
menu "General setup"
```

将创建一个菜单项“General setup”，由于没有上级菜单，该菜单项显示在主界面，即大标题mainmenu之下。
```shell
                            U-Boot 2016.05 Configuration

    Architecture select (ARM architecture) --->
    ARM architecture --->
    General setup --->
    Boot images --->
    ...
```

7）config
表示配置项，同时也作为“.config”文件的配置宏名称，如:
```shell
menu "General setup"

config LOCALVERSION
    string "Local version - append to U-Boot release"

endmenu
```

配置项位于menu “General setup”下方，是它的子菜单项。可用于输入字符串，作为uboot的版本。
```shell
                        General setup
    () Local version - append to U-Boot release
```

假设输入v1.01，则相当于：
```c
#define CONFIG_LOCALVERSION         "v1.01"
```

8）defualt
默认值，如“default y”表示默认值为y。如：
```shell
config SYS_MALLOC_F
    bool "Enable malloc() pool before relocation"
    default y

config SYS_MALLOC_F_LEN
    hex "Size of malloc() pool before relocation"
    default 0x400
```

相当于：
```c
#define CONFIG_SYS_MALLOC_F        1
#define CONFIG_SYS_MALLOC_F_LEN    0x400
```

如果是在Makefile：
```Makefile
CONFIG_SYS_MALLOC_F=y
CONFIG_SYS_MALLOC_F_LEN=0x400
```

9）menuconfig
带选项的菜单：既是菜单，亦是配置项，是menu和config的合体。比如：
```shell
menuconfig EXPERT
    bool "Configure standard U-Boot features (expert users)"
    default y
```

界面显示时就会带上选项[*]，可选“y”或“n”。
```shell
    [*] Configure standard U-Boot features (expert users) --->
```

10）if/endif
设置隐藏菜单。还是前面那个菜单配置项EXPERT，它的子配置项为：
```shell
menuconfig EXPERT
    bool "Configure standard U-Boot features (expert users)"
    default y

if EXPERT
    config SYS_MALLOC_CLEAR_ON_INIT
    bool "Init with zeros the memory reserved for malloc (slow)"
    default y
endif
```

当EXPERT未配置时，if条件不满足，配置项SYS_MALLOC_CLEAR_ON_INIT被隐藏；仅EXPERT配置时才开放。
即，如果EXPERT设置成“y”，菜单显示是这样的：
```shell
    --- Configure standard U-Boot features (expert users)
    [*]     Init with zeros the memory reserved for malloc (slow)
```

但如果设置成“n”，子配置项“Init with zeros ……”就会消失：
```shell
    --- Configure standard U-Boot features (expert users)

```

11）choice
bool和trisate，只能用键盘敲“y”、“m”、“n”，可以用来做判断题；string和hex，只能用键盘输入字符串和数字，可以做填空题；至于menu，顶多菜单一层套一层，实际充当的是“试卷题目”这个角色，而我们的第一大题：选择题却还没有登场。
看看界面中的一套选择题，架构选择：
```shell
    ( ) ARC architecture
    (X) ARM architecture
    ( ) AVR32 architecture
    ...
```

Kconfig使用choice来生成选项，比如前面这个选架构，到了代码就变成了：
```shell
choice
    prompt "Architecture select"
    default SANDBOX
    
config ARC
    bool "ARC architecture"
    ...
    
config ARM
    bool "ARM architecture"
    ...
    
endchoice
```

choice下的所有config，最终只能选择一个。

12）select、depends on
下面这个例子：
```shell
config SUPPORT_SPL
    bool

config SPL
    bool
    depends on SUPPORT_SPL
    prompt "Enable SPL"
    help
      If you want to build SPL as well as the normal image, say Y.

menu "SPL Media Loading Support"
    depends on SPL
```

SUPPORT_SPL是一个配置项，但它没有prompt属性，无法在界面上显示，也就是不可配置，即固定投入。SPL是一个bool可选的配置，它这里使用了一句:
```shell
depends on SUPPORT_SPL
```

表示依赖于SUPPORT_SPL，只有SUPPORT_SPL配置的情况下，SPL才允许被配置。这跟前面的if隐藏菜单的功能十分像。还有菜单“SPL Media Loading Support”，若SPL未配置，该菜单也将被直接隐藏。被隐藏的菜单或配置项，默认配置结果为“退出”。
换个例子：
```shell
config HAVE_GENERIC_BOARD
    bool

config SYS_GENERIC_BOARD
    bool
    depends on HAVE_GENERIC_BOARD

choice
    prompt "Architecture select"
    default SANDBOX

config ARM
    bool "ARM architecture"
    select CREATE_ARCH_SYMLINK
    select HAVE_PRIVATE_LIBGCC if !ARM64
    select HAVE_GENERIC_BOARD
    select SYS_GENERIC_BOARD
    select SUPPORT_OF_CONTROL

endchoice
```

你会发现SYS_GENERIC_BOARD依赖于HAVE_GENERIC_BOARD，当后者退出时，配置项HAVE_GENERIC_BOARD是会被直接隐藏，用户无法配置的；但下面的ARM却不需要依赖谁，可以被配置，其中有一条是：
```shell
    select HAVE_GENERIC_BOARD
    select SYS_GENERIC_BOARD
```

select即“选择”，是“依赖于”的反义，它可以选择让某个配置项被动投入配置。一旦用户配置了ARM，将连带着HAVE_PRIVATE_LIBGCC、HAVE_GENERIC_BOARD、SYS_GENERIC_BOARD等一起投入配置。

-----------------------------------------------------------------------------
#### 3. 镜像制作
##### 3.1. rootfs
1）官网下载最新长期支持版本的buildroot源码：https://buildroot.org/；
2）打开可视化界面：make menuconfig，选择需要的配置。以下给予参考。

以am4378为例，ARM Cortex-A9架构（若是别的架构，那就修改一下架构和交叉编译器路径即可，根文件系统与硬件无关，配置完全可以通用）。
```shell
   1) Target options
            Target Architecture:                        ARM (little endian)
            Target Binary Format:                       ELF
            Target Architecture Variant:                cortex-A9
            [*] Enable NEON SIMD extension support:     [*]
            [*] Enable VFP extension support:           [*]                     # 若不勾选VFP, 则ABI无法选择EABIhf
            Target ABI:                                 EABIhf
            Floating point strategy:                    VFPv3-D16               # 或者 NEON/VFPv4, ...
            ARM instruction set:                        ARM
            
   2) Build options
            [默认配置即可, 不必修改]
            
   3) Toolchain
            Toolchain type:                             External toolchain
            Toolchain:                                  Custom toolchain
            Toolchain origin:                           Pre-installed toolchain
            Toolchain path:                             /usr/local/arm/gcc-linaro-5.3-2016.02-x86_64_arm-linux-gnueabihf
            Toolchain prefix:                           $(ARCH)-linux-gnueabihf 
            External toolchain gcc version:             5.x
            External toolchain kernel headers series:   4.1.x
            External toolchain C library:               glibc/eglibc
            [*] Toolchain has SSP support? (NEW)        [*]
            [*] Toolchain has RPC support? (NEW)        [*]
            [*] Toolchain has C++ support?              [*]
            [*] Enable MMU support (NEW)                [*]
            
    4) System configuration
            System hostname:                            rain-linux-am437x
            System banner:                              Welcome to Rain Linux System
            Init system:                                BusyBox
            /dev management:                            Dynamic using devtmpfs + mdev
            [*] Enable root login with password (NEW)   [*]
                    Root password:                      RainLinux1237
                    
    5) Filesystem images
            [*] cpio the root filesystem(for use ....)  [*]
                    Compression method:                 gzip
            [*] tar the root filesystem                 [*]
                    Compression method:                 gzip
                    
            <若使用MMC, 需配置:>
            [*] ext2/3/4 root filesystem                [*]
                    ext2/3/4 variant:                   ext4
            <若使用NAND, 需配置:>
            [*] ubi image containing an ubifs root filesystem
            

    6) Kernel
            [ ] Linux Kernel                            [ ]
            
    7) Target packages
            [常用的包, 可以按需添加; 或者不添加]
            
    7) Bootloaders
            [ ] U-Boot                                  [ ]

```

按照前面的一系列配置，选择“保存”到“configs/template_defconfig”，这里的template_defconfig是保存的配置文件的名字，随意命名，此处仅做示例。
在buildroot源码路径下选择导入配置：“make template_defconfig”，然后使用“make”编译整份buildroot源码，此时在output/build路径下将生成“busybox-xxx”文件夹（xxx表示busybox的版本号，如：busybox-1.35.0），因为配置buildroot时选择了busybox，故还需对busybox进行配置：“make busybox-menuconfig”。以下是配置参考：
```shell
    1) Settings
            [ ] Build static binary (no shared libs)
            [*] vi-style line editing commands
            [*] Support Unicode
            [*]     Check $LC_ALL, $LC_CTYPE and $LANG environment variables
            
    2) Linux Module Utilities
            [ ] Simplified modutils
            [*] depmod (26 kb)
            
    3) Linux System Utilities
            [*] mdev (16 kb)
            [*]     Support /etc/mdev.conf
            [*]         Support subdirs/symlinks
            [*]             Support regular expressions substitutions ....
            [*]         Support command execution at device addtion/removal
            [*]     Support loading of firmware
            
            [*] mkfs.ext2 (10 kb)
            [*] mkfs.vfat (7.2 kb)
            
            [*] mount (23 kb)
            [*]     Support mounting NFS file systems on Linux < 2.6.23         # 重要! 用于NFS挂载
            [*]     Support mounting CIFS/SMB file systems
            [*]     Support lots of -o flags
            [*]     Support /etc/fstab and -a (mount all)
            [*]          Support -T <alt_fstab>
```

从这些配置选项也能看出，busybox才是我们真正意义的根文件系统。
设置完毕后，exit退出，然后保存；保存后可将busybox文件夹路径下的.config拷贝一份到buildroot/configs路径下，重命名为template_busybox_defcofig（make clean时，会将output/build下的busybox文件夹全部删光，故为保存配置，请将.config复制到output文件夹外面!）。
最后先通过“make busybox”编译busybox，再单独输入“make”命令重新编译buildroot，结束后可在output/image文件夹得到最终的rootfs.tar、rootfs.tar.gz、rootfs.cpio.gz等文件。

根文件系统编译时一些可能出现的问题：
```
1> 编译过程中提示版本不对: Incorrect selection of kernel headers: expected 4.1.x, got 4.0.x
   解决: 修改version.h, 路径位于
    "/usr/local/arm/gcc-linaro-5.3-2016.02-x86_64_arm-linux-gnueabihf/arm-linux-gnueabihf/libc/usr/include/linux"
         #define LINUX_VERSION_CODE     0x40100        /* 修改宏指定的版本为4.1.0 */

2> 若编译过程中发生错误, 建议先make clean后, 再试一次
```

##### 3.2. kernel
内核源码的头文件基本都在以下三个文件中，阅读源码时可以选择包含它们：
```c
include
arch/arm/include
arch/arm/include/generated
```

内核源码需编译以获得系统镜像，如zImage、image.bin等。Linux的顶层Makefile定义了两个变量，一个叫ARCH，另一个叫CROSS_COMPILE，前者指明CPU架构，后者表示编译工具链。故编译时应给Makefile提供这两个变量的值，不然可能会使用默认的架构和编译器，导致编译失败。
```shell
make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf-
```

make可以指定多核一起编译，加快编译速度。比如指定12个核同时编译：
```shell
make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- -j12
```

和根文件系统一样，Linux内核也可以通过menuconfig进行配置，并最终生成一个配置文件.config，也可以自定义命名为template_defconfig，当linux编译时，会解析.config的内容，生成两个文件：autoconf.h和auto.conf，前者内容都是宏定义，可被C语言文件包含，后者内容则以y、m、n这一类赋值写法为主，用于Makefile。
假如.config文件中有个定义：
```Makefile
CONFIG_AAAAA = y                # 编译进内核
CONFIG_BBBBB = m                # 编译为模块
CONFIG_CCCCC = n                # 不编译
```

那么在auto.conf中也会有：
```Makefile
CONFIG_AAAAA = y                # 编译进内核
CONFIG_BBBBB = m                # 编译为模块
CONFIG_CCCCC = n                # 不编译
```

而autoconf.h则定义为：
```c
#define CONFIG_AAAAA            1
#define CONFIG_BBBBB            1
#define CONFIG_CCCCC            0
```

对于C语言文件，使用条件编译“if (CONFIG_AAAAA == 1)“即可选择性编译所需代码；对于Makefile，由“obj-$(CONFIG_AAAAA)”选择直接编译到内核镜像还是编译成模块, 或者不编译。形如：
```Makefile
# $(CONFIG_AAAAA) = y, obj-y表示将xxx.o编译进内核, 与zImage合为一体
obj-$(CONFIG_AAAAA) += xxx.o

# $(CONFIG_BBBBB) = m, obj-m将xxx.o编译成模块xxx.ko
obj-$(CONFIG_BBBBB) += xxx.o

# 扩展: 多个.c文件编译成一个模块
# 方法1:
obj-m    += xxx.o
xxx-objs := a.o b.o
# 方法2:
xxx-y    := a.o b.o             # 将a.c、b.c等多个文件合成编译为xxx.o
obj-m    += xxx.o               # 将xxx.o编译成模块xxx.ko
```

这种写法在之前Makefile一章中已有过介绍，当时使用的是变量OBJS和SRC_DIRS，各个子文件夹下所有的.o和文件夹通过这两个变量传给公共Makefile.build文件，由该文件解析变量值，如果SRC_DIRS不为空，则进入更下层的文件夹，又将OBJS编译，与下级目录的built-in.o合并为一个更大的built-in.o，逐层往上，最终得到TARGET。
Linux内核统一用obj-y来充当OBJS和SRC_DIRS两个角色，区分文件和文件夹的方法就是判断是不是以“/”结尾：
```Makefile
obj-y += 123.o                  # 不带'/'结尾, 是一个文件
obj-y += 456/                   # 以'/'结尾, 是一个文件夹
```

在Linux内核源码路劲下打开终端，输入：
```shell
make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- menuconfig
```

打开menuconfig主菜单界面如下：
```shell
            Linux/arm 4.9.69 Kernel Configuration

    General setup --->
    [*] Enable loadable module support --->
    [*] Enable the block layer --->
        System Type --->
        Bus support --->
    
    ...
```

此时所有默认的配置选项都来自于.config，看左上角可知。但实际上，谁也不知道.config是对应哪个CPU，又怎么能轻易拿来用？在内核源码“arch/arm/configs”路径下存放着众多CPU的配置文件，可以对号入座，选择对应型号的配置文件当做基础模板。
比如ti的四核处理器am4378，可以选择tisdk_am437x-evm_defconfig，终端将其导入：
```shell
make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- tisdk_am437x-evm_defconfig
```

结果就是.config的内容被新文件替换：
```shell
# 
# configuration written to .config
# 
```

##### 3.3. dtb
还需要一个设备树文件，其用途和原理可在后续篇章中了解。

这里记录一个小小问题：
设备树“make dtbs“编译出错，dt-bindings/clock/下的头文件找不到，可设置软连接：
```shell
cd arch/arm/boot/dts/include/
rm dt-bindings
ln -s ../../../../../include/dt-bindings
```

##### 3.4. uboot
uboot源码集成了多种芯片、单板的bootloader代码，而芯片的启动初始化基本都已由芯片厂商写好，唯独单板各异。uboot需要依靠几个重要的宏来区分芯片和单板，按条件编译对应芯片和单板的源文件——即任何时候只有一块芯片、一块单板的相关源文件可以参与编译。
这几个宏可以通过写配置的方式赋值，格式为：
```Makefile
# 指定编译架构路径, arch/<arch>
CONFIG_SYS_ARCH="arch" 

# 指定编译cpu路径, arch/<arch>/cpu/<cpu>
CONFIG_SYS_CPU="cpu"

# 指定编译soc路径, arch/<arch>/cpu/<cpu>/<soc>
CONFIG_SYS_SOC="soc"

# 指定编译board路径, board/<vendor>/common/
CONFIG_SYS_VENDOR="vendor"

# 指定编译board路径, board/<board>/; 若定义了CONFIG_SYS_VENDOR, 则编译board/<vendor>/<board>/
CONFIG_SYS_BOARD="board"

# 指定包含头文件, include/configs/<target>.h
CONFIG_SYS_CONFIG_NAME="target"
```

如：
```Makefile
# 指定编译架构路径, arch/arm
CONFIG_SYS_ARCH="arm"

# 指定编译cpu路径, arch/arm/cpu/armv7
CONFIG_SYS_CPU="armv7"

# 指定编译soc路径, arch/arm/cpu/armv7/mx6
CONFIG_SYS_SOC="mx6"

# 指定编译board路径, board/freescale/common/
CONFIG_SYS_VENDOR="freescale"

# 指定编译board路径, board/freescale/rain_imx6ull_board/, 包括.c文件及Makefile
# "obj-y += rain_imx6ull_board.o"
CONFIG_SYS_BOARD="rain_imx6ull_board"

# 指定包含头文件, include/configs/rain_imx6ull_config.h
CONFIG_SYS_CONFIG_NAME="rain_imx6ull_config"
```

从以上的配置可知，uboot移植需要修改或新增的文件/文件夹为：
- 1）头文件：include/configs/rain_imx6ull_config.h，可设置uboot启动参数bootargs、bootcmd、芯片或单板源文件所需的宏，如CPU频率、寄存器设置等；头文件需被include/config.h包含：#include <configs/rain_imx6ull_config.h>；
- 2）单板文件夹：在“board/freescale/”路径下新建文件夹“rain_imx6ull”（名字随意，只要uboot能找到该文件夹即可），内含Makefile和Kconfig， 后者指定SYS_VENDOR、SYS_BOARD、SYS_CONFIG_NAME，且需条件编译“TARGET_RAIN_IMX6ULL”作为前提。如：
```shell
if TARGET_RAIN_IMX6ULL

config SYS_BOARD
    default "rain_imx6ull_board"

config SYS_VENDOR
    default "freescale"

config SYS_CONFIG_NAME
    default "rain_imx6ull "

endif
```

要执行要该Kconfig，需在其上层（arch/arm/cpu/armv7/Kconfig）进行引用，如：
```shell
source "board/freescale/rain_imx6ull/Kconfig"
```

SYS_ARCH、SYS_CPU是架构相关，明显是由arch/arm/cpu/armv7/Kconfig自己来指定，而SYS_SOC是芯片配置，需要引用“arch/arm/cpu/armv7/mx6”；这些工作都由arch/arm/cpu/armv7/Kconfig来完成——架构、芯片、单板，三者缺一不可。
当然，我们还有一个TARGET_RAIN_IMX6ULL（rain是笔者名字中“雨”的英译，并无其他特别意思），要令其为1，需在上层Kconfig中增加一个配置选项；可以在架构相关的Kconfig（arch/arm/cpu/armv7/Kconfig）中添加，也可以在芯片相关的Kconfig（arch/arm/cpu/armv7/mx6/Kconfig）中添加（config TARGET_RAIN_IMX6ULL），当然后者最佳，当我们在menuconfig中选择了mx6芯片配置后，将自动展开隐藏菜单TARGET_RAIN_IMX6ULL。
最后重新make menuconfig，在“ARM architecture”中选中“Support xxx”（xxx为“config TARGET_RAIN_IMX6ULL”设置bool类型时的名称），即可导入以上配置。
以am4378为例，一个推荐的menuconfig配置如下（SPL根据实际需要选择，zynq和imx6ull不需要配置，am437x则需勾选此项）：
```shell
    1) Boot media
            [*] Support for booting from SD/EMMC
        
    2) SPL/TPL
            [*] Enable SPL
                [ ] Only use malloc_simple functions in the SPL
                [*] Enable SDRAM location for SPL stack
                (0x82000000) SDRAM location for SPL stack
                [*] Support Flattened Image Tree
                (SERIAL1,CONS_INDEX=1) Extra Options (DEPRECATED)
                [*] Enable SPL loading U-Boot as a FIT
        
    3) Command line interface
            Memory commands --->
                [ ] eeprom - EEPROM subsystem
            Device access commands --->
                [ ] i2c
                
    4) Device Tree Control
            (rain-am437x-board) Default Device Tree for DT control
            (rain-am437x-board) List of device tree files to include for DT control
            
    5) Device Drivers
            MMC Host controller Support --->
                [ ] Enable MMC controllers using Driver Model
            Serial drivers --->
                [ ] Enable an early debug UART for debugging
```

##### 3.5. 其他
###### 3.5.1. PetaLinux
这是Xilinx的一次性编译镜像的SDK组件，集成uboot、内核和根文件系统。编译过程如下：
```shell
假设: 工程名为 petalinux_boot
      .hdf文件位于petalinux_boot根路径下
      
1> 环境变量: source /opt/pkg/petalinux/2018.3/settings.sh
2> 首次创建工程: petalinux --type project --template zynq --name petalinux_boot 
3> 进入工程: cd petalinux_boot
4> 导入硬件(system.hdf): petalinux-config --get-hw-description=.
5> 工具配置(首次创建需执行此步骤, 后续只需要第4步即可): petalinux-config
6> 内核配置: petalinux-config -c kernel
7> 设备树  : system_user.dtsi
8> 编译工程: petalinux-build
9> 文件打包(生成BOOT.bin): petalinux-package --boot --fsbl ./images/linux/zynq_fsbl.elf --u-boot --fpga --kernel --force

其他:
1> 根文件系统配置: petalinux-config -c rootfs
2> 生成应用程序:   petalinux-create --type apps --template c --name AppDemo
3> 编译应用程序:   petalinux-build -c AppDemo
4> 生成驱动程序:   petalinux-create --type modules --name DrvDemo_0
5> 编译驱动程序:   petalinux-build -c DrvDemo_0
6> 编译uboot:     petalinux-build -c uboot
6> 编译内核:       petalinux-build -c kernel
7> 编译根文件:     petalinux-build -c rootfs
```

若执行petalinux-config出错，可用如下方法解决：
```shell
报错: 
    ERROR: Failed to menu config project component 
    ERROR: Failed to config project.
    ERROR: Get hw description Failed!.

查看工程路径下./build/config.log, 显示:
    error while loading shared libraries: libncursesw.so.5: cannot open shared object file: No such file or directory

解决方法:
    sudo apt install apt-file
    sudo apt-file update
    sudo apt-file find libncurses.so.5
    sudo apt install libncurses5
```

petalinux最终将编译出image.ub文件，手动打包为BOOT.bin后，将其拷贝到启动卡，即可启动uboot和内核。
也可以手工制作，不使用petalinux的编译步骤。如下：
```shell
uboot、rootfs由petalinux编译生成, 后续无需再修改
当需要添加驱动程序至内核时, kernel需更新 ===> petalinux编译太慢, 需要灵活地编译生成内核镜像zImage;
当需要添加驱动程序对应的硬件接口时, dtb需更新  ===> petalinux编译太慢, 需要灵活地编译生成设备树文件dtb;
在petalinux中, BOOT.bin可由uboot、fsbl、rootfs、image.ub、fpga打包生成, 而
image.ub = 根文件系统rootfs + Linux镜像文件zImage + 设备树.dtb
image.ub除使用petalinux-build得到之外, 也可借助工具mkimage, 使用方法如下:

1> 安装工具: sudo apt install u-boot-tools

2> 从petalinux工程路径"build/tmp/deploy/images/plnx-zynq7"下拷贝fitImage文件:
    fitImage-its-petalinux-user-image-plnx-zynq7-4.14-xilinx-v2018.3+gitAUTOINC+eeab73d120-r0-20221110132501.its
    随意更名为fitImage.its, 检查fitImage.it中关于linux镜像(kernel)、设备树文件(fdt)和根文件系统(ramdisk)的路径描述, 根据实际路径修改.
    注意: kernel应由linux.bin改为zImage, compression也应由gzip改为none

3> fitImage.its文件中ramdisk指定的rootfs文件:
    petalinux-user-image-plnx-zynq7.cpio.gz
    路径基本就是之前fitImage.its所在的路径, 即"build/tmp/deploy/images/plnx-zynq7"; 注意petalinux-user-image-plnx-zynq7.cpio.gz实际是软连接, 拷贝前需右键查看属性, 找出其真身

4> 终端输入命令, 生成image.ub: mkimage -f fitImage.its image.ub
5> 使用petalinux-package打包生成BOOT.bin:
    petalinux-package --boot --fsbl ./images/linux/zynq_fsbl.elf --u-boot --fpga --kernel --force
```

-----------------------------------------------------------------------------
#### 4. 系统烧录与启动
##### 4.1. SD启动卡制作
双分区，FAT32 + ext4：
```shell
1> 插入sd卡, ls /dev ===> 假设sd卡设备节点为/dev/sda /dev/sda1

2> 应先删除原有分区, 并重新划分扇区:
    umount /dev/sda*
    sudo fdisk /dev/sda
    
    1) 进入sd卡命令模式:
        01#: 输入"p", 获得当前sd卡的分区表
        02#: 输入"d", 删除当前分区(删除后若再输入"d", 会提示当前已无分区)

    2) 首先创建引导分区, 用于镜像启动:
        03#: 输入"n", 创建分区, 并显示"p"、"e"两个选项
        04#: 输入"p", 设置为主分区(primary)
        05#: 输入"1", 分区号设为1
        06#: 输入"2048", 第一个扇区(First sector)号为默认的2048
        07#: 输入"+128M", 最后一个扇区(Last sector)号设为128M <即最后一个扇区相对第一个扇区偏移128M, 所以也就是本分区的总大小: 128MB> <此处128M仅为举例, 可按实际需求赋值>
        08#: 输入"t", 选择当前分区1
        09#: 输入"c", 设置所选分区的类型为"W95 FAT32(LBA)"
        10#: 输入"a", 设为引导分区

    3) 再创建第二个分区:
        11#: 输入"n", 创建分区, 并显示"p"、"e"两个选项
        12#: 输入"p", 设置为主分区(primary)
        13#: 输入"2", 分区号设为2; 或者设为默认 ---> 直接回车, 不输入任何值
        14#: 直接回车, 第一个扇区(First sector)号设为默认
        15#: 直接回车, 最后一个扇区(Last sector)号设为默认, 意味着本分区总大小也为默认 ---> 即等于剩余sd卡的空间大小
        16#: 输入"p", 获得当前sd卡的分区表, 可看到新创建的分区信息
        17#: 输入"w", 分区信息写入到sd卡, 完成创建; 命令模式随之退出
        
3> 格式化分区
    sudo mkfs.vfat -F 32 -n boot /dev/sda1 : 格式化为FAT32分区并命名为boot
    sudo mkfs.ext4 -L root /dev/sda2     : 格式化为ext4分区并命名为root

4> sd卡制作完毕
```

##### 4.2. uboot启动
应先清楚MMC和DDR的概念，MMC为存储设备，包括SD卡、EMMC等，类似于电脑的硬盘；DDR为动态随机存储器，掉电不保存，本质上为RAM（DRAM），即电脑的内存条。
uboot的作用之一，即初始化DRAM，并将镜像文件、设备树文件从MMC设备中拷贝到DRAM，然后加载DRAM上的镜像文件，启动内核。下文中的各种地址（如0x8000000、0x2000000），如无特殊说明，指的都是芯片对DRAM物理地址映射后得到的虚拟地址 ，本质上也是DRAM的地址。有关uboot的内部原理及初始化流程可详见后续章节《BootLoader》，本章仅介绍使用方法。
uboot支持如下命令：
```shell
1>, reset: 重启uboot

2>, bootm: 启动内核, 如bootm 0x8000000, 从内存地址0x8000000启动内核; 启动前需把内核镜像uImage存放到指定的内存地址; Usage: bootm addr [initrd:size] fdt
    bootz: 启动内核, 如bootz 0x8000000, 从内存地址0x8000000启动内核; 启动前需把内核镜像zImage存放到指定的内存地址; Usage: bootz addr [initrd:size] fdt
        <若没有initrd文件, 可使用'-'代替, 即: bootz addr - fdt>
        <0x8000000指DRAM的地址, 使用前应现将镜像文件拷贝到DRAM的0x8000000地址处; 若还有设备树(假设已拷贝到DRAM地址0x8300000处), 则: bootz 0x8000000 - 0x8300000>
    boot:  启动linux

3>, printenv: 打印所有环境变量的值
4>, bootdelay: uboot启动后, 计时多少秒后自动执行环境变量; 修改bootdelay: 如setenv bootdelay 5, 设为5秒
5>, bootargs: 提供给内核的启动参数语句
6>, setenv: 设置/修改/删除环境变量的值: 如setenv kernel_image zImage, 令kernel_image = zImage
7>, saveenv: 保存环境变量, 环境变量修改后必须执行此命令才可以保存, 否则重启后环境变量就会恢复原来
8>, loadb: 用于从UART串口线下载文件到板上内存里; Usage: loadb [addr] [baud波特率]
    loadx、loady: 同loadb

9>, md: 查看内存地址上的值
        md.b 0x2000000 100: 从内存地址0x2000000开始, 查看0x100个字节并输出值
        md.w 0x2000000 100: 从内存地址0x2000000开始, 查看0x100个半字并输出值
        md.l 0x2000000 100: 从内存地址0x2000000开始, 查看0x100个字并输出值
10>, mw: 修改内存地址上的值, Usage: mw [.b, .w, .l] address value
11>, go: 执行指定内存地址上的指令, Usage: go address, 如: go 0x2000000

12>, mmc: sd/mmc接口设备(sd卡、emmc)操作命令, 按扇区操作
        mmc list: 列出所有的mmc设备信息
        mmc part: 列出当前mmc设备的分区信息
        mmc dev:  查看当前的mmc设备是第几个
        mmc erase <blk> <cnt>: mmc设备从第blk个扇区开始清零, 共清除cnt个扇区大小
        mmc read <addr> <blk> <cnt>: mmc设备从第blk个扇区开始, 共读出cnt个扇区到内存地址addr上
        mmc write <addr> <blk> <cnt>: 将内存地址addr上的数据写入到mmc设备的第blk个扇区, 共写入cnt个扇区

13>, ext4ls: 查看存储设备的ext2/3/4分区中的内容, 如: ext4ls mmc 0:2, 查看第0个存储设备的第2个分区
14>, ext4load: 从ext2/3/4分区里读出文件到指定的内存地址, 如: ext4load mmc 0:2 0x2000000 /123.txt, 从第0个存储设备的第2个分区的根目录读出123.txt文件到内存地址0x2000000

13>, fatls: 查看存储设备的fat分区中的内容, 如: fatls mmc 0:1, 查看第0个存储设备的第1个分区
14>, fatload: 从fat分区里读出文件到指定的内存地址, 如: fatload mmc 0:1 0x2000000 /zImage, 从第0个存储设备的第1个分区的根目录读出zImage文件到内存地址0x2000000
15>, fatwrite: 将内存上的数据存储到fat分区的一个文件里, 如: fatwrite mmc 0:1 0x2000000 /note.txt 0x75, 将内存地址0x2000000开始的0x75个字节数据写入到第0个设备的第1个分区中的note.txt文件

16>, load: 效果同fatload、ext4load, 适配FAT和EXT文件系统, 常用于将mmc某分区中的文件拷贝到DRAM的某个地址中, 如load mmc 0:1 0x2000000 zImage, 即将mmc0设备1分区的zImage传给DRAM地址0x2000000
17>, save: 效果同fatwrite, 适配FAT和EXT文件系统, 常用于将DRAM的某个地址中的数据拷贝到mmc某分区的文件中, 如: load mmc 0:1 0x2000000 note.txt 0x75, 不多解释

18>, bootcmd: 环境变量命令语句, boot启动linux时即执行此命令中的语句
19>, run: 执行指定的环境变量中的语句, 如run bootcmd, 执行环境变量bootcmd中的语句
20>, bdinfo: 显示单板信息
21>, version: 查看uboot版本
22>, ls: 效果同ext4ls、fatls, 适配FAT和EXT文件系统, 用法相同; 如: ls mmc 0:1, 不多解释
23>, cp: 数据拷贝, 用于将DRAM中的数据从一段内存拷贝到另一段内存中; Usage: cp [.b, .w, .l] from_addr to_addr size, 如: cp.l 0x8000 0x8100 0x10, 从0x8000拷贝到0x8100, 长度为0x10个内存块(0x10 * 4 = 64字节)
24>, cmp: 数据比较, 用于比较DRAM中的两段地址的数据是否相等; Usage: cmp [.b, .w, .l] addr1 addr2 size, 如: cmp.l 0x8000 0x8100 0x10, 比较0x8000和0x8100的数据是否相等, 比较长度为0x10个内存块(0x10 * 4 = 64字节)

25>, sf read:  QSPI FLASH读操作, 如: sf read  0x82000000 0x10000 0x20000, 将FLASH中偏移地址为0x10000、长度为0x20000的数据读入(拷贝)到内存地址0x82000000中
26>, sf write: QSPI FLASH写操作, 如: sf write 0x82000000 0x10000 0x20000, 将内存中地址为0x82000000、长度为0x20000的数据写入(拷贝)到FLASH偏移地址为0x10000处
27>, sf erase: QSPI FLASH擦除操作, flash在使用前应先擦除; 如: sf erase 0x0 0x300000, 擦除FLASH中偏移地址为0, 长度为0x300000的区域
28>, sf probe: 检测SPI NOR flash: 在使用write和read操作前一定要先执行检测命令, 如: sf probe 2:0, 选中第2个flash, 并使CS片选信号拉低(spi有片选线)
```

uboot网络配置：
```shell
setenv ipaddr 192.168.253.201     # 主板ip
setenv ethaddr 00:04:9f:04:d2:35  # MAC
setenv gatewayip 192.168.253.001  # 网关
setenv netmask 255.255.255.0      # 子网掩码
setenv serverip 192.168.253.231   # 服务器ip
saveenv
```

1）ZYNQ启动过程（bit、zImage、dtb、BOOT.bin均放在SD卡同一目录下<FAT32分区>，在uboot命令行依次输入如下命令）：
```shell
setenv bitstream_load_address 0x100000
setenv bitstream_image Zynq_Block_wrapper.bit
setenv bitstream_size 0x300000
setenv kernel_image zImage
setenv devicetree_image system-top.dtb

setenv sdboot 'if mmcinfo; then run uenvboot; echo Copying Linux from SD to RAM... && load mmc 0 ${bitstream_load_address} ${bitstream_image} && fpga loadb 0 ${bitstream_load_address} ${bitstream_size} && load mmc 0 ${kernel_load_address} ${kernel_image} && load mmc 0 ${devicetree_load_address} ${devicetree_image} && bootz ${kernel_load_address} - ${devicetree_load_address}; fi'

run sdboot
```

其中，mmc 0等同于“mmc 0:1”，即：mmc 0默认表示第1个分区。
首先指定各个文件（内核、设备树、比特流）的名称和起始地址、大小，再保存加载命令到“sdboot”脚本中（下次启动时可以直接运行脚本，无需再次输入这一大堆命令），最后运行脚本，启动内核。
需要注意，ZYNQ的bitstream文件存在文件头，若使用Xilinx SDK打包成BOOT.bin，无需理会这一点；若是在uboot中单独加载bit文件，需注意bit文件头的处理。
```shell
fpga load:  用于加载已去掉文件头的bitstream文件
fpga loadb: 用于加载未去掉文件头的bitstream文件; Usage: fpga loadb [dev] [addr] [size]
```

2）QSPI FLASH启动uboot（仅供参考）：
```shell
setenv kernel_qspi_address 0x800000
setenv devicetree_qspi_address 0xC00000

setenv qspiboot 'echo Copying Linux from QSPI flash to RAM… && sf probe && sf read ${kernel_load_address} ${kernel_qspi_address} ${kernel_size} && sf read ${devicetree_load_address} ${devicetree_qspi_address} ${devicetree_size} && bootz ${kernel_load_address} - ${devicetree_load_address}'

run qspiboot
```

3）AM4378启动内核
启动相关文件（MLO/FSBL、u-boot.bin/u-boot.img、zImage、xxxxx.dtb）放到SD卡boot分区（FAT32）；rootfs.tar.gz解压至SD卡root分区（ext4）：
```shell
sudo tar -xzvf rootfs.tar.gz -C /media/$(users)/root/
```

启动命令和ZYNQ类似：
```shell
setenv kernel_image zImage
setenv devicetree_image board-am437x-develop.dtb
setenv kernel_load_addr 0x80800000
setenv dtb_load_addr 0x83000000

setenv bootargs 'console=ttyS0,115200 root=/dev/mmcblk0p2 rw rootwait'
setenv sdboot 'if mmcinfo; then load mmc 0 ${kernel_load_addr} ${kernel_image} && load mmc 0 ${dtb_load_addr} ${devicetree_image} && bootz ${kernel_load_addr} - ${dtb_load_addr}; fi'

saveenv
run sdboot
```

##### 4.3. 镜像更新：flash
前提是芯片支持从QSPI FLASH启动，如ZYNQ。
```shell
观察设备树文件, 分区1用于启动uboot, 分区3用于启动内核;
先准备BOOT.bin、image.ub文件, 可存放于SD卡, 或通过nfs传到根文件目录中;

擦除flash设备: flash_erase /dev/mtd0 0 0        # 0 0 表示擦除整个分区
拷贝至flash中: flashcp BOOT.bin /dev/mtd0
擦除flash设备: flash_erase /dev/mtd2 0 0        # 0 0 表示擦除整个分区
拷贝至flash中: flashcp image.ub /dev/mtd2
```

##### 4.4. 镜像更新：mmc
一种比较快捷的方法，直接将mmc分区挂载到/boot路径，然后替换掉里面的镜像、设备树文件。比如：
```shell
mount /dev/mmcblk1p1 /boot                      # 仅举例, 应按实际分区挂载
...                                             # 使用cp命令拷贝最新镜像更新
umount /dev/mmcblk1p1
reboot                                          # 重启生效
```
