<h1 align="center">第17章 BootLoader</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 简介](#1-简介)
- [2. spl（MLO）与uboot](#2-splmlo与uboot)
  - [2.1. Makefile.spl](#21-makefilespl)
  - [2.2. uboot](#22-uboot)
- [3. start.S](#3-starts)
  - [3.1. \_start](#31-_start)
  - [3.2. cpu\_init\_cp15](#32-cpu_init_cp15)
- [4. board\_init\_f](#4-board_init_f)
  - [4.1. global\_data](#41-global_data)
  - [4.2. lowlevel\_init](#42-lowlevel_init)
- [5. relocate\_code](#5-relocate_code)
- [6. board\_init\_r](#6-board_init_r)
- [7. 内核启动](#7-内核启动)
  - [7.1. bootm](#71-bootm)
  - [7.2. bootm\_start](#72-bootm_start)
  - [7.3. bootm\_load\_os](#73-bootm_load_os)
  - [7.4. do\_bootm\_linux](#74-do_bootm_linux)

-----------------------------------------------------------------------------
#### 1. 简介
BootLoader，即系统上电时的启动引导阶段，一般用于简单初始化必要的硬件（时钟、DDR、串口等），并加载系统内核镜像到内存。当系统启动后，BootLoader将失去作用，退居二线。
uboot是众多BootLoader中比较热门的一种，它的地位就好像Linux在操作系统领域的位置。看一个三星s3c6410的uboot启动过程：
```
阶段1:
    iROM<BLO>: 初始化时钟和看门狗;

阶段2:
    从mmc设备中取bootloader的头4k数据<譬如u-boot.bin的头4kb数据>, 加载到片内RAM(加载过程由阶段一的iROM实现);
    并判断是否在DRAM中<判断过程由bootloader的头4kb程序实现>, 若不是, 这4k的程序将会初始化片外RAM<DRAM/SDRAM>;

阶段3:
    将mmc设备的bootloader全部加载到片外RAM, 并从片内RAM跳转到片外RAM入口处; 
    此时同样判断是否已在DRAM中<判断过程由bootloader的头4kb程序实现>, 若是, 则偏移到4kb开始的地址入口处;

阶段4:
    执行bootloader程序, bootloader主要用于初始化串口, 液晶, 命令行等简单功能;

阶段5:
    将OS镜像加载到片外RAM, 同时跳转到镜像入口处, 启动操作系统
```

又或者将bootloader的头4kb数据单独拿出来，做成一个bootloader的bootloader，叫做spl。于是，启动过程变为： blo -> spl -> uboot -> kernel。
比如三星s5pv210：
```
阶段1:
    iROM<BLO>: 初始化时钟和看门狗;

阶段2:
    从mmc设备中取u-boot-spl.bin, 加载到片内RAM(加载过程由阶段一的iROM实现), u-boot-spl.bin将同时初始化片外RAM;

阶段3:
    将mmc设备的bootloader程序<u-boot.bin>加载到片外RAM, 并从片内RAM跳转到片外RAM入口处;

阶段4:
    执行bootloader程序, bootloader主要用于初始化串口, 液晶, 命令行等简单功能;

阶段5:
    将OS镜像加载到片外RAM, 同时跳转到镜像入口处, 启动操作系统
```

直接使用u-boot-spl.bin代替了u-boot.bin的头4kb数据。
u-boot和u-boot.bin都是u-boot编译生成的最终可执行文件，u-boot文件包含各种调试信息，一般有几MB；u-boot.bin为u-boot的精简版，不含调试信息，也不包括注释，代码紧凑，一般作为烧录到芯片的最终文件。
要分析u-boot，首先要看链接脚本uboot.lds。直接将其整理成图（以下各段由低地址往高地址增加，start.o地址最低，它也是u-boot.bin的起始地址）：
```
    _start  |----------------| ---> __image_copy_start
            |    start.o     |
            |----------------|
            |   *(.text)     |
            |                |
            |----------------|
            |  *(.rodata)    |
            |----------------|
            |   *(.data)     |
            |----------------| ---> __u_boot_cmd_start
            | *(.u_boot_cmd) |
            |----------------| ---> __u_boot_cmd_end, __image_copy_end, __rel_dyn_start
            |    *(.rel)     |
            |----------------| ---> __rel_dyn_end, __dynsym_start
            |  *(.dynsym)    |
    _end    |----------------|
            | *(.mmutable)   |
            |----------------| ---> __bss_start
            |    *(.bss)     |
            |                |
            |----------------| ---> __bss_end

_bss_start_ofs:      .word __bss_start - _start
_image_copy_end_ofs: .word __image_copy_end - _start
_end_ofs:            .word _end - _start
_bss_end_ofs:        .word __bss_end - _start           @ 即上图中整个范围区域
_rel_dyn_start_ofs:  .word __rel_dyn_start - _start
_rel_dyn_end_ofs:    .word __rel_dyn_end - _start
_dynsym_start_ofs:   .word __dynsym_start - _start
```

uboot需关注的文件（以armv7-A9架构，am437x芯片为例）：
```shell
arch/arm/lib/vectors.S
arch/arm/cpu/armv7/start.S
arch/arm/cpu/armv7/lowlevel_init.S
arch/arm/lib/crt0.S
board/ti/board_am437x
board/ti/common/board_detect.c
include/configs/board_am437x_develop.h
include/config.h
include/generated/audoconf.h
arch/arm/cpu/armv7/am33xx/board.c
common/spl/spl.c
common/board_f.c
arch/arm/lib/relocate.S
common/board_r.c
common/bootm.c
```

大部分文件名都不带“am437x”，它们是uboot的通用文件，跟你用哪一款处理器、哪一块单板没有关系。真正有关系的只有3个：
```
芯片/单板功能配置的头文件: include/configs/board_am437x_develop.h;
芯片相关的源文件: arch/arm/cpu/armv7/am33xx/board.c;
单板相关的源文件: board/ti/board_am437x/*
```

以SPL + Uboot结构为例，梳理一下它们的启动过程。

-----------------------------------------------------------------------------
#### 2. spl（MLO）与uboot
相关入口及其所在文件路径（以am4378为例）：
```c
/* disable interrupts (FIQ and IRQ), set the cpu to SVC32 mode */
reset: arch/arm/cpu/armv7/start.s

/*!
 * setup CP15 registers(cache, MMU, TLBs), 
 * Invalidate L1 I/D, 
 * disable MMU stuff and caches 
 */
cpu_init_cp15: arch/arm/cpu/armv7/start.s

/* go setup pll,mux,memory */
cpu_init_crit: arch/arm/cpu/armv7/start.s

/* Setup a temporary stack, Set up global data */
lowlevel_init: arch/arm/cpu/armv7/lowlevel_init.s    

/*!
 * watchdog_disable
 * timer_init
 * set_uart_mux_conf
 * setup_clocks_for_console
 * uart_soft_reset
 * preloader_console_init
 * rtc32k_enable
 * 
 */
s_init: arch/arm/cpu/armv7/am33xx/board.c            

/* Set up initial C runtime environment and call board_init_f */
_main: arch/arm/lib/crt0.s                           

/* prcm_init, sdram_init */
board_init_f: arch/arm/cpu/armv7/am33xx/board.c      

/*!
 * spl_xxx_load_image :根据不同的启动方式加载u-boot镜像
 * jump_to_image_no_args:进入u-boot代码运行 
 */
board_init_r: common/spl/spl.c 
```

关于board_init_f，在“common/spl/spl.c”中有相同定义，但类型为弱函数（__weak）， 故会被“arch/arm/cpu/armv7/am33xx/board.c”中的board_init_f覆盖。“scripts/Makefile.spl”文件中（顶层Makefile使用make -f Makefile.spl对其调用，作为SPL的编译依据）有u-boot-spl.bin的依赖说明（部分来自于“include arch/arm/Makefile”）。
相较于spl，uboot涉及的文件就少了一些：
```c
/* Set up initial C runtime environment and call board_init_f */
reset: arch/arm/cpu/armv7/start.s

/* 调用init_sequence数组中的函数, 完成早期初始化 */
board_init_f: common/board_f.c

/* 代码重定位 */
relocate_code: arch/arm/lib/relocate.S

/* enable_caches */
board_init_r: common/board_r.c

/* 根据配置初始化各种外设 */
board_init: board/ti/am335x/board.c

/* 控制台循环, 读取用户命令 */
main_loop: common/main.c
```

##### 2.1. Makefile.spl
SPL的链接脚本为“spl/u-boot-spl.lds”，它实际是由CONFIG_SPL_LDSCRIPT拷贝而来：“$(CPUDIR)/omap-common/u-boot-spl.lds”。
- 1）config.mk
```Makefile
# ARCH: "arm" ===> arm, 即获取双引号中的内容; CONFIG_SYS_ARCH来自于auto.conf, 下同
ARCH := $(CONFIG_SYS_ARCH:"%"=%)                        
# CPU: "armv7" ===> armv7
CPU := $(CONFIG_SYS_CPU:"%"=%)                          
ifdef CONFIG_SPL_BUILD
ifdef CONFIG_TEGRA
CPU := arm720t
endif
endif
# BOARD: "rain_am437x" ===> rain_am437x
BOARD := $(CONFIG_SYS_BOARD:"%"=%)                      
ifneq ($(CONFIG_SYS_VENDOR),)
# VENDOR: "ti" ===> ti
VENDOR := $(CONFIG_SYS_VENDOR:"%"=%)                    
endif
ifneq ($(CONFIG_SYS_SOC),)
# SOC: "am33xx" ===> am33xx
SOC := $(CONFIG_SYS_SOC:"%"=%)                          
endif
```

- 2）arch/arm/Makefile
```Makefile
# arch/arm/cpu/armv7/start.o
head-y := arch/arm/cpu/$(CPU)/start.o   
                
# 所有以"arch/arm/mach-"名字开头的文件夹; 
# 有些版本的am33xx文件夹会放在arch/arm/mach-omap2路径下
machdirs := $(patsubst %,arch/arm/mach-%/,$(machine-y)) 
libs-y += $(machdirs)

# arch/arm/cpu/armv7 */
libs-y += arch/arm/cpu/$(CPU)/                          

# 在arch/arm/cpu/armv7/Makefile中有:
# "obj-$(if $(filter am33xx,$(SOC)),y) += am33xx/", 
# 故选中arch/arm/cpu/armv7/am33xx文件夹
libs-y += arch/arm/cpu/
libs-y += arch/arm/lib/
```

- 3）scripts/Makefile.spl
```Makefile
# 包含头文件"include/config/auto.conf", 
# 此文件由board_am437x_develop_defconfig或.config文件自动生成
-include include/config/auto.conf               

# spl/include/autoconf.mk
-include $(obj)/include/autoconf.mk                     
# srctree := ., 即uboot源码所在路径
include $(srctree)/config.mk                            
# 包含arch/arm/Makefile
include $(srctree)/arch/$(ARCH)/Makefile                

# 宏"CONFIG_SPL_BUILD"在这里定义
KBUILD_CPPFLAGS += -DCONFIG_SPL_BUILD                   
ifeq ($(CONFIG_TPL_BUILD),y)
KBUILD_CPPFLAGS += -DCONFIG_TPL_BUILD
endif

ifeq ($(CONFIG_TPL_BUILD),y)
SPL_BIN := u-boot-tpl
else
# 定义: SPL_BIN ===> u-boot-spl
SPL_BIN := u-boot-spl                                   
endif

HAVE_VENDOR_COMMON_LIB = $(if $(wildcard $(srctree)/board/$(VENDOR)/common/Makefile),y,n)

# board/rain_am437x, 此文件夹不存在; board/VENDOR: board/ti, 此文件夹存在
libs-y += $(if $(BOARDDIR),board/$(BOARDDIR)/)          
libs-$(HAVE_VENDOR_COMMON_LIB) += board/$(VENDOR)/common/
libs-$(CONFIG_SPL_FRAMEWORK) += common/spl/
libs-y += common/init/
libs-$(CONFIG_SPL_LIBCOMMON_SUPPORT) += common/ cmd/
libs-$(CONFIG_SPL_LIBDISK_SUPPORT) += disk/
libs-y += drivers/
libs-y += dts/
libs-y += fs/
libs-$(CONFIG_SPL_LIBGENERIC_SUPPORT) += lib/
libs-$(CONFIG_SPL_POST_MEM_SUPPORT) += post/drivers/
libs-$(CONFIG_SPL_NET_SUPPORT) += net/

# 增加前缀, obj := ./spl, 重新生成路径; 比如start.o, 最终路径是:
# ./spl/arch/arm/cpu/armv7/start.o
head-y := $(addprefix $(obj)/,$(head-y))           
# addprefix, 用于增加前缀"obj/", libs-y生成的.o文件将全部挪至"obj/"(即"spl/")路径下
libs-y := $(addprefix $(obj)/,$(libs-y))           
u-boot-spl-dirs := $(patsubst %/,%,$(filter %/, $(libs-y)))

# u-boot-spl-dirs过滤"/"后成为libs-y; 而libs-y改成built-in.o
libs-y := $(patsubst %/, %/built-in.o, $(libs-y))       
# start.o
u-boot-spl-init := $(head-y)                            
# build-in.o: 某个文件夹下所有.o文件的集合
u-boot-spl-main := $(libs-y)                            

# Linker Script
# 宏"CONFIG_SPL_LDSCRIPT"被定义于board_am437x_develop.h, 
# ="$(CPUDIR)/omap-common/u-boot-spl.lds"
ifdef CONFIG_SPL_LDSCRIPT                               
# need to strip off double quotes
LDSCRIPT := $(addprefix $(srctree)/,$(CONFIG_SPL_LDSCRIPT:"%"=%))
endif

ifeq ($(wildcard $(LDSCRIPT)),)
    LDSCRIPT := $(srctree)/board/$(BOARDDIR)/u-boot-spl.lds
endif
ifeq ($(wildcard $(LDSCRIPT)),)
    LDSCRIPT := $(srctree)/$(CPUDIR)/u-boot-spl.lds
endif
ifeq ($(wildcard $(LDSCRIPT)),)
    LDSCRIPT := $(srctree)/arch/$(ARCH)/cpu/u-boot-spl.lds
endif
ifeq ($(wildcard $(LDSCRIPT)),)
$(error could not find linker script)
endif

LDFLAGS_$(SPL_BIN) += -T u-boot-spl.lds $(LDFLAGS_FINAL)
# 若CONFIG_SPL_TEXT_BASE有定义, 重新指定链接地址: -Ttext $(CONFIG_SPL_TEXT_BASE)
ifneq ($(CONFIG_SPL_TEXT_BASE),)                        
LDFLAGS_$(SPL_BIN) += -Ttext $(CONFIG_SPL_TEXT_BASE)
endif

# spl/u-boot-spl文件依赖于start.o、built-in.o和spl/u-boot-spl.lds
$(obj)/$(SPL_BIN): $(u-boot-spl-init) $(u-boot-spl-main) $(obj)/u-boot-spl.lds FORCE
    $(call if_changed,u-boot-spl)

# start.o和built-in.o依赖于u-boot-spl-dirs
$(sort $(u-boot-spl-init) $(u-boot-spl-main)): $(u-boot-spl-dirs)

# u-boot-spl-dirs(各种文件夹)作为目标, 每个文件夹下都执行一次"$(Q)$(MAKE) $(build)=$@"
PHONY += $(u-boot-spl-dirs)         

# Q: 静默编译选项, 可能为Q = @, 也可能为空; 
# MAKE即make; build即"-f scripts/Makefile.build obj"
# 展开, 如: @make -f scripts/Makefile.build obj=arch/arm/cpu/armv7/am33xx, 
# 生成build-in.o
$(u-boot-spl-dirs):                                     
    $(Q)$(MAKE) $(build)=$@
```

##### 2.2. uboot
uboot的链接脚本为“arch/arm/cpu/u-boot.lds”，Makefile的框架与spl基本一样。这里贴一下需要的依赖文件：
```Makefile
ifeq ($(autoconf_is_old),)
include config.mk
include arch/$(ARCH)/Makefile
endif

HAVE_VENDOR_COMMON_LIB = $(if $(wildcard $(srctree)/board/$(VENDOR)/common/Makefile),y,n)

libs-y += lib/
libs-$(HAVE_VENDOR_COMMON_LIB) += board/$(VENDOR)/common/
libs-$(CONFIG_OF_EMBED) += dts/
libs-y += fs/
libs-y += net/
libs-y += disk/
libs-y += drivers/
libs-y += drivers/dma/
libs-y += drivers/gpio/
libs-y += drivers/i2c/
libs-y += drivers/mmc/
libs-y += drivers/mtd/
libs-$(CONFIG_CMD_NAND) += drivers/mtd/nand/
libs-y += drivers/mtd/onenand/
libs-$(CONFIG_CMD_UBI) += drivers/mtd/ubi/
libs-y += drivers/mtd/spi/
libs-y += drivers/net/
libs-y += drivers/net/phy/
libs-y += drivers/pci/
libs-y += drivers/power/ \
drivers/power/fuel_gauge/ \
drivers/power/mfd/ \
drivers/power/pmic/ \
drivers/power/battery/ \
drivers/power/regulator/
libs-y += drivers/spi/
libs-$(CONFIG_FMAN_ENET) += drivers/net/fm/
libs-$(CONFIG_SYS_FSL_DDR) += drivers/ddr/fsl/
libs-$(CONFIG_ALTERA_SDRAM) += drivers/ddr/altera/
libs-y += drivers/serial/
libs-y += drivers/usb/dwc3/
libs-y += drivers/usb/common/
libs-y += drivers/usb/emul/
libs-y += drivers/usb/eth/
libs-y += drivers/usb/gadget/
libs-y += drivers/usb/gadget/udc/
libs-y += drivers/usb/host/
libs-y += drivers/usb/musb/
libs-y += drivers/usb/musb-new/
libs-y += drivers/usb/phy/
libs-y += drivers/usb/ulpi/
libs-y += drivers/usb/common/
libs-y += cmd/
libs-y += common/
libs-$(CONFIG_API) += api/
libs-$(CONFIG_HAS_POST) += post/
libs-y += test/
libs-y += test/dm/
libs-$(CONFIG_UT_ENV) += test/env/

libs-y += $(if $(BOARDDIR),board/$(BOARDDIR)/)

libs-y := $(sort $(libs-y))

u-boot-dirs := $(patsubst %/,%,$(filter %/, $(libs-y))) tools examples

u-boot-alldirs := $(sort $(u-boot-dirs) $(patsubst %/,%,$(filter %/, $(libs-))))

libs-y := $(patsubst %/, %/built-in.o, $(libs-y))

u-boot-init := $(head-y)
u-boot-main := $(libs-y)
```

虽然uboot的顶层Makefile同样会包含“arch/$(ARCH)/Makefile”，即 “arch/arm/cpu/armv7/am33xx”，但不会执行到am33xx/board.c中的board_init_f， 因为它还有个条件编译：
```c
#ifdef CONFIG_SPL_BUILD
```

只有Makefile.spl才赋予宏CONFIG_SPL_BUILD，这样就保证了仅在SPL中执行（head-y为SPL和uboot共用，start.s中通过判断CONFIG_SPL_BUILD来区分）。

-----------------------------------------------------------------------------
#### 3. start.S
先熟悉一些通用操作：
```nasm
/*!
 * 失能i-cache:
 * boot阶段RAM未区分数据段和代码段, i-cache无法通过代码段识别代码. 
 * 根据ARM手册, 无论写什么值, 都可以使i-cache无效 
 *
 * invalidate: i-cache的有效位使能/失能, 当设置为失能时, CPU将不会从i-cache中读写; 
 * flush, 清空i-cache中的所有数据, 数据太多时, 速度较慢, 不划算; 
 * disable/enable, 同invalidate
 */
mcr p15, 0, r0, c7, c5, 0    

/*! 
 * DSB: 数据同步屏障, 类似DMB
 * (对于多核处理器而言, 多核访问同一块内存;
 * 当某个核修改内存的数据后, cache可能还没有更新 ===>
 * 其它核仍然沿用旧数据, 导致各核数据不统一. 故需要数据同步)
 */
mcr p15, 0, r0, c7, c10, 4

/*!
 * ISB: 指令同步屏障, 用于流水线清空; 如: 清空[译码]和[取指]的内容
 * DMB: 数据存储器隔离. DMB指令保证: 
 *      仅当所有在它前面的存储器访问操作都执行完毕后, 才提交在它后面的存储器访问操作
 * DSB: 数据同步隔离. 比DMB严格: 
 *      仅当所有在它前面的存储器访问操作都执行完毕后, 才执行在它后面的指令
 *      (亦即任何指令都要等待存储器访问操作)
 * ISB: 指令同步隔离. 最严格: 
 *      它会清洗流水线, 以保证所有它前面的指令都执行完毕之后, 才执行它后面的指令
 */
mcr p15, 0, r0, c7, c5, 4
```

##### 3.1. _start
```nasm
#define ENTRY(name) \
    .global name \
    ALIGN \
    name:

#ifndef CONFIG_SKIP_LOWLEVEL_INIT
    bl cpu_init_cp15
    bl cpu_init_crit
#endif
```

##### 3.2. cpu_init_cp15
```nasm
ENTRY(cpu_init_cp15)
   ......
   
   /* disable MMU stuff and caches */
   mrc p15, 0, r0, c1, c0, 0            @ 读取cp15协处理器的数据到r0
   bic r0, r0, #0x00002000              @ 清除第13位, 异常向量映射: 0x00000000 (若bit13为1, 则映射到0xffff0000), 使用异常向量表VBAR的前提是bit13 = 0
   bic r0, r0, #0x00000007              @ 清除低3位. bit2: 0表示禁用数据和caches, 1相反; bit1: 0表示禁用Align(内存对齐)错误检查, 1相反; bit0: 0表示PL1&0权限下禁用mmu, 1相反. [PL0: USR模式; PL1: SYS, SVC, IRQ, FIQ, ABT; PL2: HYP]
   orr r0, r0, #0x00000002              @ 设置第1位, 使能Align对齐
   orr r0, r0, #0x00000800              @ 设置第11位, 使能分支预测
#ifdef CONFIG_SYS_ICACHE_OFF            @ 若定义了"关闭i-cache"
   bic r0, r0, #0x00001000              @ 清除第12位, 失能i-cache
#else
   orr r0, r0, #0x00001000              @ 设置第12位, 使能i-cache
#endif
   mcr p15, 0, r0, c1, c0, 0            @ 将r0的数据写入到cp15协处理器
   mov pc, lr                           @ 返回到"bl cpu_init_cp15"
ENDPROC(cpu_init_cp15)
```

Cache是CPU内部的缓存，它的作用是将常用的数据和指令放在CPU内部。Cache是通过CP15管理的，刚上电的时候，CPU还不能管理Cache；上电的时候icache可开可关，但dcache一定要关闭，因为这时RAM的数据还没有过来，直接读dcache将导致数据预取异常。
MMU用于页表寻址，初始化流程比较繁琐，uboot暂时不需要使用，直接操作处理器的物理地址就好了。

-----------------------------------------------------------------------------
#### 4. board_init_f
board_init_f是uboot的早期初始化函数。不过，需要注意board_init_f函数的大小，从而决定在运行此函数前，是否应由片内RAM运行，或者先转移到片外RAM。片内RAM空间一般较小（16K、64K等），而片外RAM一般较大（512M、1G等）；board_init_f函数可能会调用到memset这样的函数，最终空间可能就会超出片内RAM的大小。故需在执行此函数之前即完成DRAM初始化，并将uboot全部代码拷贝至DRAM中，同时初始化SP栈指针，便于存放函数中的局部变量；并且将PC指针从片内RAM跳转到片外RAM ：
```nasm
    ldr lr ,=_TEXT_BASE
    mov pc, lr
```

栈指针初始化：
```nasm
    ldr sp ,= CONFIG_SYS_INIT_SP_ADDR
```

因为栈是向下增长，故栈的区域在CONFIG_SYS_INIT_SP_ADDR下方，地址小于CONFIG_SYS_INIT_SP_ADDR。假设DRAM的大小为512MBytes，映射在ARM的虚拟地址起始位置为0x20000000，末尾地址为0x3FFFFFFF；uboot.bin最开始被拷贝到0x3000000的位置，则：
```
    0x3FFFFFFF  |---------------| ---> addr<1> = CONFIG_SYS_SDRAM_BASE + gd->ram_size = 0x3FFFFFFF
                |    64KB TLB   |
                |---------------| ---> addr<2> = addr<1> - 16KB(TLB), But addr: 64KB Align ===> addr<2> = addr<1> - 64KB = 0x3FFF0000
                |    relocate   |
                |   u-boot.bin  |
                |---------------| ---> addr<3> = addr<2> - gd->mon_len ===> gd->relocaddr = addr<3>
                |   MALLOC_LEN  |
                |---------------| ---> addr_sp<1> = addr<3> - TOTAL_MALLOC_LEN, the TOTAL_MALLOC_LEN may be 1.5MBytes
                | relocate bd_t |
                |---------------| ---> addr_sp<2> = addr_sp<1> - sizeof(bd_t) ===> bd = addr_sp<2> ===> gd->bd = bd
                | relocate gd_t |
                |---------------| ---> addr_sp<3> = addr_sp<2> - sizeof(gd_t) ===> id = addr_sp<3> ===> gd->irq_sp = addr_sp<3>
                |  Abort-stack  |
                |---------------| ---> addr_sp<4> = addr_sp<3> - 12Bytes, But addr: 8Bytes Align ===> addr_sp<4> = addr_sp<3> - 16Bytes
                |               |
                |               |
                |               |
                |---------------|
                |   u-boot.bin  |
                |               |
    0x30000000  |---------------| ---> _TEXT_BASE
                |               |
                |               |
                |               |
                |---------------|
                |     gd_t      |
                |---------------| ---> gd = sp = CONFIG_SYS_INIT_SP_ADDR = CONFIG_SYS_SDRAM_BASE + 64M -12M
                |     stack     |
    0x20000000  |---------------| ---> CONFIG_SYS_SDRAM_BASE = 0x20000000
```

(需要注意，上图中频繁使用的“===>”符号表示顺序递推；举个例子：a = 1 ===> b = a，意思就是先令a = 1，再令b = a，故b等于1)。
上图中的id其实是一个gd_t类型的指针，是board_init_f函数的局部变量。
TLB实际只需要16KB，但代码上要求addr以64KB对齐，而TLB的16KB < 64KB，需要补齐，故addr<2>只能是addr<1> - 64KB；之后addr改为4K对齐。 MALLOC_LEN空出来用作重定位（relocate）后的u-boot.bin申请内存（malloc）用。

##### 4.1. global_data
先看gd_t类型：
```c
typedef struct global_data 
{
    bd_t        *bd;                    /* = bd_t */
    ulong       flags;
    ulong       baudrate;               /* = getenv_ulong("baudrate", 10, CONFIG_BAUDRATE), 若"baudrate"找不到, 则返回CONFIG_BAUDRATE */
    ulong       have_console;           /* = 1 */
    ulong       env_addr;               /* = &default_environment[0], 该数组存储的是环境变量, 如bootargs, baudrate, bootcmd等 */
    ulong       env_valid;              /* = 0 */
    ulong       fb_base;
    ulong       timer_rate_hz;
    ulong       tbl;
    ulong       tbu;
    ulong       timer_reset_value;
    ulong       lastinc;
    ulong       relocaddr;              /* = addr<3>, 即u-boot.bin重定位的起始地址 */
    ulong       ram_size;               /* = PHYS_SDRAM_1_SIZE + ..., 即DRAM的大小, 如512MBytes */
    ulong       mon_len;                /* = bss_end_ofs, 段的总大小, 也即u-boot.bin的总大小 */
    ulong       irq_sp;                 /* = addr_sp<3>, irq_sp是中断时的栈指针; 栈向下增长, 故与重定位的gd_t指针并不会发生地址冲突 */
    ulong       start_addr_sp;          /* = addr_sp<4>, 栈指针的起始地址; 当uboot运行在重定位区域时, 栈使用此地址开始的区域 */
    ulong       reloc_off;              /* = addr<3> - _TEXT_BASE, 其中_TEXT_BASE = u-boot.bin起始地址0x30000000; reloc_off即重定位的偏移 */
    ulong       tlb_addr;               /* = addr<1>, 而addr<1> = CONFIG_SYS_SDRAM_BASE + ram_size - (TLB页表占用的空间), 其实也就是TLB的起始地址 */
    const void  *fdt_blob;
    void        *jt;
    char        env_buf[32]
} gd_t;
```

其中：
```c
#define CONFIG_NR_DRAM_BANKS            1

typedef struct board_data
{
    int         bi_baudrate;            /* = gd->baudrate */
    ulong       bi_arch_number;
    ulong       bi_boot_params;
    ulong       bi_arm_freq;
    ulong       bi_dsp_freq;
    
    struct
    {
        ulong   start;                  /* = CONFIG_SYS_SDRAM_BASE, DRAM的起始地址 */
        ulong   size;                   /* = gd->ram_size, DRAM的大小 */
        
    } bi_dram[CONFIG_NR_DRAM_BANKS]     /* CONFIG_NR_DRAM_BANKS = 1, 表示DRAM只有一个块 */
} bd_t;
```

一开始u-boot.bin被拷贝到_TEXT_BASE开始运行，之后使用relocate_code再次搬运到addr<3>（重定位），为Linux镜像腾出空间；其中gd->reloc_off = addr<3> - _TEXT_BASE，用来表示重定位前后的偏移长度。
整个uboot只有一个gd全局变量，其地址被指定保存到某个通用寄存器中（r8或r9）。比如在uboot2013中：
```c
/* 使gd指针变量尽可能放在寄存器(指定r8寄存器)里, 以减少对内存的读写, 提高执行效率 */
#define DECLARE_GLOBAL_DATA_PTR     register volatile gd_t *gd asm("r8")

/* gd首地址为CONFIG_SYS_INIT_SP_ADDR, 4字节对齐; 即从CONFIG_SYS_INIT_SP_ADDR开始为gd的区域; 与栈空间刚好不冲突 */
DECLARE_GLOBAL_DATA_PTR;
gd = (gd_t *)((CONFIG_SYS_INIT_SP_ADDR) & (~0x07));
```

不过在uboot2016里更换了定义方式，由lowlevel_init汇编入口处理。

##### 4.2. lowlevel_init
```nasm
/* arch/arm/lib/crt0.S */

#if defined(CONFIG_SPL_BUILD) && defined(CONFIG_SPL_STACK)
    ldr sp, =(CONFIG_SPL_STACK)
#else
    ldr sp, =(CONFIG_SYS_INIT_SP_ADDR)
#endif

/* v7M forbids using SP as BIC destination */
#if defined(CONFIG_CPU_V7M) 
    mov r3, sp
    bic r3, r3, #7
    mov sp, r3
#else
    /* 8-byte alignment for ABI compliance */
    bic sp, sp, #7 
#endif

    /* sp指针赋给r0, 作为board_init_f_alloc_reserve函数的第一个参数 */
    mov r0, sp
    bl board_init_f_alloc_reserve

    /* sp指针在board_init_f_alloc_reserve函数中往下挪出mallc_len和sizeof(struct gloabl_data)两段空间, 此时栈的地址也就是global_data的起始位置 */
    /* r0地址返回给栈指针, 栈向下增长, 占用r0以下的空间; r0地址返回给r9, 作为global_data的起始地址, 占用r0以上的空间, 两者各不冲突 */
    mov sp, r0
    /* set up gd here, outside any C code */
    mov r9, r0
    /* 初始化gd变量, 成员gd->malloc_base指向malloc内存的起始位置(也就是r9 + sizeof(struct gloabl_data)) */
    bl board_init_f_init_reserve

    mov r0, #0

    /* 注意: 到这里才完成了gd变量的定义, 故若有早期初始化函数内部使用到gd变量, 必须放到本段汇编之后, 比如在board_init_f函数中调用 */
    bl board_init_f
```

通过如下方式来获取gd变量的地址：
```c
/* arch/arm/include/asm/global_data.h */

#ifdef __clang__
#define DECLARE_GLOBAL_DATA_PTR
#define gd get_gd()

static inline gd_t *get_gd(void)
{
    gd_t *gd_ptr;

    __asm__ volatile("mov %0, r9\n" : "=r" (gd_ptr));

    return gd_ptr;
}

#else
#define DECLARE_GLOBAL_DATA_PTR register volatile gd_t *gd asm ("r9")
#endif
```

-----------------------------------------------------------------------------
#### 5. relocate_code
relocate_code是汇编语言的一个子过程(标号)，在board_init_f函数（C语言）中调用，属于在C语言中跳转到汇编的典型案例。
前文中提到过，u-boot.bin一开始会被存到内存的_TEXT_BASE地址中，是一个比较靠前的位置；relocate_code则用于将u-boot.bin搬运到RAM的末尾（重定位），而目前的位置留给设备树dtb和Linux内核。
拷贝u-boot.bin，不是简单地复制粘贴；我们只是想鸟尽弓藏，并不是要兔死狗烹，原本的数据、代码的地址都应保存下来，包括函数间的调用、寻址、映射关系等，因此才叫“重定位（relocate）”。整个过程可以看下文的代码注释，应该已较为详细了。
它有三个参数，形如：
```c
relocate_code(addr_sp, id, addr)
```

在它前面还有一句调用：
```c
memcpy(id, gd, sizeof(gd_t))
```

故id的数据与gd相同。
从之前的内存分布图可知，此时最终的addr_sp = addr_sp<4>，即Abort_stack的起始地址，这里将作为uboot重定位后的栈空间起始地址；addr = addr<3>，即重定位的起始地址，uboot.bin将会被搬运到这里。三个参数会分别被自动存入到r0、r1、r2三个寄存器中。
```nasm
mov r4, r0                          @ addr_sp<4>
mov r5, r1                          @ gd
mov r6, r2                          @ addr<3>
```

之前的内存分布图中，u-boot.bin按照段的排布，实际上可以分为（暂时忽略“.mmutable”段)：
```
    0x3FFFFFFF  |---------------|
                |    64KB TLB   |
          ----- |---------------| ---> r6 + _bss_end_ofs
             ^  |    *(.bss)    |
             |  |---------------| ---> r6 + _bss_start_ofs
    relocate |  |   *(.dynsym)  |
   u-boot.bin|  |---------------| ---> r6 + _dynsym_start_ofs
             |  |    *(.rel*)   |
             |  |---------------| ---> r6 + _rel_dyn_start_ofs
             |  |    relocate   |
             v  | u-boot(image) |
          ----- |---------------| ---> r6 = addr<3>
                |   MALLOC_LEN  |
                |---------------|
                | relocate bd_t |
                |---------------|
                | relocate gd_t |
                |---------------| ---> r5 = id (relocate gd)
                |  Abort-stack  |
                |---------------| ---> r4 = addr_sp<4>, sp
                |               |
                |               |
                |               |
          ----- |---------------| ---> _TEXT_BASE + _bss_end_ofs, __bss_end
             ^  |    *(.bss)    |
             |  |---------------| ---> _TEXT_BASE + _bss_start_ofs, __bss_start
             |  |   *(.dynsym)  |
   u-boot.bin|  |---------------| ---> _TEXT_BASE + _dynsym_start_ofs, __rel_dyn_end, __dynsym_start
             |  |    *(.rel*)   |
             |  |---------------| ---> _TEXT_BASE + _rel_dyn_start_ofs, __image_copy_end, __rel_dyn_start
             |  | u-boot(image) |
             v  |               |
          ----- |---------------| ---> _TEXT_BASE = 0x30000000, _start, __image_copy_start
                |               |
                |               |
                |               |
                |---------------|
                |     gd_t      |
                |---------------| ---> gd = sp = CONFIG_SYS_INIT_SP_ADDR = CONFIG_SYS_SDRAM_BASE + 64M -12M
                |     stack     |
    0x20000000  |---------------| ---> CONFIG_SYS_SDRAM_BASE = 0x20000000
```

u-boot（image）包含剩下的“.text”、“.rodata”、“.data”、“.u_boot_cmd”。下面来看具体的代码实现：
```nasm
ENTRY(relocate_code)
    mov r4, r0                          @ addr_sp<4>
    mov r5, r1                          @ gd
    mov r6, r2                          @ addr<3>
    
stack_setup:
    mov sp, r4                          @ sp = r4
    adr r0, _start                      @ r0 = _start; 注意ldr是获取绝对地址, adr是获取当前执行位置, 故r0可能等于_TEXT_BASE, 也可能是r6(addr<3>)
    cmp r0, r6                          @ 若搬运未结束, 则r0是重定位前的起始地址_TEXT_BASE, r6是重定位后的起始地址addr<3>; 否则r0 = _start = r6
    moveq r9, #0                        @ 若r0 = r6, 即r0(_start)已经位于重定位后的位置, 说明已经完成重定位的搬运工作, 否则跳过本条指令
    beq clear_bss                       @ 若已完成重定位, 则跳转至另一个标号处; 否则执行下文, 继续搬运
    mov r1, r6                          @ r1 = r6
    ldr r3, _image_copy_end_ofs         @ r3 = u-boot(image)的大小, 这里的_image_copy_end_ofs就是一个立即数
    add r2, r0, r3                      @ r2 = r0 + r3 = _start + _image_copy_end_ofs = __image_copy_end
    
copy_loop:
    ldmia r0!, [r9-r10]                 @ 将r0开始的连续2个地址的值分别赋给r9和r10, 每赋值一次, r0加1(即: 地址 + 1); 其中r0 = _TEXT_BASE = __image_copy_start
    stmia r1!, [r9-r10]                 @ 将r9和r10的值依次赋给r1, 每赋值一次, r1加1(即: 地址 + 1); 其中r1 = r6 = addr<3>. 此处用于搬运u-boot(image)部分
    cmp r0, r2                          @ 若r0在连续赋值后地址已增长到r2(__image_copy_end)的位置, 表示u-boot(image)已搬运完毕
    blo copy_loop                       @ blo: b low, 比较结果为"小于"时触发; 即: 若r0 < r2, 则跳转到copy_loop; 此处是一个for循环, 直到搬运完成方可跳出

/*!
 * u-boot(image)完成搬运后, 衍生出了一个问题: 
 * 原来代码段和数据段的地址仍然沿用的是重定位前的, 当程序(已在addr<3>起始地址处)执行跳转指令(b, bl, ...)时, 可能会跳转回重定位前的标号地址处, 从而导致程序错乱; 
 * 为解决此问题, 需将程序中所有地址偏移到重定位后的位置; 但这一项工作十分巨大, 费时费力, 且容易丢三落四. 
 * 为此, 我们借助.rel段的功能(.rel段存放着代码段和数据段中需要重定位地址的索引)来实现这一操作, 同时也完成.rel段的搬运工作 
 */

    ldr r0, _TEXT_BASE                  @ r0 = _TEXT_BASE, 回到起始位置; 注意: 本段代码仍在copy_loop范围内
    sub r9, r6, r0                      @ r9 = r6 - r0, 获取重定位前后起始地址的差值, 也即重定位的偏移长度
    ldr r10, _dynsym_start_ofs          @ r10 = _dynsym_start_ofs, 即_TEXT_BASE到__dynsym_start的长度(包含u-boot(image)和.rel段)
    add r10, r10, r0                    @ r10 = r10 + r0 = _dynsym_start_ofs + _TEXT_BASE = __dynsym_start, 获取.dynsym段的起始地址
    ldr r2, _rel_dyn_start_ofs          @ r2 = _rel_dyn_start_ofs, 即_TEXT_BASE到__rel_dyn_start的长度(也即u-boot(image)的大小)
    add r2, r2, r0                      @ r2 = r2 + r0 = _rel_dyn_start_ofs + _TEXT_BASE = __rel_dyn_start, 获取.rel段的起始地址
    ldr r3, _rel_dyn_end_ofs            @ r3 = _rel_dyn_end_ofs, 即_TEXT_BASE到__rel_dyn_end的长度(包含u-boot(image)和.rel段)
    add r3, r3, r0                      @ 获取.rel段的结束地址; 由于_rel_dyn_end_ofs = _dynsym_start_ofs, 故此时r3和r10的效果是一样的
    
/* 进入下一个环节之前, 我们先使用arm-linux-gnueabihf-readelf -r u-boot | less查看一下.rel段的内容; 部分数据摘抄如下:
 *
 *   重定位节 '.rel.dyn' 位于偏移量 0x5ed98 含有 5443 个条目: 
 *    偏移量     信息         类型              符号值      符号名称
 *   30000020  00000017 R_ARM_RELATIVE
 *   30000024  00000017 R_ARM_RELATIVE
 *   30000028  00000017 R_ARM_RELATIVE
 *   3000002c  00000017 R_ARM_RELATIVE
 *
 * 一个ENTRY入口占用8字节(偏移量+信息), 偏移量(offset)表示需要重定位的代码的地址, 信息表示重定位的类型, 即00000017就表示R_ARM_RELATIVE(ARM架构, 相对重定位)
 */
 
fixloop:
    ldr r0, [r2]                        @ r0 = [r2] = __rel_dyn_start地址中的数据, 也即.rel段的偏移量数据: r0 = 0x30000020
    add r0, r0, r9                      @ r0 = r0 + r9 = 需要重定位的地址 + 重定位所需的偏移长度, 最终得到的r0就是重定位后的地址
    ldr r1, [r2, #4]                    @ r2偏移4字节, 即.rel的信息(00000017); r1 = 0x00000017
    and r7, r1, #0xff                   @ r7 = r1 & 0xff = 0x17
    cmp r7, #23                         @ r7 = 0x17, 转化为十进制, 刚好就是23; 故比较成立, 判定成功
    beq fixrel                          @ cmp判定成功, 则跳转到fixrel, 相对重定位处理
    cmp r7, #2                          @ 若判定不成功, 则与2比较; r7为.rel段的"信息", 表示架构和重定位方式; 这里对r7比较, 其实就是按架构和定位方式分别处理
    beq fixabs                          @ 绝对重定位处理
    b fixnext
    
fixabs:
    ...
    
fixrel:
    ldr r1, [r0]                        @ r0为重定位后的地址, 此处取重定位后代码地址(0x30000020 + 偏移长度)的数据, 赋给r1; 这个数据其实也是某个标号的地址
    add r1, r1, r9                      @ r1 = r1 + r9, 标号的地址 + 重定位偏移长度, 完成标号地址的重定位

fixnext:
    str r1, [r0]                        @ 将重定位后的标号的地址, 存回重定位后代码地址(0x30000020 + 偏移长度)处
    add r2, r2, #8                      @ r2 = r2 + 8, r2(.rel段的地址)偏移8个字节, 用于取.rel段中的下一组数据
    cmp r2, r3                          @ r2为.rel段当前地址, r3为.rel段结束地址; 当两者相等时, 表示.rel段已重定位完毕
    blo fixloop                         @ 若r2还没有等于r3, 即r2 < r3, 则跳转回fixloop继续取.rel段的数据
    b clear_bss                         @ 若.rel段已重定位完毕, 则跳转到clear_bss: .bss段是未初始化的全局变量, 故由clear_bss来初始化清0
                                        @ bss段是未初始化的数据, uboot只需开辟对应大小的空间, 然后全部初始化为0即可, 不必做重定位搬运工作

clear_bss:
    ...                                 @ r2 = 0, r0 = 重定位后的bss段起始地址, r1 = 重定位后的bss段结束地址
    
clbss_1:
    cmp r0, r1                          @ r0 = r1 ?
    bhs class_e                         @ 若r0 = r1, 跳转到class_e, class_e是一个空标号, 什么内容也没有...
    str r2, [r0]                        @ 将r0中的数据清0
    add r0, r0, #4                      @ r0 = r0 + 4, 偏移4个字节, 即r0地址+4, 取.bss段的下一个位置
    b clbss_1                           @ 继续比较和清0, 直到全部清完为止.
clbss_e:
                                        @ 无内容. u-boot到这里已全部重定位完毕

jump_2_ram:
#ifndef CONFIG_SYS_ICACHE_OFF
    mcr p15, 0, r0, c7, c5, 0           @ 失能i-cache
    mcr p15, 0, r0, c7, c10, 4          @ DSB: 数据同步屏障
    mcr p15, 0, r0, c7, c5, 4           @ ISB: 指令同步屏障, 用于流水线清空
#endif

    ldr r0, =_start                     @ 回到起始位置
    add r0, r0, r9                      @ 跳到重定位后的起始位置
    mcr p15, 0, r0, c12, c0, 0          @ 设置异常向量表VBAR
    
    ldr r0, _board_init_r_ofs           @ r0 = board_init_r - _start
    adr r1, _start                      @ r1 = _start
    add lr, r0, r1                      @ lr = r0 + r1 = board_init_r
    add lr, lr, r9                      @ lr = lr + r9 = 重定位后board_init_r所在位置
    mov r0, r5                          @ r0 = r5 = id指针(gd), board_init_r函数的第一个参数需要用到
    mov r1, r6                          @ r1 = r6 = 重定位后u-boot的起始地址, r1 = addr<3>, board_init_r函数的第二个参数需要用到
    mov pc, lr                          @ 跳转到board_init_r函数运行(在重定位后的地址空间处运行); 之前是由board_init_f跳到relocate_code, 现在则跳到board_init_r
    
_board_init_r_ofs:
    .word board_init_r - _start
    
ENDPROC(relocate_code)
```

-----------------------------------------------------------------------------
#### 6. board_init_r
relocate_code最终将设置board_init_r函数的两个参数，id变量的地址、重定位后的uboot起始地址；返回到lowlevel_init，调用board_init_r函数。
```c
void board_init_r(gd_t *new_gd, ulong dest_addr)
{
    if (initcall_run_list(init_sequence_r))
        hang();

    /* NOTREACHED - run_main_loop() does not return */
    hang();
}
```

对于arm架构来说，board_init_r函数的两个参数并无用处。
之前board_init_f完成了早期初始化，它在重定位前的地址处运行，主要是给gd全局变量赋值；board_init_r则继续初始化剩余的部分，运行在重定位后的地址处。board_init_r写法与board_init_f相似，都是调用一系列初始化函数，不同的是board_init_r最后会有一个for死循环（main_loop函数），来获取uboot终端输入的数据，即uboot命令行。
在board_init_r函数中，gd全局变量将进一步填充：
```c
typedef struct global_data 
{
    bd_t        *bd;                /* = bd_t */
    ulong       flags;              /* = GD_FLG_RELOC | GD_FLG_ENV_READY | GD_FLG_DEVINIT, 表示已重定位完毕、环境变量设置完毕、Console初始化完毕 */
    ...
    void        *jt;                /* = malloc(XF_MAX * sizeof(void *)), 跳转表jumptable, 可详见下文解释 */
    char        env_buf[32]
} gd_t;

/* 关于gd里面的bd变量: */
typedef struct board_data
{
    ...
    ulong       bi_arch_number;     /* = MACH_TYPE_XXX, 不同芯片, XXX不同 */
    ulong       bi_boot_params;     /* = PHYS_SDRAM_1 + 0x100, 其中PHYS_SDRAM_1 = CONFIG_SYS_SDRAM_BASE */
    ...
    
} bd_t;
```

_exports.c定义了一个jumptable_init函数，先为jt申请一段空间，而jt数组中存放的内容为各个函数的地址，由EXPORT_FUNC宏对jt进行赋值。
而_exports.h中则定义了：
```c
EXPORT_FUNC(get_version),
EXPORT_FUNC(getc),
...
```

在_exports.h中，EXPORT_FUNC(x)表示定义枚举变量XF_##x，用完之后undef；在_exports.c中，定义的枚举变量作为jt数组的索引，并重新定义EXPORT_FUNC(sym)作为赋值语句。这个写法比较经典，故特意写在这里，以作参考。
```c
/* common/export.c */

enum 
{
#define EXPORT_FUNC(x)      XF_##x,
#include <_exports.h>
#undef  EXPORT_FUNC

    XF_MAX
};

#define EXPORT_FUNC(sym)    gd->jt[XF_##sym] = (void *)sym;
void jumptable_init(void)
{
    gd->jt = malloc(XF_MAX * sizeof(void *));

#include <_exports.h>
}
```

这样全局变量gd->jt[XF_MAX]就取得了_export.h中声明的各个函数地址，简化了定义的过程；但也增加了调用的复杂性——开发者必须知道sym是什么，它在调用jt数组的函数时，需要去查_export.h。万一哪天程序员不小心删掉了_export.h中的某个函数，后面的不就都错位了吗？uboot又凭什么知道它有问题呢？
于是新版本的uboot索性将枚举变量和jt数组灭掉，让jt变成一个结构体，包含以前的各种函数——指针：
```c
#include <common.h>
#include <exports.h>
#include <spi.h>
#include <i2c.h>

DECLARE_GLOBAL_DATA_PTR;

unsigned long get_version(void)
{
    return XF_VERSION;
}

#define EXPORT_FUNC(f, a, x, ...)  gd->jt->x = f;

void jumptable_init(void)
{
    gd->jt = malloc(sizeof(struct jt_funcs));
#include <_exports.h>
}
```

没错，jt_funcs就是这个结构体，看一下它的内容你就清楚了：
```c
struct jt_funcs {
/* res: 函数类型; func: 函数指针成员名; impl: 具体的函数实例 */
#define EXPORT_FUNC(impl, res, func, ...) res(*func)(__VA_ARGS__);

/* gd->jt->func = impl */
#include <_exports.h>
#undef EXPORT_FUNC
};
```

其中：
```c
/* <include/_exports.h> */

#ifndef EXPORT_FUNC
#define EXPORT_FUNC(a, b, c, ...)
#endif

    EXPORT_FUNC(get_version, unsigned long, get_version, void)
    EXPORT_FUNC(getc, int, getc, void)
    EXPORT_FUNC(tstc, int, tstc, void)
    EXPORT_FUNC(putc, void, putc, const char)
    EXPORT_FUNC(puts, void, puts, const char *)
...
```

-----------------------------------------------------------------------------
#### 7. 内核启动
##### 7.1. bootm
当uboot进入命令行后，处理器的bootloader初始化工作即宣告完成，接下来只差最后一步：读取内核的大小、所在位置（内存地址），然后跳转到内核的所在位置，运行。
bootm/boot，我们在“系统烧录与启动”一章中已打过交道，当时还用过一个“run sdboot”的脚本运行指令。比如am4378是这样做的：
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

运行脚本sdboot之后，首先执行“load mmc 0 xxx”，把kernel和设备树从SD卡拷贝到内存地址0x80800000和0x83000000，然后由bootz命令调取这两个地址的内容。内核就是因为这个bootz被启动的。
bootm原理、作用和bootz一样，只是不用zImage，而是在zImage前面添加一个64Bytes的头（包含zImage的基本信息），成为uImage；故内核镜像的启动地址应偏离DRAM起始地址一段空间，以便腾出位置来存放bootloader传入的参数，在bootm启动时, 需要读取这些参数。
64Bytes的头信息可以抽象为一个结构体，如下：
```c
typedef struct image_header
{
    uint32_t    ih_magic;           /* 魔数, 计算时使用(如除法) */
    uint32_t    ih_hcrc;            /* 校验码 */
    uint32_t    ih_time;            /* uImage生成的时间 */
    uint32_t    ih_size;            /* zImage的大小 */
    uint32_t    ih_load;            /* uImage镜像加载的地址 */
    uint32_t    ih_ep;              /* entry point, 入口点: ih_ep = ih_load + 64Bytes(zImage的入口 = uImage偏移64Bytes) */
    uint32_t    ih_dcrc;            /* 校验码 */
    uint8_t     ih_os;              /* 操作系统代码 */
    uint8_t     ih_arch;            /* 芯片架构 */
    uint8_t     ih_type;            /* 类型 */
    uint8_t     ih_comp;            /* 压缩方式 */
    uint8_t     ih_name[IH_NMLEN];  /* uImage镜像的名称; IH_NMLEN = 64 - 7 * 4 - 4 * 1 = 32 */

} image_header_t;
```

借助uboot源码“/tools”目录下的mkimage工具生成uImage（随便看看即可，可能也用不到；-n，-A，...的含义，就是64Byes文件头各成员的首字母，对照看即可）：
```shell
mkimage -n 'linux-kernel' -A arm -O linux -T kernel -C none -a 0x30008000 -e 0x30008040 -d -zImage uImage
```

当在uboot命令行输入bootm命令后，将调用do_bootm函数，启动内核。假设命令行输入：bootm 0x30008000，先来看do_boom函数原型：
```c
/* argc为命令行传入的字符串数量, argv则为具体内容(bootm, 0x30008000) */
int do_bootm(cmd_tbl_t *cmdtp, int flag, int argc, char *const argv[]);
```

do_boom内部将依次调用函数bootm_start、bootm_load_os、do_bootm_linux，且看下文分解。

##### 7.2. bootm_start
bootm_start函数体中将使用到一个bootm_header结构体变量，内容如下：
```c
typedef struct bootm_headers
{
    image_header_t  *legacy_hdr_os;
    image_header_t  legacy_hdr_os_copy;
    ulong           legacy_hdr_valid;
    image_info_t    os;
    
    ulong       ep;                 /* = legacy_hdr_os_copy.ih_ep */
    ulong       rd_start;
    ulong       rd_end;
    ulong       ft_len;
    ulong       initrd_start;
    ulong       initrd_end;
    ulong       cmdline_start;
    ulong       cmdline_end;
    bd_t        *kbd;

    int         verify;             /* = getenv_yesno("verify"), 若环境变量"verify"存在且为'n'(即verify=n), 返回0; 否则返回1 */     
    int         state;              /* = BOOTM_STATE_START */

} bootm_headers_t

/* 定义变量 */
bootm_headers_t images;
```

其中：
```c
typedef struct image_info
{
    ulong start;                    /* = uImage的启动地址 = 0x30008000 */
    ulong end;                      /* = uImage的启动地址 + size(uImage的大小) */
    ulong image_start;              /* = zImage的启动地址 = 0x30008000 + 64Bytes */
    ulong image_len;                /* = zImage实际大小 */
    ulong load;                     /* = uImage的启动地址 */
    ulong comp;                     /* = 0, 无压缩 */
    ulong type;                     /* = 0x02 */
    ulong os;                       /* = 5, IH_OS_LINUX */

} image_info_t;
```

bootm_start中调用的几个重要函数：
- 1）boot_get_kernel
```c
/*!
 * bootm_start调用及传参:
 *      cmdtp: cmdtp
 *      flag: flag
 *      argc: argc
 *      argv: argv
 *      images: &images
 *      os_data: &images.os.image_start
 *      os_len: &images.os.image_len
 */
static void *boot_get_kernel(cmd_tbl_t *cmdtp, int flag, int argc, 
                                char *const argv[], bootm_headers_t *images, 
                                ulong *os_data, ulong *os_len)
{
    image_header_t *hdr;
    ulong img_addr;
    
    ...
    /*!
     * image_addr = (argv[1]字符串转整型数) = 0x30008000, 
     * simple_strtoul第三个参数16即表示16进制 
     */
    image_addr = simple_strtoul(argv[1], NULL, 16);
    ...
    
    *os_data = *os_len = 0;

    /* 解析(image_header_t *)img_addr->ih_magic的值 */
    switch (genimg_get_format((void *)img_addr))
    {
        case IMAGE_FORMAT_LEGACY:
            printf("## Booting kernel from Legacy Image at %081x ...\n", image_addr);
            
            hdr = image_get_kernel(image_addr, images->verify);
            if (!hdr)
                return NULL;
                
            /* 解析(image_header_t *)hdr->ih_type的值 */
            switch (image_get_type(hdr))
            {
                case IH_TYPE_KERNEL:
                case IH_TYPE_KERNEL_NOLOAD:
                    /*!
                     * image_get_data: (ulong)hdr + image_get_header_size(), 
                     *      即uImage偏移64Bytes文件头的位置, 也即zImage的起始地址
                     * image_get_data_size: 获取(image_header_t *)hdr->ih_size
                     *      即zImage的实际大小 
                     */
                    *os_data = image_get_data(hdr);
                    *os_len  = image_get_data_size(hdr);
                    break;
                case IH_TYPE_MULTI:
                    ...
                    break;
                case IH_TYPE_STANDALONE:
                    *os_data = image_get_data(hdr);
                    *os_len  = image_get_data_size(hdr);
                    break
                default:
                    printf("Wrong Image Type for %s command\n", cmdtp->name);
                    ...
                    return NULL;
            }
            
            /* 将hdr前64Bytes文件头拷贝到legacy_hdr_os_copy中 */
            memmove(&images->legacy_hdr_os_copy, hdr, sizeof(image_header_t));
            
            /* 保存uImage镜像中64Bytes文件头的首地址 */
            images->legacy_hdr_os = hdr;
            images->verify = 1;
            break;
            
        case ...:
            ...
            break;
        default:
            printf("Wrong Image Format for %s command\n", cmdtp->name);
            ...
            return NULL;
    }
    
    ...
    return (void *image_addr);
}
```

- 2）image_get_kernel
```c
/* hdr = image_get_kernel(image_addr, images->verify); */
static image_header_t *image_get_kernel(ulong img_addr, int verify)
{
    image_header_t *hdr = (image_header_t *)img_addr;
    
    ...
    /*!
     * 打印信息: Image Name, Image Type, Load Address, Entry Point, 
     * 数据来源为(image_header_t *)img_addr, 即uImage的64Bytes文件头 
     */
    image_print_contents(hdr);
    
    if (verify)
    {
        puts("  Verifying Checksum ...");
        ...
        puts("OK\n");
    }
    
    ...
    return hdr;
}
```

- 3）boot_get_ramdisk
```c
/* ret = boot_get_ramdisk(argc, argv, &images, IH_INITRD_ARCH, &images.rd_start, &images.rd_end) */
int boot_get_ramdisk(int argc, char *const argv[], bootm_headers_t *images,
                            uint8_t arch, ulong *rd_start, ulong *rd_end);
```

##### 7.3. bootm_load_os
直接看代码：
```c
/* ret = bootm_load_os(images.os, &load_end, 1) */
static int bootm_load_os(image_info_t os, ulong *load_end, int boot_progress)
{
    uint8_t comp = os.comp;
    ulong load = os.load;
    ulong blob_start = os.start;
    ulong blob_end = os.end;
    ulong image_start = os.image_start;
    ulong image_len = os.image_len;
    ...
    const char *type_name = genimg_get_type_name(os.type);
    
    switch (comp)
    {
        case IH_COMP_NONE:
            if (load == blob_start || load == image_start)
            {
                printf("    XIP %s ...", type_name);
                ...
            }
            else
            {
                printf("    Loading %s ...", type_name);
                ...
            }
            *load_end = load + image_len;
            puts("OK\n");
            break;
            
        ...
    }
    
    /* 清空cache */
    flush_cache(load, (*load_end - load) * sizeof(ulong));
    puts("OK\n");
    
    ...
    return 0;
}
```

##### 7.4. do_bootm_linux
这是内核启动前的最后一步：
```c
/*!
 * boot_fn = boot_os[images.os.os]
 *  ===> boot_fn = boot_os[IH_OS_LINUX] = do_bootm_linux
 * 
 * boot_fn(0, argc, argv, &images) 
 *  ===> do_bootm_linux(0, argc, argv, &images) 
 */
int do_bootm_linux(int flag, int argc, char *argv[], bootm_headers_t *images)
{
    ...
    
    boot_prep_linux(images);
    boot_jump_linux(images);
    
    return 0;
}
```

boot_prep_linux函数的核心就是保存uboot的各种参数，因为它的下一步是“jump linux”，跳转到内核，而之后uboot就要被卸磨杀驴了，必须要在它被抛弃之前，保存一些重要参数，像传家宝一样留给linux内核。
uboot和linux同时定义了一个tag结构体，由uboot定义一个tag结构体数组，保存自己的环境参数到数组各项中，再将tag结构体的地址传给Linux；Linux则将地址按tag结构体进行解析，从而得到uboot的各项参数。
tag结构体定义如下：
```c
struct tag
{
    /* tag_header有两个成员: size和tag, 一个标注大小, 一个标注类型 */
    struct tag_header           hdr;        
    
    union
    {
        struct tag_core         core;
        struct tag_mem32        mem;
        struct tag_videotext    videotext;
        struct tag_ramdisk      ramdisk;
        struct tag_initrd       initrd;
        struct tag_serialnr     serialnr;
        struct tag_revision     revision;
        struct tag_videolfb     videolfb;
        struct tag_cmdline      cmdline;
        struct tag_acorn        acorn;
        struct tag_memclk       memclk;
    } u;
};
```

共用体一共11个成员，每个成员对应一个标签，存到tag::hdr::tag成员中，这样内核根据标签，就能知道共用体是被哪个成员所占据。这些标签包括：
```c
/* <arch/arm/include/asm/setup.h> */

/* 共用体为空 */
#define ATAG_NONE           0x00000000
/* 对应结构体: tag_core */
#define ATAG_CORE           0x54410001

/* 对应结构体: tag_mem32 */
#define ATAG_MEM            0x54410002

/* 对应结构体: tag_videotext */
#define ATAG_VIDEOTEXT      0x54410003

/* 对应结构体: tag_ramdisk */
#define ATAG_RAMDISK        0x54410004

/* 对应结构体: tag_initrd */
#define ATAG_INITRD         0x54410005
#define ATAG_INITRD2        0x54420005

/* 对应结构体: tag_serialnr */
#define ATAG_SERIAL         0x54410006

/* 对应结构体: tag_revision */
#define ATAG_REVISION       0x54410007

/* 对应结构体: tag_videolfb */
#define ATAG_VIDEOLFB       0x54410008

/* 对应结构体: tag_cmdline */
#define ATAG_CMDLINE        0x54410009

/* 对应结构体: tag_acorn */
#define ATAG_ACORN          0x41000101

/* 对应结构体: tag_memclk */
#define ATAG_MEMCLK         0x41000402
```

uboot可以创建一个tag数组，大小为11，每个数组项都存放一个不同的共用体，比如我们可以这样模拟一下：
```c
#define tag_size(params)    ((sizeof(struct tag_header) + sizeof(params)) >> 2)
#define tag_next(params)    ((struct tag *)((unsigned int *)(params) + (params)->hdr.size))

/* 随便写一个地址, tag参数全都保存到这里来 */
#define TAG_BASE_ADDRESS    0x12345678

static void xxxx(void)
{
    struct tag *tag_params = (struct tag *)TAG_BASE_ADDRESS;

    if (!tag_params)
        return;

    /* 1. core */
    tag_params->hdr.tag = ATAG_CORE;
    tag_params->hdr.size = tag_size(struct tag_core);

    /* 2. mem */
    tag_params += tag_next(tag_params);
    tag_params->hdr.tag = ATAG_MEM;
    tag_params->hdr.size = tag_size(struct tag_mem32);

    /* 3. videotext */
    tag_params += tag_next(tag_params);
    tag_params->hdr.tag = ATAG_RAMDISK;
    tag_params->hdr.size = tag_size(struct tag_ramdisk);

    ...

    /* 11. memclk */
    tag_params += tag_next(tag_params);
    tag_params->hdr.tag = ATAG_MEMCLK;
    tag_params->hdr.size = tag_size(struct tag_memclk);
}
```

意思大概就是这样，只需再增加各自结构体成员的填充步骤就好了。boot_prep_linux函数就是这么做的：
```c
#define tag_next(t)     ((struct tag *)((u32 *)(t) + (t)->hdr.size))
/* 1size = 4bytes */
#define tag_size(type)  ((sizeof(struct tag_header) + sizeof(struct type)) >> 2)

static void boot_prep_linux(bootm_headers_t *images)
{
    /* 取出"bootargs", 这个变量我们很熟悉了 */
    char *commandline = getenv("bootargs");
    
    ...
    /*!
     * 获取bd->bi_boot_params: 
     *  bi_boot_params为DRAM起始地址CONFIG_SYS_SDRAM_BASE + 0x100的位置, 
     *  用于存放bootloader的环境变量参数
     */

    /*!< 1. core */
    /*!
     * 简单分析一下setup_start_tag函数
     *      params = (struct tag *)bd->bi_boot_params;
     *      params->hdr.tag = ATAG_CORE;
     *      params->hdr.size = tag_size(tag_core)
     * 
     * 此时params使用的是联合体的第一个成员: struct tag_core core;
     * 
     * 填充完tag_core成员后, 将执行: 
     *      params = tag_next(params), 地址上移, 准备初始化下一个params
     * 后面各种setup_xxx_tag(gd->bd)函数均同理
     */
    setup_start_tag(gd->bd);
    ...

    /*!< 9. cmdline */
    /*!
     * params->hdr.tag = ATAG_CMDLINE; 
     * 在这里将bootargs的内容全部拷贝到cmdline.cmdline[1]数组中
     * (该数组的长度为1, 必会造成缓冲溢出)
     * 
     * 因为缓冲溢出, bootargs的内容被打散成多个cmdline数组, 
     * 数量即bootargs中字符串(去掉多余空格后)的长度strlen(p) 
     */
    setup_commandline_tag(gd->bd, commandline);
    ...

    /* params->hdr.tag = ATAG_NONE; params->hdr.size = 0; 表示结束 */
    setup_end_tag(gd->bd);
    ...
}
```

最后是关键步骤：跳转到内核：
```c
static void boot_jump_linux(bootm_headers_t *images)
{
    unsigned long machid = gd->bd->bi_arch_number;
    char *a;
    void (*kernel_entry)(int zero, int arch, uint params);
    unsigned long r2;
    
    /* 入口点, zImage的起始地址 */
    kernel_entry = ((void *)(int, int, uint))images->ep;
    
    /* 使用命令行传入的machid? 若未传入, 跳过判断, 仍使用bi_arch_number的值 */
    s = getenv("machid");
    if (s)
    {
        strict_strtoul(s, 16, &machid);
        printf("Using machid 0x%1x from enviroment\n", machid);
    }
    ...
    
    /*！
     * annouce_and_cleanup, 启动内核前的准备, 在命令行终端打印uboot的最后一句信息: 
     *      printf("\nStarting kernel ...\n\n");
     * 调用cleanup_before_linux: 禁止i-cache, d-cache, 中断, ..., 各种禁止 
     */
    annouce_and_cleanup();
    ...
    
    /*！
     * uboot环境变量参数所在的地址, 
     * 参数已经在函数boot_prep_linux中完成赋值, 只待linux内核取用 
     */
    r2 = gd->bd->bi_boot_params;
    
    /* 进入地址images->ep, 这是zImage的启动地址, 故zImage将运行, uboot至此被终结 */
    kernel_entry(0, machid, r2);
}
```

kernel_entry将进入zImage的起始地址，内核启动，uboot功成身退。
