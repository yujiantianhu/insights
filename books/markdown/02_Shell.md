<h1 align="center">第2章 Shell</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 注释](#1-注释)
- [2. 判断指令](#2-判断指令)
  - [2.1. 比较运算符](#21-比较运算符)
  - [2.2. 文件操作](#22-文件操作)
  - [2.3. 字符串](#23-字符串)
  - [2.4. test](#24-test)
- [3. 变量](#3-变量)
  - [3.1. 变量定义](#31-变量定义)
  - [3.2. 固有变量](#32-固有变量)
  - [3.3. 环境变量](#33-环境变量)
- [4. 运算符](#4-运算符)
  - [4.1. 双层括号](#41-双层括号)
  - [4.2. 中括号](#42-中括号)
  - [4.3. let](#43-let)
  - [4.4. expr](#44-expr)
  - [4.5. bc](#45-bc)
  - [4.6. 小结](#46-小结)
- [5. 标量](#5-标量)
  - [5.1. 小括号](#51-小括号)
  - [5.2. 大括号](#52-大括号)
- [6. 数组与字符串](#6-数组与字符串)
  - [6.1. 字符串](#61-字符串)
  - [6.2. 数组](#62-数组)
- [7. 条件语句](#7-条件语句)
  - [7.1. if](#71-if)
  - [7.2. case](#72-case)
- [8. 循环语句](#8-循环语句)
  - [8.1. for](#81-for)
  - [8.2. while](#82-while)
  - [8.3. until](#83-until)
- [9. 函数](#9-函数)
- [10. 其他操作](#10-其他操作)
  - [10.1. 文本颜色](#101-文本颜色)
  - [10.2. eval](#102-eval)
  - [10.3. xargs](#103-xargs)
  - [10.4. 其他](#104-其他)

-----------------------------------------------------------------------------
#### 1. 注释
单行注释：#
多行注释：
```shell
<< COMMENT 
----------------------------------------------------------
    shell instruction
----------------------------------------------------------
COMMENT
```

-----------------------------------------------------------------------------
#### 2. 判断指令
##### 2.1. 比较运算符
```shell
-gt                             # 大于, 如: if [ $1 -gt $2 ]; then ...; fi
-lt                             # 小于, 如: if [ $1 -lt $2 ]; then ...; fi
-ne                             # 不等于, 如: if [ $1 -ne $2 ]; then ...; fi
-eq                             # 等于, 如: if [ $1 -eq $2 ]; then ...; fi
-ge                             # 大于等于, 如: if [ $1 -ge $2 ]; then ...; fi
-le                             # 小于等于, 如: if [ $1 -le $2 ]; then ...; fi
```

##### 2.2. 文件操作
假设文件名为“123.txt”或“456.txt”，目录名为“dir”，那么：

```shell
[ -e 123.txt ]                  # 文件"123.txt"存在 (exist)

类似的还有:
  -a                            # 文件存在; 如: [ -a 123.txt ]
  -b                            # 文件存在且是一个块特殊文件 (block)
  -c                            # 文件存在且是一个字特殊文件 (char)
  -d                            # 文件存在且是一个目录 (directory); 如: [ -d dir ]
  -f                            # 文件存在且是一个普通文件
  -g                            # 文件存在且已经设置了SGID (set group ID)
  -h                            # 文件存在且是一个符号连接
  -k                            # 文件存在且设置了粘制位
  -p                            # 文件存在且是一个名字管道 (pipe)
  -r                            # 文件存在且是可读的 (read)
  -s                            # 文件存在且大小不为0 (size)
  -u                            # 文件存在且设置了SUID (set user ID)
  -w                            # 文件存在且是可写的 (write)
  -x                            # 文件存在且是可执行的
  -O                            # 文件存在且属有效用户ID (Owner)
  -G                            # 文件存在且属有效用户组 (Group)
  -L                            # 文件存在且是一个符号连接 (Link)
  -N                            # 文件存在已修改
  -S                            # 文件存在且是一个套接字 (Socket, 注意与-s区分)

[ -t fd ]                       # 文件描述符"fd"打开且指向一个终端 (terminal)

[ 123.txt -nt 456.txt ]         # "123.txt"比"456.txt"更新, 或"123.txt"存在且"456.txt"不存在 (new)
[ 123.txt -ot 456.txt ]         # "123.txt"比"456.txt"要旧, 或"456.txt"存在且"123.txt"不存在 (old)
[ 123.txt -ef 456.txt ]         # "123.txt"和"456.txt"指向相同的设备和节点号 (equal)
[ -o OPTIONNAME ]               # shell选项"OPTIONNAME"开启
```

以上示例可以配合“test”或“if”等关键字使用，比如判断文件123.txt是否存在，可以这么写：
```shell
#!/bin/sh

if [ -e 123.txt ]; then
    echo "123.txt is existing";
fi
```

##### 2.3. 字符串
```shell
[ -z str ]                      # "str"的长度为零 (zero)
[ -n str ]                      # "str"的长度为非零 (not zero)
[ str ]                         # "str"的长度为非零 (not zero)
[ str1 == str2 ]                # 若字符串相同
[ str1 != str2 ]                # 若字符串不相同
[ str1 < str2 ]                 # 比较字符串的每个字符大小, 如"abcd"和"acbd", 因为第2个字符b比对方的c小, 故后者更大
[ str1 > str2 ]                 # 比较字符串的每个字符大小, 如"abcd"和"acbd", 因为第2个字符b比对方的c小, 故后者更大
```

例：
```shell
#!/bin/sh

str1="abcdef"
str2="123456"

if [ str1 != str2 ]; then
    echo "str1 is $str1; str2 is $str2";
fi
```

##### 2.4. test
```shell
# 数值比较 (小于)
{ test 2 -lt 3; echo "2 is lower than 3"; }
# 效果同上一条
{ [ 2 -lt 3 ]; echo "2 is lower than 3"; }

# (2 < 3) ? 再次判断"/home/file"路径存在 ? ===> "!!!" 
{ test 2 -lt 3 && test -d /home/file && echo "!!!"; }

# &&: 可替换为 "-a", 多个条件同时成立时才执行后续操作; 如上述操作可改成: 
{ test 2 -lt 3 -a -d /home/file && echo "!!!"; }
    
# ||: 可替换为 "-o", 任一个条件成立时即可执行后续操作; 如:
{ test 2 -lt 3 -o -d /home/file && echo "!!!"; }
    
# !:  反状态; 如:
{ test ! -d /home/file && echo "###"; }
{ test ! 2 -lt 1 && echo "$$$"; }
```

-----------------------------------------------------------------------------
#### 3. 变量
##### 3.1. 变量定义

定义变量并赋值：
```shell
# shell不需要指定变量类型
num=20
```

清除变量值：
```shell
# echo $num, 结果为空; 非error
unset num
```

获取输入值（getc）：
```shell
# 终端等待, 当键盘输入值并回车后结束等待, 并将键盘输入的值赋给num
read -p "xxx" num
```

读多个输入值：
```shell
# 同时获取两个值, 分别赋给num1和num2 (可以只输入一个值, 这时候num2为空)
read num1 num2
```

读输入值, 等待超时后立即结束：
```shell
# 时间time(单位: s)内, 如未输入任何值, 结束等待(最终num的值为空); 
# 例: read -t 3 -p "input: " num 若3s内无数据输入, num=空, 结束等待
read -t time num
```

定义只读变量（const）：
```shell
# 只读变量不能修改, 如后续对num重新赋值, 将报error
readonly num=20
```

##### 3.2. 固有变量
所谓固有变量，即系统中自带的、已提供的变量。有一些变量用于脚本的参数传递，由系统自动赋值，类似于C的main函数：
```c
int main(unsigned int argc, char **argv)
{
    return 0;
}
```

这里的argc和argv[]数组的值在C文件被执行时传入，前者用于记录传入参数的数目，后者保存传入参数的集合；这就是一种参数传递。
shell中提供了一些变量，帮我们处理这些事情。假设有一个脚本文件叫“example.sh”，那么：
```shell
$#                              # 传给shell的参数数量, 如: ./example.sh a b c ===> echo $# ===> 3
$*                              # 传给shell的参数内容, 如: ./example.sh a b c ===> echo $* ===> a b c
$@                              # 与$*效果相同
$1~$9                           # 传给shell的各个参数, 如: ./example.sh a b c ===> echo $2 ===> b
$?                              # 命令执行后返回的状态(可用于判断是否成功, 是否出错; 0: 正常; 1: 错误)
$0                              # 当前执行的进程名 (./example.sh)
$$                              # 当前进程的进程号
```

##### 3.3. 环境变量
环境变量存在于以下几个文件：
```
/etc/profile: 显然是根权限下的文件, 应用于整个机器, 所有用户
~/.bashrc: 显然是当前用户下的文件, 只对当前用户有效
~/.bash_profile: 同bashrc
```

查看环境变量：
```shell
# 终端直接输入env, 或sh脚本中输入: echo `env` (脚本echo的结果不会自动换行)
env
```

增加环境变量：
```shell
# 例, 增加环境变量ARCH: export ARCH=x86
export name=xxx
```

删除环境变量：
```shell
# 例, unset ARCH
unset name
```

补充环境变量：
```shell
# 保证原有的变量name不受影响, 在其后新增变量name1
export $name:name1
```

常见系统变量：
```shell
PATH                            # 指定可执行性程序的搜索路径
HOME                            # 当前用户的主目录路径
USER                            # 当前用户的用户名
SHELL                           # 当前用户的默认shell路径
LANG                            # 指定系统默认的语言环境
PWD                             # 当前工作目录的路径
TZ                              # 指定时区
LD_LIBRARY_PATH                 # 指定动态链接库的搜索路径
JAVA_HOME                       # 指定java安装目录路径
MANPATH                         # 指定man手册的搜索路径
```

比如可以临时增加动态库的搜索路径：
```shell
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:./
```

-----------------------------------------------------------------------------
#### 4. 运算符
在前面字符串的章节，已见到过比较运算符，和C一样，shell也有一些运算符，它们的用法和C大致相同。如下：
```shell
    ++: 自增
    --: 自减
    +, -, *, /, %, +=, -=, *=, /=
    %=: 自除取余
    **: 求幂
    &&, ||, >, >=, <, <=
    三目运算符 (a>b?1:0)
```

shell的代码写法比较紧凑，而且对空格比较敏感，这一点和C有巨大差别。故需要注意以下几点：
```
1) "=", "+", ..., 运算符两侧不能有空格, 如定义和赋值变量: num=100, 而非num = 100;
2) []内部, 两侧需有空格, 如判断语句: if [ -e example.sh ], 而非 if [-e example.sh];
3) 操作符之间应有空格, 如: if [ ! -e example.sh ], 而非 if [ !-e example.sh ]
4) "+"符号的默认功能为拼接, 如a=1+2, echo $a 的结果为: 1+2, 而不是3
```

根据第4点，加减乘除就不是那么随性了，需要我们给它加更多的限制条件，保证它是在做加法，而不是在拼接。

##### 4.1. 双层括号
使用双层括号可以给运算符上限制，而使用单层括号，脚本会报错。需要注意的是，双层括号的直接加减乘除，只能计算整数。

```shell
#!/bin/bash

# 两层括号 ("+"两侧无空格要求)
num=$((20+10))

# 结果为30
echo $num           
        
# 结果为80 ("+"两侧无空格要求)
echo $((50+30))             

# 结果为80 ("+"两侧无空格要求)
echo $((50 + 30))           

# 结果为1500 ("*"两侧无空格要求, 且不需要转义)
echo $((50 * 30))           

# 一层括号, error: command not found
echo $(1+1)                 

# 无括号, 结果为: 1+1  ("+"两侧不能有空格, 否则error)
ehco 1+1
```

还有一种写法，就是将整个运算式置于双层括号之内，包括赋值操作。
```shell
#!/bin/bash

# 两层括号 ("+"两侧无空格要求)
((num1=1+2))

# 两层括号 ("+"两侧无空格要求)
((num2 = 1 + 2))

# 两层括号 ("*"两侧无空格要求, 且不需要转义)
((num3 = 3 * 2))

# 结果: 3
echo $num1

# 结果: 3
echo $num2

# 结果: 6
echo $num3

# error  
echo ((5 + 7))
```

##### 4.2. 中括号
中括号与双层括号类似，但只要一层中括号。
```shell
#!/bin/bash

# 两层括号 ("+"两侧无空格要求)
num=$[20+10]

# 结果为30
echo $num

# 结果为80 ("+"两侧无空格要求)
echo $[50+30]

# 结果为80 ("+"两侧无空格要求)
echo $[50 + 30]

# 结果为1500 ("*"两侧无空格要求, 且不需要转义)
echo $[50 * 30]

# 结果为1 (取整)
echo $[50 / 30]

# 结果为20
echo $[50 % 30]

# 结果为1
echo $[5 > 3 ? 1 : 0]
```

##### 4.3. let
let和双层括号、中括号一样，也只能算整数。
```shell
#!/bin/bash

# "="和"+"两侧不能有空格; 结果: 3 
let num1=1+2
echo $num1

# "="和"*"两侧不能有空格; 结果: 63
let num2=7*9
echo $num2

# 加""也可以; 结果: 3
let "num3=1+2"
echo $num3

# 结果: 1
let num4=$[5 > 3 ? 1 : 0]
echo $num4  

# 结果: 5 (三目运算未生效)
let num5=5>3?1:0
echo $num5   

# ""内可以加空格; 结果: 1
let "num6 = 5 > 3 ? 1 : 0"  
echo $num6
```

##### 4.4. expr
该指令其实是一个系统命令，也就是系统的计算器。使用系统命令需要使用反引号来引用。但expr只能计算整数，小数计算需改用bc命令（bash caculator）。
```shell
#!/bin/bash

# "+"两侧必须有空格
num1=`expr 20 + 10`

# "+"两侧无空格, 无法计算
num2=`expr 20+10`

# 结果为30    
echo $num1

# 结果为: 20+10     
echo $num2

# 其他计算式
# 减法, 结果为: 50
echo `expr 80 - 30`

# 乘法, 结果为: 2400 ("*"前需加转义符号"\", 否则error)
echo `expr 80 \* 30`

# 除法, 结果为: 2 (取整)
echo `expr 80 / 30`

# 求余, 结果为: 20
echo `expr 80 % 30`
```

##### 4.5. bc
bash计算器，整数、小数均可计算。
```shell
#!/bin/bash

# 因为有双引号, 空格无要求
# 保留2位小数; 结果: 45.38
res1=$(echo "scale=2; 6.2*7.32" | bc)
echo $res1

# 保留3位小数; 结果: 45.384
res2=$(echo "scale = 3; 6.2 * 7.32" | bc)
echo $res2
```

##### 4.6. 小结
```
空格是否随意有无, 取决于其两侧是否已加"限制", 如(()), [], "", ``, 这些限制称为"标量"; 当然, expr例外, 它要求运算符两侧必须加空格, 不能随意, 即使已处于``内。
```

-----------------------------------------------------------------------------
#### 5. 标量
上一个章节就已经涉及到了标量的相关描述，常见的标量包括：
```
"": 双引号, 若内部有$变量, 可以被解析. 如: echo "$0" ===> 显示当前进程名;
'': 单引号, 即使内部有$变量, 也只会被当成普通字符串. 如: echo '$0' ===> 显示: $0;
``: 反引号, 可调用系统命令 (例, 计算乘法: `expr 50 \* 20`; 显示时间: echo `date`);
\:  转义字符, 用法类似C; echo使用时需加-e, 如: echo -e "current time is `date`\n", 换行
```

小括号和大括号也是标量，它们的用法类似，但效果不一样。小括号内的内容由子shell完成（类似于fork()，创建一个子进程），多个命令之间使用“;”隔开；最后一个命令结束可以不需要“;”，无空格要求；大括号内的内容由本shell完成，类似于C的作用域，多个命令之间使用“;”隔开，第一个命令和左括号之间必须有空格，最后一个命令结束时也需要“;”。

##### 5.1. 小括号
直接看示例：
```shell
#!/bin/sh

# 显示当前日期
( echo `date` )

# 120           
( num=$[ 70 + 50 ]; echo $num; )

# 120        
( num=$[ 70 + 50 ]; echo $num )

# 120  
(num=$[ 70 + 50 ]; echo $num )

# 120       
val=$( num=$[ 70 + 50 ]; echo $num )
echo $val
```

##### 5.2. 大括号
```shell
#!/bin/sh

# 显示当前日期
{ echo `date` }                         
# 120    
{ num=$[ 70 + 50 ]; echo $num;}

# 120      
{ num=$[ 70 + 50 ]; echo $num; }

# error   
{ num=$[ 70 + 50 ]; echo $num}

# error
{num=$[ 70 + 50 ]; echo $num;}

# 语法错误; 结果: 空
val=${ num=$[ 70 + 50 ]; echo $num; }
echo $val

# num = var未定义或为空 ? val : var; var的值不变. 注意{}内两侧不能有空格
num=${var:-val}

# num = var未定义或为空 ? var : val; var的值不变. 注意{}内两侧不能有空格   
num=${var:+val}

# 效果同num=${var:-val1}         
num=${var:=val}

num=${var:?val}
```

-----------------------------------------------------------------------------
#### 6. 数组与字符串
##### 6.1. 字符串
```shell
#!/bin/sh

# 获取字符串长度: 7
str="abcdefg"
echo "${#str}"

# str偏移0个字符的起始位置, 显示结果为: abcdefg
echo "${str:0}"

# str偏移3个字符的起始位置, 显示结果为: defg
echo "${str:3}"
# str偏移0个字符后的连续2个字符, 显示结果为: bc
echo "${str:1:2}"

# 有没有双引号结果都一样: ab
echo ${str:0:2}

# 将str中的第一个c替换为8 (仅临时替换, 不会影响到str)
echo ${str/c/8}

# 将str中所有的c都替换为8 (仅临时替换, 不会影响到str)
echo ${str//c/8}

# 测试str是否为空(长度为0); 0: 空; 1: 非空
{ test -z $str; echo "===> $?"; }

# 效果同上一条
{ [ -z $str ]; echo "===> $?"; }

# 测试两个str是否相同
{ [ $str1 == $str2 ]; echo "===> $?"; }

# 一个等号也是允许的; 效果同上一条
{ [ $str1 = $str ]; echo "===> $?"; }
```

##### 6.2. 数组
```shell
#!/bin/sh

# 定义数组, 括号内用空格分隔
arr=(4 1 7 3 5)

# 打印第2个下标对应的值, 即: 7
echo ${arr[2]}

# 输出arr数组的所有值: 4 1 7 3 5
echo ${arr[@]}

# 效果同${arr[@]}
echo ${arr[*]}

# 获取数组长度(元素个数): 5
echo ${#arr[*]}

# arr偏移0个索引的起始位置, 显示结果为: 4 1 7 3 5
echo ${arr[*]:0}

# arr偏移3个索引的起始位置, 显示结果为: 3 5
echo ${arr[*]:3}

# arr偏移1个字符后的连续2个字符, 显示结果为: 1 7
echo ${arr[*]:1:2}

# 将arr中的第一个7替换为8(仅临时替换, 不会影响到arr), 显示结果为: 4 1 8 3 5
echo ${arr[*]/7/8}

# 将arr中所有的7都替换为8(仅临时替换, 不会影响到arr), 显示结果为: 4 1 8 3 5
echo ${arr[*]//7/8}

# arr长度为5, 当对第6个下标操作时, 将使arr数组扩张
arr[6]=7

# arr长度扩张, 此时结果为: 6
echo ${#arr[@]}

# 尾部追加, 效果一样; 此时数组长度又被扩张为7
arr[${#arr[@]}]=4

# 元素替换
arr[1]=5

# 尾部追加元素
arr+=(30 12)
```

对字符串和数据进行切片时，“:”两侧不允许有空格！
（对于shell，应避免习惯性使用不必要的空格，即使它可能看起来比较美观；结尾少用分号，就当是在写python）。

-----------------------------------------------------------------------------
#### 7. 条件语句
##### 7.1. if
格式：
```shell
# 注意, if括号后是否要";", 取决于then是否换行; 
# else和if也一样, 换行时分号无所谓, 否则必须要分号
if [ ... ]; then ...; else ...; fi
```

示例：
```shell
# if和then在同一行, 需要";"分隔
if [ 3 -lt 4 ]; then
    # 3 < 4, 第1个echo被执行
    echo "3 is smaller than 4";
else
    echo "3 is larger than 4";
fi

# then和if在不同行, if括号后可不加";"
if [ ! -e ./test1.sh ]
then
    # test1.sh存在, 第2个echo被执行
    echo "test1.sh is not exist"
else
    echo "test1.sh is exist"
fi
```

##### 7.2. case
格式：
```shell
# xxx1, xxx2均表示某一条件;
case $变量 in
    xxx1 )
        # xxx和右括号之间, 空格非必须, 随意
        # 需要操作的命令; 结尾分号可要可不要, 无硬性要求                         
        ...
        # 类似于C中的"break"
        ;;                                      
    xxx2 )                                      
        ...
        ;;
esac
```

示例：
```shell
str="123456"

# 以下几种方式, 输出结果都是"777777777777"
case $str in
    "abcdef" )
        echo "666666666666"
        ;;
    "123456" )
        echo "777777777777"
        ;;
    * )       
        # 匹配任何格式的条件, 必须放在最后, 相当于"default"的功能
        echo "888888888888";
        ;;
esac

case $str in
    "abcdef" )
        echo "666666666666"
        ;;
    "12"* )      
        # 匹配以"12"开头的所有字符串
        echo "777777777777"
        ;;
    * )
        echo "888888888888";
        ;;
esac

case $str in
    "abcdef" )
        echo "666666666666";
        ;;
    "12"* )
        echo "777777777777";
        ;;
    * )
        echo "888888888888";
        ;;
esac
```

-----------------------------------------------------------------------------
#### 8. 循环语句
##### 8.1. for
格式1：
```shell
# 双层括号, 和上文所描述的双括号原理基本一样
for (( 赋初值; 判断; 操作 )); do ...; done
```

格式2：
```shell
for $变量 in 条件1 条件2 ...; do ...; done
```

注意到，for条件之后和do之间有一个分号，实际上，分号是否需要，原则和if语句一样，不换行时必须要分号，否则报语法错误。
看如下几个示例，以了解for的用法。
```shell
num=5

# 以下几种方式均可正确输出

# 括号内, 空格无要求
# (包括运算符之间, 括号内侧与命令之间; 参考上文关于双括号的描述)
for ((i=0; i<6; i++)); do
    if [ $i -eq $num ]; then
        echo "!!! ===> find i: $i";
    fi
done
unset i

# 括号内, 空格无要求; 故结果同上一条
for ((i = 0; i < 6; i++)); do
    if [ $i -eq $num ]; then
        echo "+++ ===> find i: $i";
    fi
done
unset i

# 指定范围, 各条件之间用空格分隔
for i in 0 1 2 3 4 5 6; do
    if [ $i -eq $num ]; then
        echo "### ===> find i: $i";
    fi
done
unset i

# 大括号内侧与条件之间不允许有空格; 
# 范围用".."表示, 而非"...", 且其两侧也不允许有空格!
for i in {0..6}; do
    if [ $i -eq $num ]; then
        echo "%%% ===> find i: $i";
    fi
done
unset i

# 使用队列 (0 ~ 6)
for i in `seq 6`; do
    if [ $i -eq $num ]; then
        echo "*** ===> find i: $i";
    fi
done
unset i

# 1.txt的内容为: 0 1 2 3 4 5 6
for i in `cat 1.txt`; do
    if [ $i -eq $num ]; then
        echo "--- ===> find i: $i";
    fi
done
unset i

# 使用数组, ${arr[*]}和${arr[@]}效果是一样的
arr=(0 1 2 3 4 5 6)
for i in ${arr[*]}; do
    if [ $i -eq $num ]; then
        echo "--- ===> find i: $i";
    fi
done
unset arr
unset i

# 使用数组
arr=(0 1 2 3 4 5 6)
for i in ${arr[@]}; do
    if [ $i -eq $num ]; then
        echo "--- ===> find i: $i";
    fi
done
unset arr
unset i
```

##### 8.2. while
格式：
```shell
# 分号要求同for; 括号内侧必须有空格, 同if
while [ 条件 ]; do ...; done
```

示例：
```shell
num=5

# 以下方式最终结果一致
i=0
while [ $i -le 6 ]; do
    if [ $i -eq $num ]; then
        echo "+++ ===> find i: $i";
        # 退出循环; 分号无强制要求
        break;
    fi

    echo $i;
    let i++;
done
unset i

let i=0
while [ $i -le 6 ]
do
    if [ $i -eq $num ]; then
        echo "+++ ===> find i: $i";
        # 退出循环; 分号无强制要求
        break;
    fi

    echo $i;
    let i++;
done
unset i
```

##### 8.3. until
格式：
```shell
# 语法和while一样
# 直到型循环, 类似于do ... while{}, 不同的是, until在条件成立时退出循环
until [ 条件 ]; do ...; done
```

示例：
```shell
let i=0

# 当i > 6时条件成立, 退出循环
until [ $i -gt 6 ]; do                          
    if [ $i -eq $num ]; then
        echo "!!! ===> find i: $i";
        break;
    fi
    
    echo $i;
    let i++;
done
unset i
```

-----------------------------------------------------------------------------
#### 9. 函数
开始前先列出几个要点：
```
支持return, 函数外部通过 $? 来获取返回值;
函数括号内不需要写参数, 但调用时可以指定参数, 函数内通过 $1, $2, ...来解析;
使用函数前必须先定义;
允许函数在其他文件, 类似于C的#include, shell可以通过source命令来导入函数
```

格式1：
```shell
# ()和name之间可以接空格,也可以紧挨在一起, 无强制要求
name() {
    ...
}
```

格式2：
```shell
function name() {
    ...
}
```

示例1：
```shell
function get_max() {
    # $1: 参数1; $2: 参数2
    if [ $1 -gt $2 ]; then
        echo "$1 is larger than $2"
        return $1
    fi

    echo "$1 is too small!"
    return 0
}

# 调用函数, 参数1 = 5, 参数2 = 2
get_max 5 2
# 获取函数返回值
let ret1=$?

# 调用函数, 参数1 = 5, 参数2 = 2
get_max 5 10
# 获取函数返回值
let ret2=$?

echo "===> $ret1 ===> $ret2"
```

示例2：
```shell
# 不使用function前缀也可以
get_max() {
    # $1: 参数1; $2: 参数2
    if [ $1 -gt $2 ]; then
        echo "$1 is larger than $2"
        return $1
    fi

    echo "$1 is too small!"
    return 0
}

# 调用函数, 参数1 = 5, 参数2 = 2
get_max 5 2
# 获取函数返回值
let ret1=$?

# 调用函数, 参数1 = 5, 参数2 = 2
get_max 5 10
# 获取函数返回值
let ret2=$?

echo "===> $ret1 ===> $ret2"
```

示例3：
```shell
# 脚本1
1.sh:

#!/bin/sh
function get_max() {
    if [ $1 -gt $2 ]; then
        echo "$1 is larger than $2"
        return $1
    fi

    echo "$1 is too small!"
    return 0
}

# 脚本2
test1.sh:

#!/bin/sh
# 导入脚本1; 类似于C的#include, python的import
source 1.sh

# 如未导入脚本1, 此处将error
get_max 5 2
let ret1=$?

get_max 5 10
let ret2=$?

echo "===> $ret1 ===> $ret2"
```

示例4：
```shell
#!/bin/sh

function search() {
    # 将参数组成一个新数组
    arrays=($*)
    echo ${arrays[*]}

    for i in ${arrays[*]}; do
        if [ $i -eq 9 ]; then
            echo "find i that equaled to 9, i is: $i"
            return $i
        fi
    done

    return 1
}

num=(6 7 4 3 9 7 1)

# 将数组内的所有元素当成函数参数
search ${num[*]}
echo $?

unset num
```

-----------------------------------------------------------------------------
#### 10. 其他操作
##### 10.1. 文本颜色
每一种颜色对应一个数值，根据前景（字体颜色）和背景色区分。如下：
|       | 前景色 |背景色 |
| ------ | ----- | ---- |
| 黑      | 30  | 40 |
| 红      | 31  | 41 |
| 绿      | 32  | 42 |
| 黄      | 33  | 43 |
| 蓝      | 34  | 44 |
| 洋红    | 35  | 45 |
| 青      | 36  | 46 |
| 白      | 37  | 47 |

格式：
```shell
# 由于要用到转义, echo需加-e;
#  \033[: 命令, 设置颜色; 
# m: 转义中止符, 搭配"\033["使用; 
# xxxxxx: 文本内容; 
# 0m: 恢复原来的颜色
echo -e "\033[前景色;背景色m xxxxxx \033[0m"
```

示例（文本颜色：红；背景色：蓝）：
```shell
# m为转义中止符, 从它之后开始的都是文本内容, 包括紧邻m的空格
ret1=100
ret2="abcdefg"

# 文本颜色: 红; 背景色: 蓝
echo -e "\033[31;44m===> $ret1 ===> $ret2\033[0m"

# 文本颜色: 红; 无背景色
echo -e "\033[31m===> $ret1 ===> $ret2\033[0m"

# 文本颜色: 默认; 背景色: 蓝
echo -e "\033[44m===> $ret1 ===> $ret2\033[0m"
```

##### 10.2. eval
该操作用于转化变量的值，可以将变量的“值”嵌在另一个变量中，比如有一个变量num，另外还有一个变量val_1，我们希望可以用num来代替val_1中的数字1，即val_$num，这样当num为1，也就是val_1；而当num变成99后，变量val_1的名字将变成val_99。这就是变量值的嵌入。
当然变量名不会在运行中发生改变，但却可以在定义的时候去灵活构建一组特定格式的变量。比如我们想定义变量val1，val2，……，val99，你自然不想疯狂复制粘贴99行，那么你可以写一个for循环，用前面嵌入变量值的方式，定义99个变量。
```shell
#!/bin/sh

# 定义99个变量, 并分别赋值为1 ~ 99
for i in `seq 99`; do
    eval val_$i=$i
done

# 打印: 1 ~ 99
for i in `seq 99`; do
    eval echo $val_$i
done

unset i
```

更多用法示例：
```shell
num=2
eval ABCD_$num=10

# 结果为: 错误
echo ${ABCD_$num}

# 结果为: ABCD_2
echo ABCD_$num

# 结果为: 错误
eval echo ${ABCD_$num}

# 结果为: 错误
eval echo \$${ABCD_$num}

# 结果为: ABCD_2
eval echo ABCD_$num

# 结果为: 10
eval echo \$ABCD_$num
# 结果为: 10
val=$(eval echo \$ABCD_$num)
echo $val

# 结果为: ABCD_2
val2=$(eval echo ABCD_$num)
echo $val2

# 结果为: ABCD_2
eval echo \$val2

# 结果为: 10
eval echo \$$val2

# 结果为: num
num2=num
echo $num2

# 结果为: num
eval echo $num2

# 结果为: 2
eval echo \$$num2
```

##### 10.3. xargs
类似于awk、sed的一种操作，用于格式设置。用例如下。
```shell
# 结果为: abcNefgN123N
name="abcNefgN123N"
echo $name

# 结果为: abcNefgN123N
echo $name | xargs

# 结果为: abc efg 123
echo $name | xargs -dN

# 结果为:
#       abc efg
#       123
echo $name | xargs -dN -n2

# 结果为:
#       abc efg
#       123
echo $name | xargs -d N -n 2

# 结果为:
#       abc
#       efg
#       123
echo $name | xargs -dN -n1

# -I, 指定ls的结果为{}, 并cp至新路径; 类似于Makefile的%
ls *.txt | xargs -n1 -I cp {} /data
```

##### 10.4. 其他
```shell
# realpath输出文件的绝对路径, 如: /home/ubuntu/123.sh; 
# 注意, 若文件只是符号链接, 返回是它本体的地址, 而非链接后的地址 
realpath ./123.sh

# dirname返回文件所在的目录, 如: 如: /home/ubuntu
dirname $(realpath ./build.sh)
```