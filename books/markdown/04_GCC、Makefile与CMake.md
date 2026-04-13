<h1 align="center">第4章 GCC、Makefile与CMake</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. GCC](#1-gcc)
  - [1.1. 交叉编译器](#11-交叉编译器)
  - [1.2. 静态库与动态库](#12-静态库与动态库)
  - [1.3. gdb](#13-gdb)
  - [1.4. 内建函数](#14-内建函数)
- [2. Makefile](#2-makefile)
  - [2.1. 目标与规则](#21-目标与规则)
  - [2.2. 变量](#22-变量)
  - [2.3. 通配符](#23-通配符)
  - [2.4. 条件判断与宏定义](#24-条件判断与宏定义)
  - [2.5. 函数](#25-函数)
  - [2.6. 多级Makefile](#26-多级makefile)
- [3. CMake](#3-cmake)
  - [3.1. 内置变量](#31-内置变量)
  - [3.2. 函数](#32-函数)
  - [3.3. 伪目标](#33-伪目标)

-----------------------------------------------------------------------------
#### 1. GCC
GCC（GNU Compiler Collection），编译工具集合，包含“编译”所有步骤：预处理、编译、汇编和链接。

| 步骤 | 描述 |
| --- | ----- |
| 预处理 | 去除注释, 展开预编译指令(宏, 条件编译, #include等) |
| 编译 | 将C语言转换为汇编语言（.S） |
| 汇编 | 将汇编语言转换为机器码（.o） |
| 链接 | 将所有的.o文件（二进制文件）进行链接（根据链接脚本合并段表和重定位），生成可执行文件（.elf）；该文件内包含调试信息（如debug），也可以再手动转为.bin文件，去除调试信息 |

以main.c的编译为例：
```shell
gcc main.c -E main.i        # 预处理
gcc main.i -S main.S        # 编译
gcc main.S -c main.o        # 汇编
gcc main.o -o main.elf      # 链接
```

常用的开发套件，如eclipse、Code Composer Studio等，核心都是调用gcc进行编译，只是给它套了个好看、易操作的UI罢了。
不过，gcc只是编译器的其中一个，单纯用来将.c文件生成为.elf文件的；如果是C++，或者不想生成.elf，就需要从gcc家族的各个兄弟姐妹中选择合适的编译器了。它们分别是：

| 编译器 | 描述 |
| --- | ----- |
| gcc | C语言编译器，将.c文件生成为可执行文件.elf |
| g++ | C++编译器，对标gcc |
| ar | 将.c文件生成为静态库/动态库，而不是.elf |
| objcopy | 将可执行文件转化为.bin |
| objdump | 将可执行文件反汇编为汇编文件 |
| readelf | 读取.elf文件 |
| ld | 链接器，配合链接脚本完成段表合并和重定位，生成.elf可执行文件 |
| gdb | 调试器，用于.elf文件的debug |

##### 1.1. 交叉编译器
如果说ar、ld这些是gcc家族的兄弟姐妹，那交叉编译器就是与gcc同宗的隔壁家族。gcc编译得到的.elf文件，只能在当前机器上运行，不可以跨架构执行，比如在x86架构处理器（AMD/Intel）上使用gcc编译得到main.elf，就不能放到arm架构的处理器上执行。
于是好邻居交叉编译器就盘下了这一块生意，它允许程序在x86上编译，然后在arm上运行；至于ar、ld等功能，交叉编译器也一应俱全，与gcc别无二致。
交叉编译器家族中有好几个分支，需要视具体情况择一使用。

| 交叉编译 | 描述 |
| --- | ----- |
| arm-none-eabi- | 适用于裸核运行, 如arm-none-eabi-gcc |
| arm-linux-gnueabihf- | 适用于32位处理器, 如arm-linux-gnueabihf-gcc |
| aarch64-none-linux-gnu | 适用于64位处理器, 如aarch64-none-linux-gnu-gcc |

比如gcc的各个兄弟姐妹，可以用交叉编译器举几个用例：
```shell
# ----------------------------------------------------------------------
# 编译器: 
    arm-none-eabi-gcc main.c -o main

# ----------------------------------------------------------------------
# 链接器: 
    # 指定链接脚本Aboot.lds
    arm-none-eabi-ld -TAboot.lds main.o -o main     

    # 指定.text段的地址0x80000000, 该值会覆盖链接脚本中所定义的地址    
    arm-none-eabi-ld -Ttext 0x80000000 main.o -o main

# ----------------------------------------------------------------------
# 反汇编: 
    # 查看汇编文件内容
    arm-none-eabi-objdump -S main.o            

    # 生成汇编文件.dis; -D: 显示所有汇编信息; -m: 指定处理器架构(arm)         
    arm-none-eabi-objdump -D -m arm main.elf > main.dis

# ----------------------------------------------------------------------
# 转换bin文件(elf文件去除调试信息):
    # 可执行文件main(elf)转换为main.bin; -O: 指定输出类型(binary二进制)
    arm-none-eabi-objcopy -O binary main main.bin

# ----------------------------------------------------------------------
# 编译时给源代码传递宏定义: -D
    # 编译源程序时顺便传递宏"KERNEL"给代码; 需注意-DKERNEL中间没有空格
    arm-none-eabi-gcc -o main main.c -DKERNEL

# ----------------------------------------------------------------------
# 查看(.rel)段的信息:
    # 查看u-boot文件的.rel段, 并输送至管道less. -r表示查看.rel
    arm-none-eabi-readelf -r u-boot | less

# ----------------------------------------------------------------------
# 查看可执行文件main是否含有debug信息:
    # 查看可执行文件main是否含有debug信息, 如无调试信息, 不可被gdb调试
    arm-none-eabi-readelf -S main | grep debug 
```

##### 1.2. 静态库与动态库
（敬请期待）

##### 1.3. gdb
（敬请期待）

##### 1.4. 内建函数
（敬请期待）

-----------------------------------------------------------------------------
#### 2. Makefile
假设现在有12个文件，这样子排布：
```
.
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir2
│   ├── a.c
│   ├── b.c
│   └── dir3
│       ├── 1.h
│       ├── 2.h
│       ├── 3.h
│       └── 4.c
└── main.c
```

现在要将它们合并生成最终的可执行文件main.elf，可以这么做：
```shell
arm-none-eabi-gcc dir1/1.c dir1/2.c dir1/3.c dir1/4.c dir1/5.c dir2/a.c dir2/b.c dir2/dir3/4.c main.c -I dri2/dir3 -o main.elf
```

这是一串相对较长的编译命令；当我们把文件夹扩展，变成这样：
```
.
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir2
│   ├── a.c
│   ├── b.c
│   └── dir3
│       ├── 1.h
│       ├── 2.h
│       ├── 3.h
│       └── 4.c
├── dir4
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir5
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
└── main.c
```

可以想象最后的编译命令该有多长。
直接使用gcc，不但灵活性不高，且随着文件越多，遗漏和出错的几率也越大。最好是不管有多少个文件，都能用一条简单的指令搞定。比如写个脚本：
```shell
#!/bin/sh

# author: Yang Yujun
# created on: 2024.10.06

target=main
cc=gcc

# 搜索路径
dir=(. dir1 dir2 dir2/dir3)
src=
heads=

for i in ${dir[*]}; do
# 取出当前路径下的所有.c
# 务必带括号, 保证src被当成数组处理 (即: 各元素间保留空格)
    src+=(`find $i -maxdepth 1 -type f | grep -E "\.c$"`)

# 如果当前路径下有.h文件, 则保存当前目录
# 各头文件路径需要加上-I前缀, 以表示指定路径
    inc=(`find $i -maxdepth 1 -type f | grep -E "\.h$"`)
    if [ ! -z $inc ]; then
        heads+=(-I $i)
    fi
done
unset inc

echo ${src[*]}
echo ${heads[*]}

if [ -a $target ]; then
    rm -f $target
fi

# 调用gcc, 开始编译
$cc ${src[*]} ${heads[*]} -o $target

unset i
unset src
unset heads
unset dir
unset cc
unset target
```

终端输入“./cc.sh”即可编译完成；不管dir1和dir2下有几百还是上千个.c，脚本都能适用。如果再新建一个dir4，只需修改变量dir，增加新路径即可。
如果把cc.sh改成Makefile.sh，本章节将到此结束……
事实上，Makefile是一个有着特定语法的编译脚本，它和shell类似，但语法不同。

##### 2.1. 目标与规则
先来看目标的写法：

```Makefile
$(target) : 依赖文件的集合
    <规则>
```

目标target是规则（命令）执行后想要的结果，希望通过某一条规则得到target；“依赖文件集合”是规则执行所需的中间文件。比如我们用gcc来生成main.o：
```shell
gcc main.c -c -o main.o
```

如果说这里的gcc编译语句是一条规则，那main.o就是我们使用gcc最终想要得到的文件，是一个目标；main.c则是生成main.o所需的依赖文件。Makefile可以这样表示：
```Makefile
main.o : main.c
    gcc main.c -c -o main.o
```

Makefile编译时会检查依赖文件和目标文件的日期，若依赖文件的日期比目标文件新，表示需更新：编译时会生成新的目标文件，否则跳过。
不过，命令“gcc main.c -c -o main.o”已经体现了目标和依赖文件，再套用格式的话就会显得重复多余。假设需要3个依赖文件：
```Makefile
main.o : main.c 1.c 2.c
    gcc main.c 1.c 2.c -c main.o
```

其实，一般用“：”结尾的表达式也是一个目标，比如：
```Makefile
all:
    gcc main.c -c -o main.o
```

这样便省去了重复写依赖文件的麻烦。但光看all这个名字，和底下gcc命令的内容并没有太大关系，类似的还有：
```Makefile
clean:
    rm -rf main.o
```

故，all和clean充当了一个类似函数的作用，调用all的时候执行gcc，调用clean的时候执行rm。终端可以直接调用它们：
```shell
make all    # 执行目标all ---> gcc main.c -c -o main,o
make clean  # 执行目标clean ---> rm -rf main.o
```

像这种写法的目标被称为伪目标，需要手动调用才能执行。伪目标建议使用“.PHONY”进行声明，以告诉Makefile不需要依赖文件。完整的Makefile为：
```Makefile
.PHONY  all clean

all:
    gcc main.c -c -o main.o

clean:
    rm -rf main.o
```

all是Makefile中的第一个目标，此时终端调用“make all”与调用“make”等价。除第一个目标外，其他目标都不能主动被Makefile调用，除非手动（比如clean）或者被目标all调用。

##### 2.2. 变量
在Makefile中定义变量有4种形式，以变量ARCH为例，打算为其赋值为arm：

```
形式1: ARCH ?= arm
判断ARCH是否有值(是否初次定义), 如无值, 则ARCH定义为arm; 否则跳过此赋值语句

形式2: ARCH := arm
强制赋值, 不管ARCH有没有值, 直接令它为arm; 这个含义和数学的"="一样

形式3: ARCH  = arm
假设arm也是一个变量, 它可能是这样写的:
    arm  := 1
    ARCH = arm
    arm  := 2
    那么ARCH的最终结果为2, 而不是1; 即, ARCH就是arm的一个"影子", arm到哪它就到哪

形式4: ARCH += arm
新增赋值, 可能ARCH原来已经有值, 如ARCH := x86; 经过"+="后就变成了"x86 arm"; 如果ARCH之前无值, 则"+="类似于":="
```

和shell一样，有一类变量是固有变量，即Makefile自带，并且有特殊意义的变量名。
| 变量 | 意义 |
| --- | ----- |
| $@ | 目标文件 |
| $< | 第一个依赖文件 |
| $^ | 所有的依赖文件 |
| $? | 比目标文件新的依赖文件 |
| VPATH | 指定源文件的搜索目录 |

比如：
```Makefile
# 依赖文件$<: %.c; 
# 目标文件$@: %.o; 
# target: 目标名称
$(target) : %.o : %.c
    arm-linux-gnueabihf-gcc -c -o $@ $<
```

意思是每次取出一个依赖文件（.c），执行gcc编译后生成对应的目标文件（.o）。

##### 2.3. 通配符
通配符类似于shell里面的函数，常用的有：

```shell
wildcard    # 提取符合格式的所有文件. 用法: $(wildcard <格式>); 如: $(wildcard *.c)
foreach     # 从集合中逐一取出各个元素, 暂存到临时变量; 然后执行操作 (操作可以是另一个通配符). 用法: $(foreach <临时变量>, <集合>, <操作>); 如: $(foreach var, $(dirs), $(widcard $(var)/*.c))
patsubst    # 格式替换. 用法: $(patsubst <源格式>, <目标格式>, <文件>); 如: $(patsubst %, -I %, $(incs)); %表示任意格式, 给incs集合的每个元素前都加上-I
notdir      # 去除文件的路径, 仅保留文件名. 用法: $(notdir <文件>); 如: $(notdir /home/123.c)
addsuffix   # 给文件加上后缀. 用法: $(addsuffix <后缀>, <文件>); 如: $(addsuffix .d, $(file))
addprefix   # 给文件加上前缀. 用法: $(addprefix <前缀>, <文件>); 如: $(addprefix ./, $(file))
```

可以通过一个简单示例了解它们的用法。还是之前的目录结构：
```
.
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir2
│   ├── a.c
│   ├── b.c
│   └── dir3
│       ├── 1.h
│       ├── 2.h
│       ├── 3.h
│       └── 4.c
└── main.c
```

在该目录下（main.c所在的路径）新建一个“Makefile”文件：
```Makefile
# author:     Yang Yujun
# Created on: 2024.10.07

# 1. Makefile变量定义
# 每行开头缩进必须使用Tab制表符, 不可以使用空格代替!!!

# 1.1 定义目标文件名字
Target      := main
CC          := gcc

# 1.2 将所有源文件所在目录都赋值给Src_Dirs; 
# "."表示当前目录, 即文件夹的根目录(main.c所在位置); 
# (如果要换行, 行末需要加反斜杠, 类似C语言的#define)
Src_Dirs    := . dir1 dir2 \
               dir2/dir3

# 1.3 在本例子中, 头文件路径和源文件路径一样; 若不一样, 需仿照Src_Dirs的写法
Inc_Dirs    := $(Src_Dirs)

# 1.4 将所有源文件取出
# foreach:  循环提取, 将$(Src_Dirs)中的每一个文件夹名字提取出来, 赋给$(dir); 
#           比如$(dir) = folder1
# wildcard: 提取, 将所有满足某种格式的文件全部提取出来; 
#           这里提取的是$(dir)文件夹下的所有源文件
Srcs        := $(foreach dir, $(Src_Dirs), $(wildcard $(dir)/*.c))

# 1.5 接下来处理头文件, 编译时若要指定头文件, 要带"-I"前缀
# patsubst: 格式替换, 将符合"%"格式的文件替换为"-I %"; 
#           其实"%"即代表任何格式, 故此处可为所有头文件加上"-I"
Incs        := $(patsubst %, -I %, $(Inc_Dirs))

# 1.6 源文件生成目标文件, 还需要先编译成.o文件; 
# 这里定义一下.o文件的名字, 其实就是源文件将.c改成.o
# 后缀名更改, 可以使用".c=.o", 即后缀名换成.o, 文件名不变
Objs        := $(patsubst %, %, $(Srcs:.c=.o))

# 1.7 VPATH用来指定源文件的搜索目录, 文件夹较多时需要使用到此功能
VPATH       := $(Src_Dirs)

# ==============================================================================
# 2. 以下为Makefile的主体部分

# 2.1 声明一下伪目标, 避免重名引起误会
.PHONY: clean debug

# 2.2 伪目标: 依赖文件为$(Objs); 将寻找$(Objs)的位置
$(Target): $(Objs)
    $(CC) -o $(Target) $^
    
# 2.2 目标: $(Objs); 真正目标是生成各个.c对应的.o文件, 依赖文件是所有的.c文件
# "$(Objs)"可写可不写, 对于Target来说, 依赖文件都是$(Objs), 即.o的集合
$(Objs): %.o : %.c
    $(CC) $(Incs) -c -o $@ $<
    
# 2.3 伪目标clean, 不在上述的目标范围内, 不会主动运行; 可使用命令"make clean"来执行它
# for为shell的功能, Makefile需要"$$"来引用临时变量var
clean:
    for var in $(Src_Dirs); do rm -rf $$var/*.o; done
    rm -rf $(Target)

# 2.4 伪目标debug, 调试使用
debug:
    @echo "Objs =======> " $(Objs)
```

可以对比之前写的shell编译脚本“cc.sh”，原理大同小异。

##### 2.4. 条件判断与宏定义
类似于C语言的条件编译；
判断相等：ifeq；
不相等：ifneq。
假设先定义一个变量ARCH（ARCH := arm）：

```shell
# ARCH和空值做比较, 可用来判断ARCH是否已定义过; 若等于空值(未定义), 则判断成功
# 或者写成: ifndef $(ARCH)
ifeq  ($(ARCH),)

# 判断ARCH是否等于arm; 这里肯定是判断成功了
ifeq  ($(ARCH), arm)

# 和ifeq ($(ARCH),)同理; 若不等于空值(已定义), 则判断成功
ifneq ($(ARCH),)

# 判断ARCH是否不等于arm; 我们这里已经定义了ARCH等于arm, 所以此判断不为真
ifneq ($(ARCH), arm)
```

格式和条件编译类似，需使用格式：ifeq ... else ... endif。
除了ifeq之外，Makefile也支持ifdef/ifndef，效果同ifeq判断变量是否为空。
Makefile可以接受外部传入的宏定义，比如之前的Makefile，编译器可以增加可选功能：
```Makefile
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
CC          := arm-linux-gnueabihf-gcc
else
CC          := gcc
endif
else
CC          := gcc
endif
```

编译时在终端输入：
```shell
make CONFIG_ARCH=arm
```

最终将使用编译器arm-linux-gnueabihf-gcc，而不是gcc。
Makefile也可以给编译的依赖文件、目标文件传入宏定义，使用“-D”前缀即可。比如有一个文件template.c：
```c
/* template.c */

#include <stdio.h>

int main(unsigned int argc, char **argv)
{
#ifdef CONFIG_PRINT
    printf("welcome to test!\n");
#endif

    return 0;
}
```

显然当前文件并没有定义宏CONFIG_PRINT，无法打印；然后我们给它写一个简单Makefile：
```Makefile
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
CC          := arm-linux-gnueabihf-gcc
else
CC          := gcc
endif
else
CC          := gcc
endif

all:
    $(CC) template.c -DCONFIG_PRINT -o template.elf
```

宏CONFIG_PRINT最终通过Makefile传入template.c，printf函数正常调用。

##### 2.5. 函数
Makefile也可以创建内部函数，使用“define”即可。有点像python的“def”。如：

```Makefile
# 函数print
define print
    @echo $(0), $(1), $(2)
endef
```

调用函数可以使用“$(call <函数名>)”，如：
```Makefile
# 打印: print, welcome, xiaoming
# $0 = print, $1 = "welcome", $2 = "xiaoming"
$(call print, "welcome", "xiaoming")
```

完整示例如下：
```Makefile
# author:     Yang Yujun
# Created on: 2024.10.07

TARGET  := template
CC      := gcc

# 定义函数"compile"
define compile
    $(CC) $(1) -DCONFIG_PRINT -o $(2)
endef

# 定义函数"clear"
define clear
    rm -rf $(1)
endef

# call
# 参数0: $0 = clear
# 参数1: $1 = $(TARGET).elf
# 使用my_clear来替代整个调用
my_clear := $(call clear, $(TARGET).elf)

# call
# 参数0: $0 = compile
# 参数1: $1 = $(TARGET).c
# 参数2: $2 = $(TARGET).elf
all:
    $(call compile, $(TARGET).c, $(TARGET).elf)

clean:
    $(my_clear)

# 函数print
define print
    @echo $(0), $(1), $(2)
endef

debug:
    $(call print, "welcome", "xiaoming")
```

##### 2.6. 多级Makefile
有时候源文件处于多个文件夹内，比如前面的例子：
```
.
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir2
│   ├── a.c
│   ├── b.c
│   └── dir3
│       ├── 1.h
│       ├── 2.h
│       ├── 3.h
│       └── 4.c
└── main.c
```

如果只有一个Makefile，将面临几个问题：
1）该Makefile需要知道有多少层文件夹，每层都有哪些文件夹；当某个文件夹新增子文件夹后，可能需要对应修改Makefile；
2）无法自由选择哪些.c文件需要编译，哪些不需要（并不是所有的源文件都要参与编译）。
当前文件夹下有多少子文件夹，哪些文件需要编译，其实最清楚的就是“当前文件夹”自己，就好像一个单位有10个部门，每个部门又各有10个组，单位的总经理，甚至部门经理都不一定知道某个组的员工叫什么，长什么样，但该组的组长一定知道；绩效考核一般也由组长来评定，而各组组长的考核又交给部门经理来评定，最后由总经理来评各部门经理。不考虑人为因素的情况下，这样做是比较容易管理员工的方式。
“当前文件夹”要管理手下的文件和子文件夹，就需要创建一个属于自己的Makefile，然后做三件事情：
- 能够被上层Makefile调用；
- 能够编译当前文件夹的各个文件；
- 能够调用下层Makefile。

前文各种引例都是实现的第2点，已无需再做过多表述；先来看第3点。顶层Makefile一般使用“-C”进入到下层文件夹。如：
```shell
make -C dir1
```

从而执行到dir1目录的Makefile（需dir1目录下也存在一个Makefile，否则报错）。相对地，dir1/Makefile就可以被上层调用。
子层Makefile需要编译当前文件夹下的源文件，并传递给顶层，由顶层Makefile来链接各级的.o文件，合并生成最终的可执行文件。即子层Makefile也要有相应的目标和规则，再就是需要一个全局变量，传递给各自的.o文件。
看个例子。首先各级子目录都准备一个Makefile：
```
.
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   ├── 5.c
│   └── Makefile
├── dir2
│   ├── a.c
│   ├── b.c
│   ├── dir3
│   │   ├── 1.h
│   │   ├── 2.h
│   │   ├── 3.h
│   │   ├── 4.c
│   │   └── Makefile
│   └── Makefile
├── main.c
└── Makefile
```

处于最底层的子目录（比如这里的dir3）首先将自身目录下的所有.c文件编译成对应的.o，然后将这些.o合并为一个总的.o文件（就叫它built-in.o）；然后上一层目录（dir2）也将自身目录下所有的.c文件编译成对应的.o，再和它下一级目录（dir3）的built-in.o合并，生成一个新的built-in.o，这个新文件即代表了本目录下所有的.o文件(包括下级目录的所有.o）；以此类推，从底层直至顶层，最终工程目录（即main.c所在目录）下也得到一个built-in.o。查看最终工程目录结构：
```
.
├── built-in.o
├── dir1
│   ├── 1.c
│   ├── 1.o
│   ├── 2.c
│   ├── 2.o
│   ├── 3.c
│   ├── 3.o
│   ├── 4.c
│   ├── 4.o
│   ├── 5.c
│   ├── 5.o
│   ├── built-in.o
│   └── Makefile
├── dir2
│   ├── a.c
│   ├── a.o
│   ├── b.c
│   ├── b.o
│   ├── built-in.o
│   ├── dir3
│   │   ├── 1.h
│   │   ├── 2.h
│   │   ├── 3.h
│   │   ├── 4.c
│   │   ├── 4.o
│   │   ├── built-in.o
│   │   └── Makefile
│   └── Makefile
├── main.c
├── main.o
└── Makefile
```

即：
```shell
# 1) .c ===> .o
dir3: 4.c ===> 4.o
dir2: a.c b.c ===> a.o b.o
dir1: 1.c 2.c 3.c 4.c 5.c ===> 1.o 2.o 3.o 4.o 5.o
顶层: main.c ===> main.o

# 2) .o ===> built-in.o
dir3: 4.o ===> built-in.o
dir2: dir3/built-in.o a.o b.o ===> built-in.o
dir1: 1.o 2.o 3.o 4.o 5.o ===> built-in.o
顶层: dir1/built-in.o dir2/built-in.o main.o ===> built-in.o

# 3) built.o ===> main.elf
顶层: ./built-in.o ===> main.elf
```

依照这一整套思路，接下来完成各级Makefile。先看顶层实现：
```Makefile
# Author:       Yang Yujun
# Created on:   2024.10.08

# 1. Makefile变量定义
TARGET      :=  main
BUILT_IN    :=  built-in.o

COMPILE     :=

# 适应arm, arm64, x86 (默认为x86), 选择对应编译器
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
COMPILE     :=  arm-linux-gnueabihf-
else ifeq ($(CONFIG_ARCH), arm64)
COMPILE     :=  aarch64-none-linux-gnu-
endif
endif

CC          :=  $(COMPILE)gcc
LD          :=  $(COMPILE)ld

DIRS        :=  $(shell pwd)
SRC_DIRS    :=  $(DIRS)/dir1    \
                $(DIRS)/dir2
INC_DIRS    :=  $(DIRS)/dir2/dir3
INCS        :=  $(patsubst %, -I %, $(INC_DIRS))

SRCS        :=  $(wildcard $(DIRS)/*.c)
OBJS        :=  $(patsubst %, %, $(SRCS:.c=.o))

# 得到依赖文件; .d文件表示当前.c文件包含的所有头文件路径(含C标准库头文件)
# 有时候修改.h, 并不能让.c重新编译, 这时候就要依靠.d文件
DEPS        :=  $(addsuffix .d, $(OBJS))
# 当前路径需编译生成的目标built-in.o
BUILT       :=  $(DIRS)/$(BUILT_IN)

# 下级目录已编译好的的built-in.o
ifneq ($(SRC_DIRS),)
SUB_BUILT   :=  $(patsubst %, %/$(BUILT_IN), $(SRC_DIRS))
else
SUB_BUILT   :=
endif

# 变量导出作为全局变量, 下层Makefile也能使用
export CC LD INCS BUILT_IN

# ==============================================================================
# 2. Makefile主体
# all目标必须防止include前面, 否则无法成为第一目标 (保证make和make all等价)
all: $(TARGET)

# 和C语言的#include完全相同, DEPS会被完全展开在此
# include: 如果包含的内容暂时不存在, make进程会立即报错并终止;
# -include: 如果包含的内容暂时不存在, make会暂时容忍, 等各个目标执行完之后再回来检查
# include前面不可以使用制表符缩进!
-include $(DEPS)

# 空目标, 无依赖文件, 也没有规则, 无法确定是不是最新, 故每次make时都会重新编译此目标
force:
.PHONY: all force clean dep_clean debug

# 将最终的built-in.o编译为main; 加上force作为依赖, 每次make时都会重新编译TARGET
# 因为.o被中转太多, 可能.c已经更新, 但BUILT还没有编译换新, 导致TARGET认为不需要更新,
# 于是BUILT规则不执行, 连累.o也不更新; 需加上force强制解除这一串不良反应
$(TARGET): $(BUILT) force
    $(CC) -o $@ $(BUILT)

# built-in.o由下级目录的built-in.o和本目录所有.o合并得到
$(BUILT): $(SUB_BUILT) $(OBJS) force
    $(LD) -r -o $@ $(SUB_BUILT) $(OBJS)

# 去下级目录执行Makefile, 让下级目录的built-in.o先生成
$(SUB_BUILT) : force
    @for var in $(SRC_DIRS); do make -C $$var all; done
    
# 编译本目录下的.c
# -MD等价于: -M -MF $@.d
# -M: 自带-E选项, 如: gcc -M main.c, 等价于gcc -M -E main.c, 即预处理
#       最终将显示main.c的头文件依赖关系(包括C标准库) ("-M"不会生成.d文件)
# -MM: 功能同-M, 但不包括C标准库
# -MF: 生成依赖文件.d, 用于指定文件名称. 如: gcc -M -MF main.c.d main.c
#       相当于将-M输出的内容保存到main.c.d中去
# -MD: -M -MF的合体, 但不含-E选项, 使用gcc时会直接编译生成可执行文件
#       不需要指定.d文件名, 直接自动使用.o文件名称, 如: gcc -MD main.c
#       将得到两个文件: main.d和main.o
# gcc -Wp,-MD,main.o.d -c -o main.o main.c: 使用-Wp -MD来指定.d文件的名称
$(OBJS): %.o : %.c force
    $(CC) -Wp,-MD,$@.d $(INCS) -c -o $@ $<
    
# 清除也需要递归执行, 先清下级目录的
clean:
    @for var in $(SRC_DIRS); do make -C $$var clean; done
    rm -rf *.o *.d
    rm -rf $(TARGET)

dep_clean:
    @for var in $(SRC_DIRS); do make -C $$var dep_clean; done
    rm -rf *.d

debug:
    @for var in $(SRC_DIRS); do make -C $$var debug; done
    @echo "OBJS         ===>" $(OBJS)
    @echo "DEPS         ===>" $(DEPS)
    @echo "SUB_BUILT    ===>" $(SUB_BUILT)
    @echo "BUILT        ===>" $(BUILT)
```

顶层Makefile使用“-C”进入子目录dir1和dir2，执行它们的Makefile。现在看dir1目录下的Makefile：
```Makefile
# 1. Makefile变量定义
DIRS        :=  $(shell pwd)
SRC_DIRS    :=

SRCS        :=  $(wildcard $(DIRS)/*.c)
OBJS        :=  $(patsubst %, %, $(SRCS:.c=.o))
DEPS        :=  $(addsuffix .d, $(OBJS))
BUILT       :=  $(DIRS)/$(BUILT_IN)

ifneq ($(SRC_DIRS),)
SUB_BUILT   :=  $(patsubst %, %/$(BUILT_IN), $(SRC_DIRS))
else
SUB_BUILT   :=
endif

# 变量导出作为全局变量, 下层Makefile也能使用
export CC LD INCS BUILT_IN

# ==============================================================================
# 2. Makefile主体
all: $(BUILT)
-include $(DEPS)

force:
.PHONY: all force clean dep_clean debug

$(BUILT): $(SUB_BUILT) $(OBJS) force
    $(LD) -r -o $@ $(SUB_BUILT) $(OBJS)

$(SUB_BUILT): force
    @for var in $(SRC_DIRS); do make -C $$var all; done
    
$(OBJS): %.o : %.c force
    $(CC) -Wp,-MD,$@.d $(INCS) -c -o $@ $<
    
clean:
    @for var in $(SRC_DIRS); do make -C $$var clean; done
    rm -rf *.o *.d

dep_clean:
    @for var in $(SRC_DIRS); do make -C $$var dep_clean; done
    rm -rf *.d

debug:
    @for var in $(SRC_DIRS); do make -C $$var debug; done
    @echo "OBJS         ===>" $(OBJS)
    @echo "DEPS         ===>" $(DEPS)
    @echo "SUB_BUILT    ===>" $(SUB_BUILT)
    @echo "BUILT        ===>" $(BUILT)
```

和顶层写极为相似，只是少了生成TARGET的步骤。后面的dir2、dir3和dir1更是一模一样，只有SRC_DIRS可能不同，因为这里是填下级目录列表的。比如dir2要用于检索dir3：
```Makefile
# 1. Makefile变量定义
DIRS        :=  $(shell pwd)
SRC_DIRS    :=  $(DIRS)/dir3
```

最终相当于同一份Makefile拷贝4份。
重复的规则和变量定义对开发者来说并不友好，最好是写一份公共的Makefile，然后各级Makefile通过include或直接调用的方式取用里面的规则，这样各级Makefile的内容就简化了。

方法1：通过include的方式引入公共Makefile：
```Makefile
# -----------------------------------------------------------------------------
# 公共Makefile: Makefile.include
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 1. Makefile变量定义
DIRS        ?=  $(shell pwd)
# 指定子目录 (一般由各级Makefile自己指定, 此处保留不做处理)
SRC_DIRS    ?=

SRCS        :=  $(wildcard $(DIRS)/*.c)
OBJS        :=  $(patsubst %, %, $(SRCS:.c=.o))
DEPS        :=  $(addsuffix .d, $(OBJS))
BUILT       :=  $(DIRS)/$(BUILT_IN)

ifneq ($(SRC_DIRS),)
SUB_BUILT   :=  $(patsubst %, %/$(BUILT_IN), $(SRC_DIRS))
else
SUB_BUILT   :=
endif

# 变量导出作为全局变量, 下层Makefile也能使用
export CC LD INCS BUILT_IN MK_INC

# 2. Makefile主体
build: $(BUILT)
-include $(DEPS)

force:
.PHONY: build force clean dep_clean debug

$(BUILT): $(SUB_BUILT) $(OBJS) force
    $(LD) -r -o $@ $(SUB_BUILT) $(OBJS)

$(SUB_BUILT): force
    @for var in $(SRC_DIRS); do make -C $$var build; done
    
$(OBJS): %.o : %.c force
    $(CC) -Wp,-MD,$@.d $(INCS) -c -o $@ $<
    
clean:
    @for var in $(SRC_DIRS); do make -C $$var clean; done
    rm -rf *.o *.d

dep_clean:
    @for var in $(SRC_DIRS); do make -C $$var dep_clean; done
    rm -rf *.d

debug:
    @for var in $(SRC_DIRS); do make -C $$var debug; done
    @echo "OBJS         ===>" $(OBJS)
    @echo "DEPS         ===>" $(DEPS)
    @echo "SUB_BUILT    ===>" $(SUB_BUILT)
@echo "BUILT        ===>" $(BUILT)

# -----------------------------------------------------------------------------
# 顶层Makefile
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 1. Makefile变量定义
TARGET      :=  main
BUILT_IN    :=  built-in.o
INCLUDE_MK  :=  Makefile.include

COMPILE     :=

# 适应arm, arm64, x86 (默认为x86), 选择对应编译器
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
COMPILE     :=  arm-linux-gnueabihf-
else ifeq ($(CONFIG_ARCH), arm64)
COMPILE     :=  aarch64-none-linux-gnu-
endif
endif

CC          :=  $(COMPILE)gcc
LD          :=  $(COMPILE)ld

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    :=  $(DIRS)/dir1    \
                $(DIRS)/dir2

# 指定头文件目录
INC_DIRS    :=  $(DIRS)/dir2/dir3
INCS        :=  $(patsubst %, -I %, $(INC_DIRS))

# 指定Makefile.include所在路径
MK_INC      :=  $(DIRS)/$(INCLUDE_MK)

# 2. Makefile主体
# all目标必须放在include前面, 否则无法成为第一目标 (保证make和make all等价)
all: $(TARGET)

# 包含Makefile.include
include $(MK_INC)

# 将最终的built-in.o编译为main (elf)
$(TARGET): build force
    $(CC) -o $@ $(BUILT)    

distclean:
    make clean
rm -rf $(TARGET)

# -----------------------------------------------------------------------------
# Makefile (子层dir1)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    :=

# 包含Makefile.include
include $(MK_INC)

# -----------------------------------------------------------------------------
# Makefile (子层dir2)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    := $(shell pwd)/dir3

# 包含Makefile.include
include $(MK_INC)

# -----------------------------------------------------------------------------
# Makefile (子层dir3)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    :=

# 包含Makefile.include
include $(MK_INC)
```

方法2：通过指定调用公共Makefile的方式（需使用“make -f”）：
```Makefile
# -----------------------------------------------------------------------------
# 公共Makefile: Makefile.build
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 目标要放在include之前, 否则build无法被当成第一目标
_build:
include Makefile

# 1. Makefile变量定义
DIRS        ?=  $(shell pwd)
# 指定子目录 (一般由各级Makefile自己指定, 此处保留不做处理)
SRC_DIRS    ?=

SRCS        :=  $(wildcard $(DIRS)/*.c)
OBJS        :=  $(patsubst %, %, $(SRCS:.c=.o))
DEPS        :=  $(addsuffix .d, $(OBJS))
BUILT       :=  $(DIRS)/$(BUILT_IN)

ifneq ($(SRC_DIRS),)
SUB_BUILT   :=  $(patsubst %, %/$(BUILT_IN), $(SRC_DIRS))
else
SUB_BUILT   :=
endif

# 变量导出作为全局变量, 下层Makefile也能使用
export CC LD INCS BUILT_IN MK_BUILD

# 2. Makefile主体
-include $(DEPS)

_force:
.PHONY: _build _force _clean dep_clean _debug

# 依赖文件$(BUILT)不可以是多个built-in.o, 以免重复调用目标$(BUILT)
_build: $(BUILT) $(OBJS) _force
    $(LD) -r -o $(BUILT) $(SUB_BUILT) $(OBJS)

$(BUILT): _force
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _build; done
    
$(OBJS): %.o : %.c _force
    $(CC) -Wp,-MD,$@.d $(INCS) -c -o $@ $<
    
_clean:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _clean; done
    rm -rf *.o *.d

dep_clean:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) dep_clean; done
    rm -rf *.d

_debug:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _debug; done
    @echo "OBJS         ===>" $(OBJS)
    @echo "DEPS         ===>" $(DEPS)
    @echo "SUB_BUILT    ===>" $(SUB_BUILT)
@echo "BUILT        ===>" $(BUILT)

# -----------------------------------------------------------------------------
# 顶层Makefile
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 1. Makefile变量定义
TARGET      :=  main
BUILT_IN    :=  built-in.o
BUILD_MK    :=  Makefile.build

COMPILE     :=

# 适应arm, arm64, x86 (默认为x86), 选择对应编译器
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
COMPILE     :=  arm-linux-gnueabihf-
else ifeq ($(CONFIG_ARCH), arm64)
COMPILE     :=  aarch64-none-linux-gnu-
endif
endif

CC          :=  $(COMPILE)gcc
LD          :=  $(COMPILE)ld

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    :=  $(DIRS)/dir1    \
                $(DIRS)/dir2

# 指定头文件目录
INC_DIRS    :=  $(DIRS)/dir2/dir3
INCS        :=  $(patsubst %, -I %, $(INC_DIRS))

BUILT       :=  $(DIRS)/$(BUILT_IN)

# 指定Makefile.build所在路径
MK_BUILD    :=  $(DIRS)/$(BUILD_MK)

# 2. Makefile主体
# all目标必须放在前面, 否则无法成为第一目标 (保证make和make all等价)
all: $(TARGET)
force:
.PHONY: all force clean distclean debug

# 将最终的built-in.o编译为main (elf)
$(TARGET): $(BUILT) force
    $(CC) -o $@ $(BUILT)

# 指定通用Makefile生成built-in.o
$(BUILT): force
    make -f $(MK_BUILD) _build

clean:
    make -f $(MK_BUILD) _clean

distclean:
    make clean
    rm -rf $(TARGET)

debug:
    make -f $(MK_BUILD) _debug

# -----------------------------------------------------------------------------
# Makefile (子层dir1)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    :=

# -----------------------------------------------------------------------------
# Makefile (子层dir2)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    := $(shell pwd)/dir3

# -----------------------------------------------------------------------------
# Makefile (子层dir3)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 指定子目录
SRC_DIRS    :=
```

不管是方式1还是方式2，都是将DIRS和SRC_DIRS路径下的.c全部编译为.o，虽然看起来很方便，但无法自由选择哪些.c应该编译，哪些不需要；比如一个工程项目，有全志芯片的初始化代码，有瑞芯微的初始化代码，当用户使用ti芯片时，全志和瑞芯微的初始化代码都不应该被调用，因为芯片型号根本不对版。那既然都不调用，干脆连编译都剔除掉，不正好节省最终.bin可执行文件的资源吗？
从前面的各个Makefile可知，.o用OBJS变量来存储，我们干脆把它单独拿出来，不再通过patsubst获取.o集合。如下：
```Makefile
# -----------------------------------------------------------------------------
# 公共Makefile: Makefile.include
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 目标要放在include之前, 否则build无法被当成第一目标
_build:

SRC_DIRS    :=
OBJS        :=

include Makefile

# 1. Makefile变量定义
DIRS        ?=  $(shell pwd)
BUILT       :=  $(DIRS)/$(BUILT_IN)

ifneq ($(OBJS),)
DEPS        :=  $(addsuffix .d, $(OBJS))
else
DEPS        :=
endif

ifneq ($(SRC_DIRS),)
SUB_BUILT   :=  $(patsubst %, %/$(BUILT_IN), $(SRC_DIRS))
else
SUB_BUILT   :=
endif

# 变量导出作为全局变量, 下层Makefile也能使用
export CC LD INCS BUILT_IN MK_BUILD

# 2. Makefile主体
ifneq ($(DEPS),)
-include $(DEPS)
endif

_force:
.PHONY: _build _force _clean dep_clean _debug

# 依赖文件$(BUILT)不可以是多个built-in.o, 以免重复调用目标$(BUILT)
_build: $(BUILT) $(OBJS) _force
    $(LD) -r -o $(BUILT) $(SUB_BUILT) $(OBJS)

$(BUILT): _force
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _build; done
    
$(OBJS): %.o : %.c _force
    $(CC) -Wp,-MD,$@.d $(INCS) -c -o $@ $<
    
_clean:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _clean; done
    rm -rf *.o *.d

dep_clean:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) dep_clean; done
    rm -rf *.d

_debug:
    @for var in $(SRC_DIRS); do make -C $$var -f $(MK_BUILD) _debug; done
    @echo "OBJS         ===>" $(OBJS)
    @echo "DEPS         ===>" $(DEPS)
    @echo "SUB_BUILT    ===>" $(SUB_BUILT)
    @echo "_BUILT       ===>" $(_BUILT)

# -----------------------------------------------------------------------------
# 顶层Makefile
#
# Author:       Yang Yujun
# Created on:   2024.10.08

# 1. Makefile变量定义
TARGET      :=  main
BUILT_IN    :=  built-in.o
BUILD_MK    :=  Makefile.build

COMPILE     :=

# 适应arm, arm64, x86 (默认为x86), 选择对应编译器
ifdef CONFIG_ARCH
ifeq ($(CONFIG_ARCH), arm)
COMPILE     :=  arm-linux-gnueabihf-
else ifeq ($(CONFIG_ARCH), arm64)
COMPILE     :=  aarch64-none-linux-gnu-
endif
endif

CC          :=  $(COMPILE)gcc
LD          :=  $(COMPILE)ld

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    +=  $(DIRS)/dir1    \
                $(DIRS)/dir2
OBJS        +=  $(DIRS)/main.o

# 指定头文件目录
INC_DIRS    :=  $(DIRS)/dir2/dir3
INCS        :=  $(patsubst %, -I %, $(INC_DIRS))

BUILT       :=  $(DIRS)/$(BUILT_IN)

# 指定Makefile.build所在路径
MK_BUILD    :=  $(DIRS)/$(BUILD_MK)

# 2. Makefile主体
# all目标必须放在前面, 否则无法成为第一目标 (保证make和make all等价)
all: $(TARGET)
force:
.PHONY: all force clean distclean debug

# 将最终的built-in.o编译为main (elf)
$(TARGET): $(BUILT) force
    $(CC) -o $@ $(BUILT)

# 指定通用Makefile生成built-in.o
$(BUILT): force
    make -f $(MK_BUILD) _build

clean:
    make -f $(MK_BUILD) _clean

distclean:
    make clean
    rm -rf $(TARGET)

debug:
    make -f $(MK_BUILD) _debug

# -----------------------------------------------------------------------------
# Makefile (子层dir1)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    +=

# 指定需编译的文件
OBJS            +=  $(DIRS)/1.o $(DIRS)/2.o $(DIRS)/3.o
OBJS            +=  $(DIRS)/4.o $(DIRS)/5.o

# -----------------------------------------------------------------------------
# Makefile (子层dir2)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    +=  $(DIRS)/dir3

# 指定需编译的文件
OBJS            +=  $(DIRS)/a.o $(DIRS)/b.o

# -----------------------------------------------------------------------------
# Makefile (子层dir3)
#
# Author:       Yang Yujun
# Created on:   2024.10.08

DIRS        :=  $(shell pwd)

# 指定子目录
SRC_DIRS    +=

# 指定需编译的文件
OBJS        +=  $(DIRS)/4.o
```

以后我们要经常和这一种Makefile构建方式打交道（即单独配置OBJS），事实上，uboot和linux内核也常使用该方式。
值得一提的是，这几套Makefile在make时可能会报警告：覆盖关于目标“xxxx/built-in.o”的配方，这是因为Makefile.build和顶层Makefile定义了同一个$(BUILT)目标，在include Makefile之后引发了目标重复，即配方覆盖。要消除这个警告也简单，将顶层Makfile的$(BUILT)目标与$(TARGET)目标合并即可：
```Makefile
# 顶层Makefile

# 将最终的built-in.o编译为main (elf)
# 指定通用Makefile生成built-in.o
$(TARGET): force
    make -f $(MK_BUILD) _build
    $(CC) -o $(TARGET) $(BUILT)
```

-----------------------------------------------------------------------------
#### 3. CMake
鉴于汇编的复杂，引入了C语言编程的方式，也就是通过编写C语言来自动生成汇编代码；而鉴于Makefile的复杂，出现了许多Makefile的自动生成工具，CMake就是其中之一。
Makefile是一个调用gcc的自动化编译脚本，CMake则是调用make的自动化编译脚本，即通过写CMake脚本的方式生成Makefile，再由Makefile完全代码编译工作，也就是传说中的“套娃”。CMake有自己特定的语法，但大多数都是封装好的函数，编写时更多关注函数的作用和传参格式，不需要细啃像Makefile里面的规则、通配符……。

##### 3.1. 内置变量
使用CMake之前需要先了解一些固有变量，身为一个脚本，拥有自己的固有变量是很正常的事情，毕竟shell和Makefile这两位大哥都具备这一点。
与$@、$0这种奇怪的变量名字不同，CMake的固有变量有着一股浓浓的环境变量的味道。且看：

```shell
CMAKE_SYSTEM                # 系统名称, 含版本号
CMAKE_SYSTEM_NAME           # 系统名称, 如linux
CMAKE_SYSTEM_VERSION        # 系统版本号
CMAKE_SYSTEM_PROCESSOR      # 处理器名称
UNIX                        # bool, 在所有类UNIX平台为TRUE
WIN32                       # bool, 在所有win32平台为TRUE
CMAKE_MAJOR_VERSION         # cmake主版本号, 如2.8.6中的2
CMAKE_MINOR_VERSION         # cmake次版本号, 如2.8.6中的8
CMAKE_PATCH_VERSION         # cmake补丁等级, 如2.8.6中的6
PROJECT_NAME                # 返回通过PROJECT定义的项目名称
CMAKE_C_COMPILE             # C编译器, 默认/usr/bin/gcc
CMAKE_CXX_COMPILE           # C++编译器, 默认/usr/bin/g++
CMAKE_C_FLAGS               # 编译C文件时的选项, 默认为空, 可通过set添加, 如: set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -O2 -g")
CMAKE_CXX_FLAGS             # 编译C++文件时的选项, 类似CMAKE_C_FLAGS
CMAKE_INCLUDE_PATH          # 添加头文件搜索路径, 默认为空; 配合find_file()以及find_path()使用
CMAKE_LIBRARY_PATH          # 添加库文件搜索路径, 默认为空; 配合find_library()使用
CMAKE_INSTALL_PREFIX        # 定义cmake安装的路径, 默认/usr/local
PROJECT_BINARY_DIR          # 运行cmake命令的目录. 通常是${PROJECT_SOURCE_DIR}/build, 同CMAKE_BINARY_DIR, <projectname>_BINARY_DIR
PROJECT_SOURCE_DIR          # 工程的根目录, 即源码所在目录; 同CMAKE_SOURCE_DIR, <projectname>_SOURCE_DIR
CMAKE_CURRENT_SOURCE_DIR    # 当前处理的CMakeList.txt所在的路径
CMAKE_CURRENT_BINARY_DIR    # target编译目录. set(EXECUTABLE_OUTPUT_PATH)不会影响此变量, 仅改变最终目标文件的存储路径
CMAKE_BUILD_TYPE            # 控制构建类型: None(default), Debug(生成调试信息), Release(发布版本). 此变量不会在configure的时候自动初始化, 需手动设置; 可在cmake时指定: cmake -DCMAKE_BUILD_TYPE=Debug
BUILD_SHARED_LIBS           # 将所有程序库的target设置为共享库. 如果未设置, 默认编译生成静态库
EXECUTABLE_OUTPUT_PATH      # 定义目标二进制可执行文件的存放位置, 默认为空
LIBRARY_OUTPUT_PATH         # 定义目标链接库文件的存放位置, 默认为空
```

##### 3.2. 函数
CMake大部分操作都是通过调用函数并传参实现的，包括变量定义、添加头文件路径、设置目标文件的名称等。常用函数如下：

```cmake
# 最小版本要求
cmake_minimum_required(VERSION 3.0)

# 设置工程名, 将影响PROJECT_SOURCE_DIR, PROJECT_BINARY_DIR, PROJECT_NAME
project(<project_name>)

# 将符合pattern格式的文件存储到var. 
# GLOB表示仅当前路径; GLOB_RECURSE表示当前路径及其子路径
file(GLOB/GLOB_SOURCE <var> <pattern>)

# 搜索dir路径下所有的源文件, 保存到var
aux_source_directory(<dir>, <var>)

# 将源文件集合sources添加到静态(STATIC)/动态(SHARED)库编译选项, 由var变量表示
add_library(<var> STATIC/SHARED ${sources})

# 将源文件集合sources添加到可执行程序编译选项, 由var变量表示
add_executable(<var> ${sources})

# 指定头文件路径
include_directories(<dirs>)

# 为特定的target指定头文件路径
target_include_directories(<target> PUBLIC/INTERFACE/PRIVATE <iterms>)

# 链接库(库当前不存在, 需在make阶段生成)
link_libraries(<iterms>)

# 链接库(库已存在)
find_libraries(<iterms>)

# 为特定的target指定链接库
target_link_libraries(<target> <iterms>)

# 使target目标依赖于target-main目标, 以保证target-main在target之前创建
add_dependencies(<target> <target-main>)

# 子目录, 用于编译时向下推进: 故子目录下必须含有CMakeLists.txt文件
add_subdirectories(<dir>)

# aaa路径下xxx.cmake的内容将被直接包含进来
include(<aaa/xxx.cmake>)

# 效果同include(aaa/xxx.cmake)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} aaa)
include(<xxx>)

# 定义并设置变量的值
set(<var> <value> ...)

# CACHE可以将变量定义在缓存文件CmakeCache.txt中, 下次编译时可读取
set(<var> <value> ... CACHE <type> <docstring> FORCE)

# 定义选项option_name, 可在编译时改变选项值, 如: cmake .. -Doption_name=ON
add_option(<option_name> ON/OFF)

# msg为打印信息; 此外效果同add_option
option(<option_name> "msg" ON/OFF)

# 添加编译参数, args可为: -g -Wall -std=c++11 -fexec-charset=GB2312 ...
add_compile_option(<args>)

# 条件语句, ()内容为条件变量
if(<cond>) ... else() ... endif()

# 循环体, 可将每个dir路径取出, 存到var
foreach(<var> <dirs>) ... endforeach()

# 打印, fmt用法类似printf. 
# 例: message(STATUS "CMAKE_SYSTEM_PROCESSOR is: " ${CMAKE_SYSTEM_PROCESSOR})
message(STATUS <fmt ...>)

# 添加宏, 如: add_definitions(-DDEBUG)
add_definitions(-D<macro>)

# 设置iterm的属性, 比如名字(OUTPUT_NAME)
set_target_properties(<iterm> PROPERTIES OUTPUT_NAME "name")

# 获取绝对路径名, 将dir对应的绝对路径保存到var
get_filename_component(<var> <dir> ABSOLUTE)

# 伪目标target, 操作命令为opt, 可以有多个opt, 但需要COMMAND来指定; 
# COMMENT为运行命令时的打印输出
add_custom_target(<target> COMMAND <opt> ... COMMENT "msg")
```

##### 3.3. 伪目标
CMake的伪目标最终就是Makefile的伪目标，通过前面的函数介绍，可知add_custom_target就是配置伪目标的具体函数。看几个例子：

- 伪目标：make self-clean
```cmake
add_custom_target(
    self-clean
    COMMAND make clean
    COMMAND rm -rf ${EXECUTABLE_OUTPUT_PATH}/*
    COMMAND rm -rf ${EXECUTABLE_ABOVE_DIR}/${PROJECT_NAME}
    COMMENT "make clean self"
)
```

- 伪目标：make distclean
```cmake
# DEPENDS: make distclean依赖于 make self-clean, 
#       ===> 故当执行make distclean时, make self-clean也会执行
add_custom_target(
    distclean
    COMMAND rm -rf ${PROJECT_BINARY_DIR}/*
    COMMENT "make clean all output files"
    DEPENDS self-clean                                                  
)
```

- 编译时同时运行的命令，在可执行文件生成后转化为.bin
```cmake
# TARGET: POST_BUILD, 在执行TARGET中的所有其它规则后运行
add_custom_command(
    TARGET ${PROJECT_NAME}                  
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary \
        ${EXECUTABLE_TARGET_OBJ} ${EXECUTABLE_TARGET_OBJ}.bin
    COMMENT "Output binary file"
)
```

- 伪目标：拷贝可执行文件（编译时运行）
```cmake
# ALL: 编译(make all)过程中同步执行, 可以不用手动敲make copy
add_custom_target(
    copy
    ALL                                                                 
    COMMAND cp ${EXECUTABLE_TARGET_OBJ}     ${EXECUTABLE_ABOVE_DIR}
    COMMAND cp ${EXECUTABLE_TARGET_OBJ}.bin ${EXECUTABLE_ABOVE_DIR}
)
```

最后通过一个简单的示例来了解CMake的配置过程。为了便于比较，还是使用这个工程：
```
.
├── build
├── CMakeLists.txt
├── dir1
│   ├── 1.c
│   ├── 2.c
│   ├── 3.c
│   ├── 4.c
│   └── 5.c
├── dir2
│   ├── a.c
│   ├── b.c
│   └── dir3
│       ├── 1.h
│       ├── 2.h
│       ├── 3.h
│       └── 4.c
└── main.c
```

这次我们新增了CMake脚本“CMakeLists.txt”，并创建了一个build目录，用来存放cmake带来的编译中间文件，以及cmake的cache数据。打开CMakeLists.txt，写入以下编译脚本：
```cmake
#
# CMakeLists.txt
#
# author:      Yang Yujun
# created on:  2024.10.09

# 最小支持系统版本
cmake_minimum_required(VERSION 3.0 FATAL_ERROR)

# 编译信息
# 必须放在cmake_minimum_required之后, project之前)
set(ARCH                    x86-x64)
set(TYPE                    amd)
set(VENDOR                  r5600u)
set(COMPILER_VER            gcc-11.3.0)

set(CMAKE_SYSTEM_NAME       "Linux")
set(CMAKE_SYSTEM_PROCESSOR  "x86")
set(CMAKE_C_COMPILER        gcc)
set(CMAKE_CXX_COMPILER      g++)
set(CMAKE_OBJCOPY           objcopy)
set(CMAKE_OBJDUMP           objdump)

# 通用名称
set(PROJECT_NAME            main)

# 目标文件名
set(PROJECT_EXEC_FILE       ${PROJECT_NAME})

# 工程名
project(${PROJECT_EXEC_FILE})

# 允许编译时输出详细过程信息
set(CMAKE_VERBOSE_MAKEFILE ON)
# 支持语言: C/C++, 汇编
enable_language(C CXX ASM)

# 开关, 允许cmake时传入宏CMAKE_BUILD_TYPE, 可选debug或release
if (NOT CMAKE_BUILD_TYPE STREQUAL "debug")
    set(CMAKE_BUILD_TYPE release CACHE STRING "Build Type" FORCE)
else ()
    set(CMAKE_BUILD_TYPE debug CACHE STRING "Build Type" FORCE)
endif()

# 设置编译选项: gcc ${CMAKE_C_FLAGS} -o $@ $<
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g3 -O0 -Wall")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,--build-id=none")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wundef")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wstrict-prototypes")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-trigraphs")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-strict-aliasing")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-common")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Werror-implicit-function-declaration")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-tree-scev-cprop")

# 头文件路径
set(include_dirs
    ${PROJECT_SOURCE_DIR}/dir2/dir3
)

# 源文件路径
set(source_dirs
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/dir1
    ${PROJECT_SOURCE_DIR}/dir2
    ${PROJECT_SOURCE_DIR}/dir2/dir3
)

# 设置目标文件路径 (直接放在工程路径下)
set(EXECUTABLE_OUTPUT_PATH  ${PROJECT_SOURCE_DIR})

# CMAKE_SOURCE_DIR:         CMakeLists.txt所在路径(也等于: PROJECT_SOURCE_DIR)
# PROJECT_SOURCE_DIR:       工程路径
# PROJECT_BINARY_DIR:       Makefile所在路径 (一般位于"PROJECT_SOURCE_DIR/build")
# EXECUTABLE_OUTPUT_PATH:   输出文件存放路径
message(STATUS "CMAKE_SYSTEM_PROCESSOR is: " ${CMAKE_SYSTEM_PROCESSOR})
message(STATUS "CMAKE_SYSTEM_NAME      is: " ${CMAKE_SYSTEM_NAME})
message(STATUS "CMAKE_SOURCE_DIR       is: " ${CMAKE_SOURCE_DIR})
message(STATUS "PROJECT_SOURCE_DIR     is: " ${PROJECT_SOURCE_DIR})
message(STATUS "PROJECT_BINARY_DIR     is: " ${PROJECT_BINARY_DIR})
message(STATUS "EXECUTABLE_OUTPUT_PATH is: " ${EXECUTABLE_OUTPUT_PATH})

# ----------------------------------------------------------------
#                           CMake
# ----------------------------------------------------------------
# 补充编译选项: 以gb2312编码输出
add_compile_options(-fexec-charset=GB2312)

# 添加宏, 可传给各个源文件
option(USER_DEFINE "Define User Command" on)
if (USER_DEFINE)
    add_definitions(-DCONFIG_ARCH=x86)
endif()

# add_subdirectory()

# 包含头文件路径
include_directories(${include_dirs})

# 包含标准库源文件路径 (一般是.a或.so)
link_directories(/usr/lib 
                   /lib)

# 逐个取出源文件 (.c)
# aux_source_directory每次只能添加一个路径
foreach (item ${source_dirs})
    aux_source_directory(${item} sources)
endforeach()

# 打印源文件集合
# message(STATUS "sources  is: " ${sources})

# 添加到可执行文件的编译依赖中
add_executable(${PROJECT_EXEC_FILE} ${sources})

# 链接库
target_link_libraries(${PROJECT_EXEC_FILE} -lc -lm -lgcc)

# 伪目标 .PHONY: self-clean (delete .elf, .img, .dis)
add_custom_target(
    self-clean
    COMMAND make clean
    COMMAND rm -rf ${EXECUTABLE_OUTPUT_PATH}/${PROJECT_EXEC_FILE}
    COMMENT "make clean self"
)

# 伪目标 .PHONY: distclean (delete build/*)
# 依赖于self-clean, 故self-clean也会一起执行
add_custom_target(
    distclean
    COMMAND rm -rf ${PROJECT_BINARY_DIR}/*
    COMMENT "make clean all output files"
    DEPENDS self-clean
)

# end of file
```

保存CMakeLists.txt，在build目录右键打开终端，此时路径处于build目录下，输入：
```shell
cmake CMAKE_BUILD_TYPE=debug ..
```

build目录下将自动生成一个Makefile文件，直接再输入“make”命令即可启动编译。