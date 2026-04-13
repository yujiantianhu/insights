<h1 align="center">第1章 Linux命令</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 基本命令](#1-基本命令)
  - [1.1. cd](#11-cd)
  - [1.2. ls](#12-ls)
  - [1.3. tree](#13-tree)
  - [1.4. pwd](#14-pwd)
  - [1.5. mkdir](#15-mkdir)
  - [1.6. rm](#16-rm)
  - [1.7. touch](#17-touch)
  - [1.8. cp](#18-cp)
  - [1.9. mv](#19-mv)
  - [1.10. ln](#110-ln)
  - [1.11. tar](#111-tar)
  - [1.12. zip](#112-zip)
  - [1.13. gzip](#113-gzip)
  - [1.14. bzip2](#114-bzip2)
  - [1.15. rar](#115-rar)
  - [1.16. echo](#116-echo)
  - [1.17. file](#117-file)
  - [1.18. date](#118-date)
  - [1.19. hwclock](#119-hwclock)
  - [1.20. cal](#120-cal)
  - [1.21. uptime](#121-uptime)
  - [1.22. iconv](#122-iconv)
  - [1.23. ps](#123-ps)
  - [1.24. top](#124-top)
  - [1.25. which](#125-which)
  - [1.26. arch](#126-arch)
  - [1.27. uname](#127-uname)
  - [1.28. find](#128-find)
  - [1.29. chmod](#129-chmod)
  - [1.30. chown](#130-chown)
  - [1.31. chgrp](#131-chgrp)
  - [1.32. passwd](#132-passwd)
  - [1.33. useradd](#133-useradd)
  - [1.34. dpkg](#134-dpkg)
  - [1.35. apt-get](#135-apt-get)
  - [1.36. history](#136-history)
  - [1.37. dmesg](#137-dmesg)
  - [1.38. taskset](#138-taskset)
  - [1.39. 系统开关机命令](#139-系统开关机命令)
  - [1.40. 操作符](#140-操作符)
- [2. 文本命令](#2-文本命令)
  - [2.1. cat](#21-cat)
  - [2.2. tac](#22-tac)
  - [2.3. head](#23-head)
  - [2.4. tail](#24-tail)
  - [2.5. more](#25-more)
  - [2.6. less](#26-less)
  - [2.7. uniq](#27-uniq)
  - [2.8. sort](#28-sort)
  - [2.9. comm](#29-comm)
  - [2.10. paste](#210-paste)
  - [2.11. hexdump](#211-hexdump)
  - [2.12. 正则表达式](#212-正则表达式)
  - [2.13. grep](#213-grep)
  - [2.14. sed](#214-sed)
  - [2.15. awk](#215-awk)
- [3. 磁盘命令](#3-磁盘命令)
  - [3.1. mount](#31-mount)
  - [3.2. umount](#32-umount)
  - [3.3. df](#33-df)
  - [3.4. dd](#34-dd)
  - [3.5. mkfs](#35-mkfs)
  - [3.6. fdisk](#36-fdisk)
- [4. 网络命令](#4-网络命令)
  - [4.1. ifconfig](#41-ifconfig)
  - [4.2. wget](#42-wget)
  - [4.3. curl](#43-curl)
  - [4.4. ssh](#44-ssh)

-----------------------------------------------------------------------------
#### 1. 基本命令
##### 1.1. cd
```shell
cd /home                    # 进入'/home'目录
cd ~                        # 进入'/home'目录
cd ..                       # 返回上一级目录
cd /                        # 进入'/'根目录
cd -                        # 返回上次所在的目录
```

##### 1.2. ls
```shell
ls                          # 查看当前目录下的文件
ls -F                       # 查看当前目录下的文件, 如果是目录, 将自动显示"/", 比如"Desktop/"
ls -l                       # 查看当前目录下文件的更多详细信息, 包括文件权限、修改时间等
ls -a                       # 显示查看当前目录下的隐藏文件
ls -R                       # 递归查看当前目录下的子目录结构
ls -ld                      # 显示当前目录的详细信息. 如当前位于目录"dir"下, 该命令将查看"dir"自身的信息
```

##### 1.3. tree
```shell
tree                        # 以树的形式显示文件和目录结构
lstree                      # 同tree
lspci -tv                   # 显示所有pci设备
lsusb -tv                   # 显示所有usb设备
```

##### 1.4. pwd
```shell
pwd                         # 显示当前绝对路径
```

##### 1.5. mkdir
```shell
mkdir dir1                  # 在当前路径下创建文件夹dir1
mkdir dir1 dir2             # 在当前路径下同时创建文件夹dir1和dir2
mkdir -p /tmp/dir1          # 递归创建, 若tmp文件夹不存在, 则先后创建tmp和dir1
```

##### 1.6. rm
```shell
rm file1                    # 删除文件file1
rm -f /tmp/file1            # 强制删除文件file1
rm -i file1                 # 删除文件时询问
rm -r /tmp/dir1             # 递归删除文件夹dir1中的内容及dir1自身, 删除时会有询问
rm -rf /tmp/dir1            # 递归删除文件夹dir1中的内容及dir1自身, 强制删除无询问
```

##### 1.7. touch
```shell
touch 123.txt               # 创建一个名为123.txt的文件
```

##### 1.8. cp
```shell
cp file1 /tmp/dir1          # 拷贝文件file1到目录/tmp/dir1
cp -a ./dir2 /tmp           # 拷贝当前路径下的目录dir2到路径/tmp下
cp -a ./dir1 ./dir2         # 和上一个用法相同. 需注意的是, 如果目录dir2已存在, dir1将被拷贝至dir2目录下; 否则, dir1将直接被拷贝到./路径下, 并重命名为dir2
cp -r ./dir1 /tmp           # 递归复制, 包括dir1目录下的文件, 及文件夹中的文件
cp -v file1 /tmp            # 拷贝时显示拷贝过程 
```

##### 1.9. mv
```shell
mv ./dir1 ./dir2            # 若目录dir2已存在, dir1将被移动到dir2目录下; 否则, dir1将被移动到./路径下, 并重命名为dir2 (当dir1本身便位于./路径下时, 该操作可作为重命名功能使用)
```

##### 1.10. ln
```shell
ln file1 /tmp/file2         # 创建一个硬链接, file1为本体, file2为链接 (快捷方式)
ln -s file1 /tmp/file2      # 创建一个软链接, file1为本体, file2为链接 (快捷方式)
```

##### 1.11. tar
```shell
命令选项:
    -c                      # 创建归档文件, 即打包
    -x                      # 还原归档文件, 即解压缩
    -v                      # 显示打包过程信息
    -f                      # (-file=<备份文件>) 指定备份文件
    -t                      # 列出备份文件的内容
    -j                      # 使用bzip2进行压缩
    -z                      # 使用gzip进行压缩

tar -cvf 1.tar 1.txt        # 将1.txt打包为1.tar (仅归档不压缩)
tar -czvf 1.tar.gz 1.txt    # 将1.txt打包压缩为1.tar.gz
tar -cjvf 1.tar.bz2 1.txt   # 将1.txt打包压缩为1.tar.bz2
tar -xjvf 1.tar.bz2         # 解压缩1.tar.bz2
tar -xzvf 1.tar.gz          # 解压缩1.tar.gz
```

##### 1.12. zip
```shell
zip 1.zip 1.txt 2.txt       # 压缩1.txt和2.txt为1.zip
zip -r 1.zip dir1 1.c       # 递归压缩, 压缩1.c文件和dir1目录为1.zip
unzip 1.zip                 # 解压缩zip格式的压缩包
```

##### 1.13. gzip
```shell
gzip 1.txt 2.txt            # 文件分别压缩为1.txt.gz和2.txt.gz
gunzip 1.txt.gz             # 解压缩1.txt.gz为1.txt
gzip -1 1.txt               # 最快速度压缩 (压缩程度小)
gzip -9 1.txt               # 最大程度压缩 (压缩速度慢)
```

##### 1.14. bzip2
```shell
bzip2 1.txt 2.txt           # 压缩为1.txt.bz2和2.txt.bz2, 类似gzip
bunzip 1.txt.bz2            # 解压缩1.txt.bz2为1.txt
bzip2 -1 1.txt              # 最快速度压缩 (压缩程度小)
bzip2 -9 1.txt              # 最大程度压缩 (压缩速度慢)
```

##### 1.15. rar
```shell
rar -?                      # 显示帮助信息 (rar --help命令无效)
rar a 1.rar 1.txt           # 压缩1.txt文件为1.rar ('a'前面不可以带'-')
rar a 1.rar dir1 1.txt      # 压缩1.txt和目录dir1为1.rar
rar x 1.rar                 # 解压缩1.rar
unrar x 1.rar               # 解压缩1.rar
```

##### 1.16. echo
功能：打印输出。

```shell
echo $PATH                  # 查看环境变量
```

##### 1.17. file
```shell
file 1.txt                  # 查看1.txt的文件类型
```

##### 1.18. date
```shell
date                        # 显示日期和时间: 2024年 08月 15日 星期四 07:20:34 CST
date +%Y:%m:%d              # 日期按格式输出 (注意, m和d为小写): 2024:08:15

类似用法还有(date +%?):
    %A                      # 星期名全称 (星期一, ..., 星期日);
    %a                      # 星期名缩写 (一, ..., 日);
    %B                      # 月名全称 (一月, ..., 十二月);
    %b                      # 月名缩写 (一, ..., 十二);
    %C                      # 世纪, 通常为省略当前年份的后两位数字 (如20世纪);
    %c                      # 当前日期和时间 (年月日星期时分秒);
    %d                      # 本月的第几日 (01, ..., 28/29/30/31);
    %D                      # 等于%m/%d/%y;
    %F                      # 完整日期格式, %+4Y-%m-%d: 2024-08-15;
    %h                      # 等于%b;
    %H                      # 小时 (00, 01, ..., 23);
    %I                      # 小时 (00, 01, ..., 12);
    %j                      # 本年的第几日 (001, ..., 365/366);
    %k                      # 同%H, 但会将0替换成空格 (如'07' ---> ' 7');
    %l                      # 同%I, 但会将0替换成空格 (如'07' ---> ' 7');
    %m                      # 月份 (01, ..., 12);
    %M                      # 分钟 (00, ..., 59);
    %n                      # 换行;
    %q                      # 季度 (1, ..., 4);
    %s                      # 从1970-01-01 00:00:00 UTC以来经过的秒数;
    %S                      # 秒 (00, ..., 60);
    %T                      # 时分秒, 等价于%H:%M:%S;
    %u                      # 显示UTC (格林威治) 时间
    %U                      # 本年的第几周 (00, ..., 53), 周日为每周第一天;
    %w                      # 本星期的第几日 (0, ..., 6), 0代表周一;
    %W                      # 本年的第几周 (00, ..., 53), 周一为每周第一天;
    %x                      # 日期, 并显示年月日;
    %X                      # 时间, 并显示时分秒;
    %Y                      # 年份

date +%x\ %X                # 显示日期和时间: 2024年08月20日 07时53分27秒
date 082007282024.50        # 设置时间 (格式: 月日时分年.秒)
date -s "20240820 7:57:15"  # 设置时间 (CST)
date -u                     # 显示UTC时间 (格林威治时间)
date -r 123.txt             # 显示123.txt最后被修改的时间
```

##### 1.19. hwclock
```shell
hwclock -r                  # 查看硬件时钟 (RTC)
hwclock -s                  # 同步时钟 (用硬件时钟来更新系统时间)
hwclock -w                  # 同步时钟 (用系统时间来更新硬件时钟)
hwclock -u                  # 显示UTC时间: 2024-08-20 16:04:29.342144+08:00
hwclock -l                  # 显示RTC本地时间: 2024-08-20 08:04:14.202568+08:00
```

##### 1.20. cal
```shell
cal -y 2024                 # 查看2024年的日历
cal -1                      # 显示本月日历
cal -3                      # 显示上个月, 本月和下个月的日历
cal -d 2024-08              # 显示2024年8月的日历
```

##### 1.21. uptime
```shell
uptime                      # 显示系统已运行的时间 (完整信息)
uptime -p                   # 显示系统已运行的时间 (简洁信息)
```

##### 1.22. iconv
```shell
iconv -l                    # 列举所有已知的字符编码 (UTF-8, GB2312, ...)

# 将1.txt的编码格式由UTF-8转为GB2312
iconv -f UTF-8 -t GB2312 1.txt  
```

##### 1.23. ps
```shell
参数:
    e                       # 显示所有进程 (仅显示: PID, TTY, TIME, CMD)
    f                       # 显示所有字段 (如: 用户UID, PPID, C, STIME)
    a                       # 显示当前终端下的所有进程
    u                       # 当前用户进程及内存使用情况 (如: %CPU, %MEM)
    x                       # 显示没有控制终端的进程

ps -ef                      # 显示所有进程 (包含所有字段)
                            #   UID:    用户ID, 进程的创建者;
                            #   PID:    进程ID;
                            #   PPID:   父进程ID;
                            #   C:      CPU使用率, 即进程所占用的CPU比重;
                            #   STIME:  进程运行时间, 即进程当前寿命;
                            #   TTY:    本终端;
                            #   TIME:   进程累计占用CPU的时间;
                            #   CMD:    命令名称 (包含命令所在路径)/进程名称

ps -aux                     # 查看当前终端下的所有进程 
                            #   USER:   进程所属的用户;
                            #   PID:    进程ID;
                            #   %CPU:   进程占用CPU的比重;
                            #   %MEM:   进程占用物理内存的比重;
                            #   VSZ:    virtual size, 进程占用虚拟内存的大小 (KB);
                            #   RSS:    进程占用物理内存的大小 (KB);
                            #   TTY:    进程运行的终端;
                            #   STAT:   status, 进程状态 (详见下文);
                            #   START:  进程开始启动的时间;
                            #   TIME:   进程累计占用CPU的时间;
                            #   COMMAND: 命令名称 (包含命令所在路径)/进程名称

ps -aux --sort=+pcpu        # 按%CPU升序查看各进程
ps -aux --sort=-pmem        # 按%MEM降序查看各进程
ps -el                      # 查看所有进程和父进程 (kthread和systemd的父进程都是0(idle进程))
                            #   PRI:    优先级, 范围0 ~ 99
                            #   NI:     nice值, 范围-20 ~ +19; PRI = 80 + NI, NI越大, PRI越大, 优先级越低

STAT (进程状态):
    S                       # 睡眠状态, 可以被唤醒
    R                       # 进程正在运行
    T                       # 进程已停止
    W                       # 内存交互状态
    Z                       # 僵尸进程
    <                       # 高优先级
    N                       # 低优先级
    L                       # 被锁入内存
    s                       # 包含子进程
    I                       # 多线程
    +                       # 位于后台
```

##### 1.24. top
```shell
top                         # 实时查看进程运行资源 (每3s刷新一次)
                            #   PID:    进程号;
                            #   USER:   进程所有者 (用户);
                            #   PR:     优先级;
                            #   NI:     nice值, 数值越大, 优先级越低;
                            #   VIRT:   交换空间 + 保留空间, 虚拟内存总量 (KB);
                            #   RES:    保留空间 (KB);
                            #   SHR:    共享内存大小 (KB);
                            #   S:      Status, 进程状态, 同上文中的STAT;
                            #   %CPU,   %MEM: 同"ps -u"命令描述;
                            #   TIME+:  进程累计占用CPU的时间 (单位: 0.01s);
                            #   COMMAND: 同"ps -u"命令描述

top -d 2                    # 指定时间: 每2s刷新一次
top -p 1001                 # 仅实时查看某一进程(进程号为1001)的状态
top -p 1001 -c              # 查看进程1001的同时, 显示对应的命令行参数 (启动参数)
```

##### 1.25. which
功能：查看命令所在路径。
```shell
which ls                    # 查看ls命令所在路径: /usr/bin/ls
```

##### 1.26. arch
```shell
arch                        # 查看处理器架构
```

##### 1.27. uname
```shell
uname                       # 查看系统信息
uname -s                    # 显示内核名称, 如: Linux
uname -n                    # 显示网络节点上的主机名 (host)
uname -r                    # 显示内核发行号, 如: 5.19.0-46-generic
uname -v                    # 显示内核版本 (包括日期, 桌面系统名称等)
uname -m                    # 效果等同于arch, 如: x86_64
uname -p                    # 显示处理器类型, 如: x86_64
uname -i                    # 显示硬件平台, 如: x86_64
uname -o                    # 显示操作系统名称, 如: GNU/Linux
uname -a                    # 依次显示上述信息 (p和i可被跳过)
```

##### 1.28. find
```shell
find ./ -name 1.txt         # 在当前路径下查找名字为1.txt的文件
find ./ -user xiaoming      # 在当前路径下查找用户为'xiaoming'的文件和目录
find ./ -type f             # 在当前路径下找出所有文件 (非目录)
find ./ -type f -name file  # 未指定file是否有后缀, 故指定文件类型(f), 非目录
find ~/ -type f -atime +2   # 查找过去2天内未被使用过的文件 (在~/路径下找)
find ~/ -type f -mtime +2   # 查找过去2天内未被创建或修改过的文件 (在~/路径下找)
find ~/ -type f -mtime -2   # 查找过去2天内被创建或修改过的文件 (在~/路径下找)
find ~/ -maxdepth 1 -type f # 深度为1, 仅查找当前目录, 不包括子目录
```

##### 1.29. chmod
功能：更改文件的权限。

```shell
参数:
    u                       # user, 用户, 即文件或目录的所有者 (owner)
    g                       # group, 用户组, 即文件或目录所属的组
    o                       # others, 其他用户, 除了用户和用户组之外的用户
    a                       # 以上三者所有

操作:
    +                       # 追加权限
    -                       # 取消权限
    =                       # 更改权限 (取消文件或目录所有权限, 并更改为新权限)

权限:
    r                       # read, 可读
    w                       # write, 可写
    x                       # execute, 可执行

选项:
    R                       # 递归修改目录及其子目录下的所有文件和目录权限
    v                       # 显示命令执行过程的详细信息
    c                       # 只有文件或目录权限被修改时才显示详细信息
    f                       # 不显示错误信息

chmod +x a.out              # 使a.out具有可执行权限, 相当于: chmod u+x a.out
chmod u-w a.out             # 使当前所有者失去对a.out的写权限
chmod g+w a.out             # 使用户组具有对a.out的写权限 (所有者不受影响)
chmod ugo+wr a.out          # 所有者, 组和其他用户都具有读写权限
chmod a+wr a.out            # 功能同上 (a = ugo)
chmod a=rwx a.out           # 直接等于新权限
chmod -v a+wr a.out         # 显示权限更改信息
                            #   -r--r--r--: 所有者可读, 组可读, 其他用户可读;
                            #   -rw-rw-rw-: 所有者可读写, 组可读写, 其他用户可读写;
                            #   drwxrwxr-x: 是一个目录(d), 所有者可读可写可执行, 用户组可读可写可执行, 其他用户可读可执行, 不可写
```

##### 1.30. chown
功能：更改文件或目录的所有者

```shell
chown -R LiMing dir1        # -R表示递归, 即包括dir1和其下的所有的子文件
chown -R LiMing file1       # 文件file1的所有者更改为LiMing
```

##### 1.31. chgrp
功能：更改文件或目录的用户组

```shell
chgrp -R LiMing dir1        # -R表示递归, 即包括dir1和其下的所有的子文件
chgrp -R LiMing file1       # 文件file1的用户组更改为LiMing 
```

##### 1.32. passwd
```shell
passwd                      # 更改root用户的密码
passwd user1                # 更改账户user1的密码
passwd -l user1             # 锁定账户
passwd -u user1             # 解锁账户
```

##### 1.33. useradd
```shell
useradd -m xiaoming         # 新建用户xiaoming, 并创建主目录/home/xiaoming
adduser xiaoming            # adduser和useradd -m类似

选项:
    c                       # comment, 账户描述
    d                       # 新账户的主目录
    e                       # 新账户的过期日期
    g                       # 指定新账户的组名称或组ID
    m                       # 创建用户主目录
    M                       # 不创建用户主目录
    p                       # 加密后的新账户密码
    r                       # 创建一个系统账户
    s                       # 指定新账户登录shell
    u                       # 指定新账户的用户ID

# 创建用户, 并指定/home/123路径作为该用户的主目录 (若不指定, 将默认使用/home/xiaoming作为主目录)
useradd -d /home/123 xiaoming   
# 指定账户过期时间
useradd xiaoming -e 2024-10-10  

# 创建账户的同时添加账户描述, 不可登录 (nologin), 不创建主目录, 并指定用户ID = 9999
useradd -M -c "new user" -s /sbin/nologin -u 9999 xiaoming

userdel xiaoming            # 删除用户, 但保留主目录/home/xiaoming
userdel -r xiaoming         # 删除用户及主目录/home/xiaoming
```

##### 1.34. dpkg
```shell
dpkg -i xxx.deb             # 安装xxx.deb
dpkg -r xxx                 # 删除xxx.deb
dpkg -l                     # 列出已安装的deb包
dpkg -s xxx                 # 查看已安装的包的信息
```

##### 1.35. apt-get
```shell
apt-get install xxx         # 安装/更新包
apt-get update              # 升级列表中的软件包
apt-get upgrade             # 升级所有已安装的软件
apt-get check               # 确认依赖是否正确
apt-get clean               # 清理缓存
apt-get remove --purge xxx  # 移除软件包xxx.deb, 并连同其依赖一起销毁 (--purge)
```

##### 1.36. history
```shell
history                     # 显示历史命令
```

##### 1.37. dmesg
```shell
dmesg                       # 打印内核信息
dmesg -l info               # 限制输出级别, 只打印info
                            #   emerg:  系统无法使用
                            #   alert:  操作必须立即执行
                            #   crit:   紧急条件
                            #   err:    错误条件
                            #   warn:   警告条件
                            #   notice: 正常但重要的条件
                            #   info:   信息
                            #   debug:  调试级别的消息

dmesg -d                    # 显示打印消息之间的时间差
dmesg -T                    # 显示易读的时间戳
dmesg -t                    # 不显示任何时间戳 (包括默认的时间格式)
```

##### 1.38. taskset
功能：显示或更改某个进程的CPU亲和力

```shell
taskset -p 123              # 查看PID为123的进程所在CPU (16进制显示, 每1位表示1个核), 如结果为fff, 表示该进程可运行在12个核上
taskset -p ff 123           # 设置进程123可运行的CPU, 这里仅允许CPU0 ~ CPU7运行
taskset -pc 0-7 123         # 和上一条指令效果类似, 不同的是这里采用十进制
taskset -pc 0,8-10 123      # 允许逗号分隔
taskset -pc 0-11:2 123      # 跨度为2, 即允许CPU核心为: 0,2,4,6,8,10
taskset -c 11 ./test &      # 后台运行./test, 并绑定到第11个核
```

##### 1.39. 系统开关机命令
```shell
reboot                      # 重启
shutdown -r now             # 重启
shutdown -h now             # 关机
init 0                      # 关机
telinit 0                   # 关机
shutdown -h                 # 时:分 & 设置自动关机时间 
shutdown -c                 # 取消自动关机时间
logout                      # 注销
```

##### 1.40. 操作符
```shell
# command                   # 注释, 该命令将不会执行. 如: #ls, ls命令不会执行
command1 && command2        # 前一个命令执行成功后, 紧接着执行后一个命令
command1 || command2        # 前一个命令执行失败后, 紧接着执行后一个命令
command1 | command2         # 管道操作, 命令1的输出结果作为命令2的输入
command1; command2          # command1执行完毕后(不论成败), 紧接着执行command2
`command`                   # 反引号, 用于嵌套命令; 反引号内的命令优先执行
\                           # 转义; 如: date +%F\ %T, 两个%之间应连续, 不能分隔; 使用'\'对空格进行转义, 使其暂时丧失分隔符的功能
''                          # 单引号, 引号内无法解析变量, 变量名被直接当成字符串处理
""                          # 双引号, 引号内可解析变量值(如$1, $PATH)
! +                         # 命令序号, 可搭配history命令使用, 用于调用之前的命令
>                           # 输出到文件. 如: dmesg > abc.txt, 将内核信息保存到文件abc.txt, 如abc.txt已有内容, 将覆盖原内容
>>                          # 输出到文件. 如: dmesg >> abc.txt, 将内核信息保存到文件abc.txt, 如abc.txt已有内容, 则在原内容基础上追加到后面
```

-----------------------------------------------------------------------------
#### 2. 文本命令
##### 2.1. cat
功能：顺序查看文本 (从第一行开始)。

```shell
cat 123.txt                 # 查看123.txt
```

##### 2.2. tac
功能：逆序查看文本 (从最后一行开始)

```shell
tac 123.txt                 # 查看123.txt
```

##### 2.3. head
功能：查看文本的前几行。

```shell
head -10 123.txt            # 仅查看123.txt的前10行
head -c 2KB 123.txt         # 仅查看123.txt的前2KB内容
                            #   b:  512bytes
                            #   KB: 1000bytes
                            #   K:  1024bytes
                            #   MB: 1000KB
                            #   M:  1024K
                            #   GB: 1000MB
                            #   G:  1024M
```

##### 2.4. tail
功能：查看文本的后几行。

```shell
tail -10 123.txt            # 仅查看123.txt的最后10行
tail -c 2KB 123.txt         # 仅查看123.txt的最后2KB内容; 用法同head
tail -f -10 123.txt         # 实时更新并查看后10行 (可用于追踪日志)
```

##### 2.5. more
功能：分页式查看文本 (使用回车键滚动查看)。

```shell
more 123.txt                # 查看123.txt; 需使用回车键加载未查看过的内容; 已看过的内容可使用鼠标滚轮； 退出more后, 文件内容保留在当前shell
dmesg | more                # 分页式查看内核信息
```

##### 2.6. less
功能：分页式查看文本 (使用鼠标滚轮查看)。

```shell
less 123.txt                # 查看123.txt; 使用鼠标滚轮可加载下一页内容; 退出less后, 文本内容不会保留在shell, 即less与当前shell独立
dmesg | less                # 分页式查看内核信息
```

##### 2.7. uniq
功能：取文本并集 (不能直接使用)。

##### 2.8. sort
功能：文本排序。

```shell
sort 1.txt 2.txt            # 将1.txt和2.txt的所有行排序 (可能改变行的顺序, 但每行内容不变); 原则为: 根据ascii由小到大顺序排序, 并打印到shell
sort 1.txt 2.txt | uniq     # 排序两个文件, 并对文本行去重复 (并集)
sort 1.txt 2.txt | uniq -u  # 排序两个文件, 并输出二者的不同行 (补集)
sort 1.txt 2.txt | uniq -d  # 排序两个文件, 并输出二者的相同行 (交集)
```

##### 2.9. comm
功能：已排序文本比较。

```shell
comm 1.txt 2.txt            # 直接输出两个文件的差异行 (效果一般, 不建议用)
comm -1 1.txt 2.txt         # 不输出1.txt特有的行, 即: 只输出2.txt
comm -2 1.txt 2.txt         # 不输出2.txt特有的行, 即: 只输出1.txt
comm -12 1.txt 2.txt        # 输出1.txt和2.txt的共同行 (交集)
comm -3 1.txt 2.txt         # 输出1.txt和2.txt的不同行 (补集)
```

##### 2.10. paste
功能：文本合并。

```shell
paste 1.txt 2.txt           # 合并输出 (1.txt在第1列, 2.txt在第2列)
paste -d '-' 1.txt 2.txt    # 合并输出, 每行的第1列和第2列之间改用'-'连接(默认是空格连接)
```

##### 2.11. hexdump
功能：查看十六进制文件

```shell
hexdump -C 123.bin          # 将123.bin以16进制格式输出
```

##### 2.12. 正则表达式
```shell
[]                          # 中括号, 用于表示一组可能出现的字符. 如: [Aa]uthor, 即可同时匹配Author和author两个单词
[-]                         # 中括号内部含'-', 可用于表示区间. 如: [A-Z], 表示从A ~ Z的其中一个单词; 也可同时写多个
\                           # 转义字符, 比如[5-8], 正常情况下'-'表示区间, 那么, '-'本身的含义将无法生效, 要使其失去"区间"的功能, 需要加'\'转义. 如: [5-8\-], 即, 符合5 ~ 8这个区间, 或者字符等于 '-'。除'-'之外, 许多特殊字符也需要根据实际情况转义, 如'{', '}', '(', ')', '[', ']', '\'等
[^]                         # 中括号内部含'^', 可用于表示取反, 即不在区间内. 如: [^0-5], 表示非0 ~ 5区间内的任何字符; k[^h]g, 表示'k'和'g'之间不能是字符'h'
\d                          # 特殊字符, 上述中, 对特殊字符转义可使其失去特殊功能, 这里则是对普通字符转义, 使其拥有特殊功能. \d表示任意一个数字
\D                          # 大写D, 反操作, 表示非数字
\w                          # 特殊字符, 表示任意一个字母或数字(a ~ z, A ~ Z, 0 ~ 9, _). 如: j\wp, 既可表示j7p, 也可以表示jYp, 也可以表示jfp, ......
\W                          # 大写W, 反操作, 表示非字符(非字母和数字)
\s                          # 特殊字符, 表示空格
\S                          # 大写S, 反操作, 表示非空格
.                           # 特殊字符, 表示任意一个字符, 是'\w'的超集. 但不能匹配'\n'
^                           # 字符串开始, 如: ^fk, 表示以fk为起始的字符串, 如fky
$                           # 字符串结束, 如: ky$, 表示以ky为结束的字符串, 如fky
\b                          # 表示边界, 即, \b的两侧不能有其他字符. 如以下一组单词: it, itself, vit, 若正则表达式为: \bit\b, 则itself和vit均不能被匹配
?                           # 可选字符, 即可有可无. 如: ptr[a-t]?u, 表示ptr和u之间可以有其他字符, 也可以没有. 如ptru, ptrau, 均可
{n}                         # 特殊格式, 表示某个字符重复的次数为n. 如agt{3}yre, 表示字符't'会重复3次: agtttyre
{m,n}                       # 特殊格式, 表示某个字符重复的次数在m ~ n之间. 如agt{0,3}yre, 表示该单词可以是如下其中一个: agyre, agtyre, agttyre, agtttyr. 上述例子, 具体的字符明确. 但如写为: \w{5,6}, 此时将按照一次性6个字符来匹配, 对于agtttyre, 只能匹配agtttyr; 但如写为: \w{5,6}?, 此时将按照一次性5个字符来匹配, 此时只有agyre被匹配到
{m,}                        # 不写n, 表示没有上限
{0,}                        # m = 0, 至少重复0次; 可简化为: * ===> 如: \d*, 或\d{0,}, 即至少有0个数字
{1,}                        # m = 1, 至少重复1次; 可简化为: + ===> 如: \d+, 或\d{1,}, 即至少有1个数字
*                           # 同{0,}
+                           # 同{1,}
()                          # 分组, 括号中的内容将被提取. 如: 1234-90785, ===> (\d{4})-(\d{5}), 将提取到两组数据: $1 = 1234, $2 = 90785
|                           # 或条件, 一般需结合分组使用. 如: (\.mp4|\.mp3)
(?:正则表达式)               # 非捕获分组, 用法同分组, 但不会得到$1, $2, ..., 主要目的是嵌套多层表达式, 比如可以使用'|'功能. 如: (?:\d{2}|\d{6})
\1,\2,...                   # 可获取之前的分组, 即分组回溯. 如: <data>20240808</data>, 此处前后都有一个data, 可写为: <(data)>\w*</\1>, 使用\1来引用分组(data)
(?=正则表达式)               # 正向前瞻, 即当前字符右侧需"满足""正则表达式". 如: you(?=r), 故your符合条件
(?!正则表达式)               # 反向前瞻, 即当前字符右侧需"不满足""正则表达式". 如: you(?!r), 故your不符合条件
(?<=正则表达式)              # 正向后顾, '<'指向左边, 其实就是当前字符左侧需"满足""正则表达式". 如: (?<=y)our, 故your符合条件
(?<!正则表达式)              # 反向后顾, '<'指向左边, 其实就是当前字符左侧需"不满足""正则表达式". 如: (?<!y)our, 故your不符合条件
```

##### 2.13. grep
功能：主要用于搜索和筛选，并以行为单位显示匹配结果。
假设有文本123.txt，其中内容为：
```
    I am xiaoming
    I am from Chinese
    what about you ?
    1 4 3 7 5
```

用法如下：
```shell
grep -n "am" 123.txt        # 显示行号
grep -c "am" 123.txt        # 对匹配结果进行次数统计
grep -i "am" 123.txt        # 不区分大小写
grep -v "am" 123.txt        # 反向筛选(即输出不符合匹配条件的结果)
grep -w "am" 123.txt        # 完全匹配; 如匹配条件为abc, 则abcd不能被匹配
grep -o "am" 123.txt        # 只显示匹配成功的内容, 如"I am xiaoming", 匹配"am"时, "I"和"xiaoming"不会被显示
grep -A1 "am" 123.txt       # after 1, 同时显示匹配结果的后一行, 如-A2, -A3, ...
grep -B1 "am" 123.txt       # before 1, 同时显示匹配结果的前一行, 如-B2, -B3, ...
grep -C1 "am" 123.txt       # A1和B1的合体, 同时显示匹配结果的前后一行, 如-C2, -C3, ...
grep -G "^I.*am" 123.txt    # 使用基本正则表达式
grep -E "^I.*am" 123.txt    # 使用扩展正则表达式
grep -P "^I.*am" 123.txt    # 使用Perl正则表达式
grep -x "am" 123.txt        # 仅匹配整行都符合条件的行
grep -m 1 "am" 123.txt      # 在指定数量次匹配后停止继续匹配
grep -b "am" 123.txt        # 显示字节偏移(与-n类似, 只不过-b显示的是匹配内容所在文本内的字节偏移, -n显示匹配内容所在行)
```

##### 2.14. sed
功能：主要用于搜索和替换，以行为单位执行。

```shell
选项:
    -n                              # 与grep中的"-n"不同, 这里表示安静输出. sed默认会显示除匹配结果外的其他不相干内容, 加入"-n"选项将只显示经过sed处理的那一行
    -r                              # 使用扩展正则表达式
    -E                              # 效果同"-r"
    -i                              # sed默认修改的是文本的副本, 并非本体; 使用"-i"选项, sed将直接修改原文本

function:
    a                               # 在指定行后面插入一行(类似于vim的插入)
    d                               # 删除
    i                               # 在指定行前面插入一行(类似于vim的插入)
    p                               # 打印
    s                               # 替换 (与"g"同时使用, 表示全局替换, 即: 替换整个文本. 否则只替换行的第一个匹配内容)
    I                               # 与小写"i"功能完全不一样, 这里是忽略大小写

# 例: dmesg > tmp.txt

sed -n '/linux/p' tmp.txt           # 筛选并打印(p)含有"linux"字符串的行("-n"安静输出, 不显示不相关的内容; 否则将显示tmp.txt的全部内容, 且含有"linux"的行会再被重复打印一次)
sed -n '/linux/d' tmp.txt           # 筛选并删除(d)含有"linux"字符串的行
sed -n '/^a/d' tmp.txt              # 删除以字符a开头的行
sed -n '3,9d' tmp.txt               # 删除第3 ~ 9行
sed -n -i '3,9d' tmp.txt            # 直接将tmp.txt的第3 ~ 9行永久删除
sed -n '3,9p' tmp.txt               # 打印第3 ~ 9行
sed -n '3p' tmp.txt                 # 只打印第3行
sed -n '3a =====' tmp.txt           # 在第3行后面插入一行, 内容为"====="
sed -n 's/linux/unix/' tmp.txt      # 将每行的第一个"linux"字符串替换为"unix"(使用"s"功能, 最后一定要有终止符, 也就是"unix"后面的"/"; 格式符形式不固定, 可以用"/", 也可以用"#", 也可以用数字. 如: sed -n 's#linux#unix#' 123.txt, sed -n 's2linux2unix2' 123.txt; 随意, 只要前后一致即可)
sed -n 's/linux/unix/p' tmp.txt     # 实现上一个功能的同时, 将最终替换结果打印
sed -n 's/linux/unix/g' tmp.txt     # 上述功能只能替换每行的第一个, 使用"g"可替换所有
sed -n 's/linux/unix/gIp' tmp.txt   # 全局替换, 忽略大小写, 打印最终结果
sed -n 's2linux2unix2gIp' tmp.txt   # 全局替换, 忽略大小写, 打印最终结果 (此处用数字2表示分隔, 其实用什么来分隔都可以, 只要是保证前后都使用该分隔即可)
```

##### 2.15. awk
功能：与grep，sed不一样，awk以列为单位操作。
假设有文本123.txt，其中内容为：
```
    I am xiaoming
    I am from Chinese
    what about you ?
    1 4 3 7 5
```

用法如下：
```shell
awk '{print $1}' 123.txt                    # 打印第1列 (I I what 1)
awk '{print $NF}' 123.txt                   # 打印最后1列 (xiaoming Chinese ? 5)
awk '{print $1,$NF}' 123.txt                # 打印第1列和最后1列
awk 'NR==1' 123.txt                         # 取出第1行数据 (I am xiaoming)
awk 'NR>1' 123.txt                          # 取出第1行以上的数据 (不包括第1行)
awk 'NR>=1' 123.txt                         # 取出第1行及以上的数据 (包括第1行)。另外还有"<", "<=", 意思类似
awk 'NR==4' 123.txt | awk '{print $2*$3}'   # 取出第4行数据, 并计算第2列和第3列的乘积 (4 * 3 = 12)
awk 'NR==4{print $2*$3}' 123.txt            # 效果同上
awk '{print $1,"xxxxx",$2}' 123.txt         # 在第1列和第2列之间加入一段字符串 (","表示空格)
awk 'NR<3 && NR>=1' 123.txt                 # 显示第1行和第2行
awk 'NR==3 || NR==1' 123.txt                # 显示第1行和第3行
awk 'NR==3 || NR==1{print $2}' 123.txt      # 显示第1行的第2列, 和第3行的第2列
awk '/am/' 123.txt                          # 筛选并打印含有"am"字符串的行
awk -F ' ' '{print $1"-"$2"-"$3}' 123.txt   # "-F"指定分隔符为空格, 一个空格表示一列
awk -F '/' '{print $1"-"$2"-"$3}' 123.txt   # "-F"指定分隔符为"/", 一个"/"表示一列
awk -F '/' '$2~/^a/' 123.txt                # 在第2列中找到含有字符a开头的行 (am和about均满足匹配条件, 打印第1 ~ 3行)
awk -F '/' '$2~/m/' 123.txt                 # 在第2列中找到含有字符m的行 (am满足匹配条件, 打印第1 ~ 2行)
awk -F '/' '$2~/^m/' 123.txt                # 在第2列中找到含有字符m开头的行 (无任何行满足条件)
awk -F '/' '$2~/m/{print $2}' 123.txt       # 在第2列中找到含有字符m的行 (am满足匹配条件, 打印第1 ~ 2行的第2列)
awk -F ' ' '$4~/e$/' 123.txt                # 在第4列中找到含有字符e结尾的行 (打印: i am from Chinese)
```

-----------------------------------------------------------------------------
#### 3. 磁盘命令
##### 3.1. mount
功能：挂载磁盘。

```shell
mount /dev/mmc0blk1p2 /boot/rootfs          # 挂载mmc0blk1p2设备到其他路径
mount -t nfs 127:0.0.1:/tmp /mnt            # 挂载本地的tmp目录到/mnt路径 (指定类型为NFS服务)
mount -t vfat /dev/sda1 /mnt/disk           # 挂载一个windows FAT32文件系统
mount -o loop 123.iso /mnt/iso              # 挂载一个iso镜像文件

# 挂载远程nfs主机的主目录到本地的/mnt下(前提是/home/ubuntu目录允许nfs服务, 详见下文"网络命令-nfs")
mount -t nfs -o nolock,vers=3 192.168.253.231:/home/ubuntu /mnt
```

##### 3.2. umount
功能：卸载磁盘

```shell
umount /boot/rootfs         # 卸载该路径的挂接
umount -n /boot/rootfs      # 卸载该路径的挂接, 但不写入/etc/mtab文件 (/etc/mtab无法写入时可以成功卸载)
```

##### 3.3. df
功能：显示分区列表和磁盘占用

```shell
df                          # 显示已挂载的分区列表 (以块的形式显示)
df -h                       # 显示已挂载的分区列表 (1K = 1024bytes)
df -H                       # 显示已挂载的分区列表 (1K = 1000bytes)
df -a                       # 显示所有 (包含虚拟, 重复和无法访问的)
df -hT                      # 同时显示文件系统类型
df -h -t ext4               # 只显示指定类型为ext4的文件系统
```

##### 3.4. dd
功能：磁盘数据复制。

```shell
参数：
    bs                      # 一次读写的字节数 (默认: 512字节)
                            #   支持单位:
                            #       c:  1个char
                            #       w:  2个char
                            #       b:  512bytes
                            #       KB: 1000bytes
                            #       K:  1024bytes
                            #       MB: 1000KB
                            #       M:  1024K
                            #       ...
                            #       1KiB = 1K
                            #       1MiB = 1M
    cbs                     # 一次转换的字节数
    ibs                     # 一次读取的字节数 (会被bs覆盖)
    obs                     # 一次写入的字节数 (会被bs覆盖)
    if                      # 输入文件
    of                      # 输出文件
    seek                    # 从输出文件的第几个块开始写 (1块 = obs)
    skip                    # 从输入文件的第几个块开始读 (1块 = ibs)
    iflag                   # 读文件时的选项 (输入标志)
                            #   可选:
                            #       append:     追加模式, 隐含了conv=notrunc;
                            #       direct:     使用直接I/O存取模式;
                            #       dsync:      使用同步I/O存取模式
                            #       nonblock:   使用无阻塞I/O存取模式;
                            #       noatime:    不更新访问时间;
    oflag                   # 写文件时的选项 (输出标志); 同iflag
    count                   # 只复制指定数量的输入块
    conv                    # 符号列表, 主要用于文件设置
                            #   常用:
                            #       nocreat:    不要创建输出文件;
                            #       notrunc:    不要截断输出文件

# 将1.img烧写到/dev/sda, 从第2个块开始
dd iflag=dsync oflag=dsync if=1.img of=/dev/sda bs=512 seek=2

# 接着上次最后烧录的位置, 追加一个1.txt
dd iflag=dsync conv=notrunc oflag=append if=1.txt of=/dev/sda
```

##### 3.5. mkfs
功能：创建文件系统。

```shell
mkfs /dev/sda1                      # 在/dev/sda1分区创建一个文件系统
mkfs -t vfat 32 -F /dev/sda1        # 创建一个FAT32文件系统
mkfs.vfat -F 32 -n boot /dev/sda1   # 格式化为FAT32分区并命名为boot
mkfs.ext4 -L root /dev/sda2         # 格式化为ext4分区并命名为root
```

##### 3.6. fdisk
```shell
fdisk -l                    # 查看磁盘信息
fdisk /dev/sda              # 进入命令模式, 可格式化和分区
```

-----------------------------------------------------------------------------
#### 4. 网络命令
##### 4.1. ifconfig
```shell
ifconfig                    # 网络信息查看
ifconfig eth0               # 显示一个以太网卡的配置
ifconfig eth0 up            # 启用eth0
ifup eth0                   # 同上
ifconfig eth0 down          # 禁用eth0
ifdown eth0                 # 同上
dhclient eth0               # 以dhcp模式启用eth0

# 设置eth0的ip和子网掩码
ifconfig eth0 192.168.253.231 netmask 255.255.255.0
# 添加默认网关
route add default gw 192.168.253.1
```

##### 4.2. wget
功能：指定网站下载。

```shell
# 指定网站下载xxx
wget https://www.xxxx.com/xxx
```

##### 4.3. curl
功能：网络请求。

```shell
curl https://www.xxxx.com   # 获取请求, 并输出响应内容
```

##### 4.4. ssh
```shell
ssh -T git@github.com       # 尝试连接git
```