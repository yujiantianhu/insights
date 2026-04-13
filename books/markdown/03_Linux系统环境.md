<h1 align="center">第3章 Linux系统环境</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 文件目录](#1-文件目录)
- [2. 常用文件](#2-常用文件)
  - [2.1. /etc/passwd](#21-etcpasswd)
  - [2.2. /etc/shadow](#22-etcshadow)
  - [2.3. /etc/profile](#23-etcprofile)
- [3. 环境配置](#3-环境配置)
  - [3.1. 修改默认启动内核](#31-修改默认启动内核)
- [4. 桌面系统：ubuntu](#4-桌面系统ubuntu)
  - [4.1. 双系统安装方法](#41-双系统安装方法)
  - [4.2. Python3与PyQt5](#42-python3与pyqt5)
  - [4.3. CH34x](#43-ch34x)
  - [4.4. 通用工具](#44-通用工具)
  - [4.5. VsCode](#45-vscode)
  - [4.6. TFTP](#46-tftp)
  - [4.7. NFS](#47-nfs)
  - [4.8. SSH](#48-ssh)
  - [4.9. Git](#49-git)
  - [4.10. VMware](#410-vmware)
  - [4.11. gdb \& JLink联调](#411-gdb--jlink联调)
  - [4.12. java jdk](#412-java-jdk)
  - [4.13. PetaLinux](#413-petalinux)
  - [4.14. Tips](#414-tips)

-----------------------------------------------------------------------------
#### 1. 文件目录
    （敬请期待）

-----------------------------------------------------------------------------
#### 2. 常用文件
##### 2.1. /etc/passwd
键入命令”cat /etc/passwd”，得到：
```shell
root:x:0:0:root:/root:/bin/bash
daemon:x:1:1:daemon:/usr/sbin:/usr/sbin/nologin
bin:x:2:2:bin:/bin:/usr/sbin/nologin
sys:x:3:3:sys:/dev:/usr/sbin/nologin
sync:x:4:65534:sync:/bin:/bin/sync
games:x:5:60:games:/usr/games:/usr/sbin/nologin
man:x:6:12:man:/var/cache/man:/usr/sbin/nologin
...
```

以第1行为例，以冒号隔开，拆分为几个部分：
```shell
root                # 用户名
x                   # 密码占位符
0                   # 用户ID
0                   # 组ID
root                # 用户描述
/root               # /root为用户root的主目录
/bin/bash           # shell登录器
```

##### 2.2. /etc/shadow
键入命令”sudo cat /etc/shadow”，得到：
```shell
root:$y$j9T$oBl4INMNMZzDiDiIw3.DE.$dBON5uN9oF9c4VT2kPr/uqr4U1PxYvnccJZcmjCr/I0:19287:0:99999:7:::
daemon:*:19213:0:99999:7:::
bin:*:19213:0:99999:7:::
sys:*:19213:0:99999:7:::
sync:*:19213:0:99999:7:::
games:*:19213:0:99999:7:::
man:*:19213:0:99999:7:::
```

以第1行为例，以冒号隔开，拆分为几个部分：
```shell
root                # 用户名
$y$j9.../I0         # 密码加密
19287               # 最近更改密码的日期
0                   # 第0天后可再次更改密码
99999               # 第99999天后必须修改密码
7                   # 第(99999-7)天后必须修改密码
空白1 (设该值为x)    # 第(99999+x)以前都可以改密码
空白2 (设该值为y)    # y = 99999 - (当前时间 - 密码上一次修改的时间)
空白3 (设该值为z)    # 无效
```

##### 2.3. /etc/profile
命令行显示路径及用户：打开“/etc/profile”，此时可看到最前面就有关于PS1的设置。
```shell
if [ "$PS1" ]; then
    if [ "`id -u`" -eq 0 ]; then
        export PS1='# '
    else
        export PS1='$ '
    fi
fi
```

root用户的id为默认为0，故当为root用户时，id -u的结果为0，PS1='# '。可将它改成如下形式（注意：“\”表示转义，如“\u”，表示引用为用户名；如果是单纯显示某个字符，不需要加“\”，如显示字符@、#、$等；如写成“\#”；将会显示命令个数，而不是字符“#”）：
```shell
if [ "$PS1" ]; then
    if [ "`id -u`" -eq 0 ]; then
        export PS1="\u@\h: \`pwd\`# "
    else
        export PS1="\u@\h: \`pwd\`$ "
    fi
fi
```

-----------------------------------------------------------------------------
#### 3. 环境配置
##### 3.1. 修改默认启动内核
```shell
# 查看可以更新的内核版本:
apt-cache search linux
# 安装新内核:
sudo dpkg -i *.deb

# 修改默认启动内核, 并修改grub文件的GRUB_DEFAULT
# 此项可不操作, 若新安装的内核为旧内核, 只需将更高版本的内核都卸载, 就可回退;
# 若新安装的内核为最高版本, 无需处理. ubuntu开机默认启动最高版本内核
vim /etc/default/grub
GRUB_DEFAULT="0"(格式可以为"1>2")

# 查看当前安装的内核:
dpkg --get-selections | grep linux

# 卸载无用的内核
sudo apt remove linux-image-<版本>-generic
sudo apt remove linux-headers-<版本>
sudo apt remove linux-headers-<版本>-generic
sudo apt remove linux-modules-<版本>-generic

# 更新启动引导
sudo update-grub

# 重启
reboot
```

-----------------------------------------------------------------------------
#### 4. 桌面系统：ubuntu
##### 4.1. 双系统安装方法
```
本方法适用于: win10与ubuntu使用不同的磁盘分区, 如: 
在E盘压缩卷, 开辟一块空白区域后, 将ubuntu安装到此空白区域, 这样即与E盘独立开来, 当以后自己想删除ubuntu的时候, 不会影响到win10 

1, 在控制面板中关闭“启用快速启动(推荐)”

2, BIOS中关闭Secure Boot, 使能USB UEFI BIOS Support

3, USB启动, 在"install Ubuntu"选项按下键盘e键, 在linux字段后加上nomodeset ===>
    告诉内核在系统启动并运行之前不启动视频驱动程序, 从而跳过显卡启用, 以免卡在开机界面. 
    最终字段显示为: 
        linux  /casper/vmlinuz  file=/cdrom/…………quiet splash nomodeset ---

4, 按下F10保存, 等待安装完毕; 分区主要分:
    /: 根目录, 类似于C盘;
    /home: 主目录, 类似于D盘和E盘;
    /boot: 至少512MB;
    /swap: 1~2倍的系统内存. 
    以上皆选择'逻辑分区', 按需分配即可. 其他的不要改, 确定后等待安装结束, 即可进入系统

5, ubuntu卸载方法:
    在win10“磁盘管理”那里将ubuntu的磁盘格式化或删除卷
    (之前说过ubuntu与win10在不同磁盘, 所以这里格式化或删除卷均不会影响到win10)

    因为efi在系统盘, 与win10共用, 不可以格式化和删除卷！需要进入efi分区找到ubuntu进行删除, 步骤如下:  

    打开cmd(需以管理员身份运行)
    输入命令:  diskpart
    输入命令:  list disk  # 可以看到disk 1是磁盘1
    输入命令:  select disk 1  # 选择本机带有efi系统分区的硬盘
    列出硬盘下所有分区:  list partition # 可以看到分区1是系统, 只有260MB左右
    输入命令:  select partition 1  # 选择efi系统分区
    输入命令:  assign letter=p  # 为该分区指定驱动器号
    再打开一个新的cmd窗口(需以管理员身份运行), 原来的窗口先不要关
    在新窗口执行如下步骤: 
    输入命令:  p:  # 进入刚才指定的驱动器
    输入命令:  dir  # 列出所有文件和文件夹
    输入命令:  cd efi  # 进入efi文件夹
    输入命令:  dir  # 列出efi目录下的文件和文件夹, 可以看到有一个文件叫ubuntu
    输入命令:  rd /s ubuntu  # 删除ubuntu系统文件
    输入命令:  dir  # 查看是否删除成功, 此时ubuntu文件应该已经没有了
    在原来的cmd窗口移除刚刚指定的盘符:  remove letter=p
    卸载完毕
```

##### 4.2. Python3与PyQt5
```shell
1> 首先应更改pip3为国内源:
    mkdir ~/.pip
    vim ~/.pip/pip.conf

    在~/.pip/pip.conf中输入:
    [global]
    # index-url = https://mirrors.aliyun.com/pypi/simple
    # index-url = https://pypi.tuna.tsinghua.edu.cn/simple
    index-url = https://pypi.mirrors.ustc.edu.cn/simple
    重启生效

2> 升级pip3: sudo pip3 install --upgrade pip

Python包的安装: 
4> PyQt5:
        sudo pip3 install pyqt5
5> QtDesigner:
        # 这条命令最后基本都会失败, 不建议使用
        sudo pip3 install pyqt5-tools                       
    或者:      
        # ubuntu22.04会报错, 找不到qt5-default; 可尝试下面这条命令
        sudo apt-get install qt5-default qttools5-dev-tools 
    或者:
        # qtcreator可根据实际需求选择是否安装(830MB左右)
        sudo apt-get install qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools qtcreator 
```

##### 4.3. CH34x
```shell
下载串口USB驱动CH34x, 在解压目录下执行sudo make, 此时会得到一个后缀为.o的可执行文件;
然后运行sudo make load, 再将ch34*.ko复制到系统驱动的目录, 比如: 
    sudo cp -v ch34*.ko /lib/modules/$(uname -r)/kernel/drivers/usb/serial/
然后运行:
    sudo depmod -a
重启即可.

(CH34x.ko的安装方法只需打开Makefile看一下就知道了)

若编译失败, 可根据报错信息修改驱动文件:
1>, 如错误信息为wait_queue_t未定义, 可修改为wait_queue_entry_t; 
2>, 或者有int *指针与unsigned int *指针矛盾, 可修改相应API为static unsigned int
3>, 若insmod ch34x.ko时报错(操作不允许), 则进BIOS关闭电脑安全模式即可
4>, 若无法识别到ttyUSB0, 可删除原装的已过时的CH341.ko
5>, 对于ubuntu22.04, 若仍然无法识别dev/ttyUSB0, 终端输入命令: 
    sudo dmesg | grep brltty, 若显示 --->
        usb 1-13: usbfs: interface 0 claimed by ch341 while 'brltty' sets config #1
    可能原因是被brltty占用了.
    解决方法一: 直接卸载:
        sudo apt remove brltty
    解决方法二: 终止进程:
        sudo systemctl stop brltty-udev.service
        sudo systemctl mask brltty-udev.service
        sudo systemctl stop brltty.service
        sudo systemctl disable brltty.service
```

##### 4.4. 通用工具
```shell
# 安装you-get
sudo pip3 install you-get
# 下载视频:
you-get -o [视频存放路径] [视频网址]
# 下载会员视频(需取出火狐的cookies):
you-get -i cookies.sqlite [视频网址]

# 安装桌面美化工具
sudo apt-get install -y gnome-tweaks gnome-shell-extensions gnome-tweak-tool

# FTP客户端: FileZilla
sudo apt install filezilla

# 安装GNU图像处理程序
sudo apt install gimp

# 安装VLC播放器
sudo apt-get install vlc
# 或者:
sudo apt-get install snapd
sudo snap install vlc

# 安装录屏软件
sudo apt install simplescreenrecorder simplescreenrecorder-lib

# 安装视频编辑工具
sudo apt-get install handbrake-gtk

# 安装图片查看工具
sudo apt install shotwell

# 安装离线词典
sudo apt-get install goldendict

# 安装截图工具
sudo apt install flameshot

# fcitx和谷歌拼音(搜狗拼音, 官网下载即可)
sudo apt install fcitx
sudo apt-get install fcitx-googlepinyin

# 安装git(重启生效)
sudo apt install git
```

##### 4.5. VsCode
```shell
vscode下载慢解决方法: 
    将下载地址中的 az764295.vo.msecnd.net 更换为 
    vscode.cdn.azure.cn <使用国内的镜像服务器加速>

插件: 
    C/C++;
    C/C++ Snippets: C/C++重用代码块;
    C/C++ Advanced Lint: C/C++静态检测;
    C/C++ Extension Pack;
    Code Runner: 代码运行;
    Include AutoComplete: 自动头文件包含;
    Rainbow Brackets: 彩虹花括号;
    Arm Assembly: 汇编语法高亮;
    Chinese(Simplified): 中文显示; 
    vscode-icons: VSCode 资源管理器下各个文件夹的图标;
    compareit: 比较;
    compare Folders: 文件夹比较
    DeviceTree: 设备树语法高亮;
    TabNine AI Autocpmple: AI推荐与自动补全;
    Increment Selection: 数字递增
    Kconfig for the Zephyr Project: Kconfig语法高亮;

常见问题: 
1) C/C++ Advanced Lint, 打开vscode时右下角经常弹出警告, 原因是工具不完整, 可安装: 
    sudo apt install llvm -y
    sudo apt install clang -y
    sudo apt install cppcheck
    sudo pip3 install lizard
    sudo pip3 install flawfinder
2) 文件打开后, 若不编辑, 当打开另一个文件时, 上一个文件会自动关闭:
    设置: 工作台 ---> 编辑管理 ---> Enable Preview, 取消勾选
3) 资源管理器总是跟随当前文件位置:
    设置: 功能 ---> 资源管理器 ---> explore:autoReveal, 选择false
4) 复制vscode代码到word时会将语法高亮一起复制, 可关闭设置:
    设置: 首选项 ---> Editor: Copy With Syntax Highlighting, 取消勾选
```

使用vscode阅读源码，可以建立settings.json设置屏蔽，排除掉一些不相关的文件夹或文件，比如Linux源码（以imx6ull为例，其他处理器需结合自身考虑）:
```json
{
    "search.exclude": {
        "**/node_modules": true,
        "**/bower_components": true,
        "**/*.code-search": true,
        "**/*.cmd":true
    },
    "files.exclude": {
        "**/.git": true,
        "**/.svn": true,
        "**/.hg": true,
        "**/CVS": true,
        "**/.DS_Store": true,
        "**/Thumbs.db": true,

        "**/*.cmd":true,

        "**/arch/alpha": true,
        "**/arch/arc": true,
        "**/arch/arm64": true,
        "**/arch/avr32": true,
        "**/arch/[b-z]*": true,

        "**/arch/arm/mach-[a-h]*": true,
        "**/arch/arm/mach-[k-l]*": true,
        "**/arch/arm/mach-[n-z]*": true,
        "**/arch/arm/mach-in*": true,
        "**/arch/arm/mach-io*": true,
        "**/arch/arm/mach-ix*": true,
        "**/arch/arm/mach-m[a-v]*": true,
        "**/arch/arm/plat-*": true,

        "**/arch/arm/boot/dts/*.cmd": true,
        "**/arch/arm/boot/dts/*.tmp": true,
        "**/arch/arm/boot/dts/[a-h]*": true,
        "**/arch/arm/boot/dts/[j-r]*": true,
        "**/arch/arm/boot/dts/[t-z]*": true,
        "**/arch/arm/boot/dts/i[a-l]*": true,
        "**/arch/arm/boot/dts/i[n-z]*": true,
        "**/arch/arm/boot/dts/imx[1-5]*": true,
        "**/arch/arm/boot/dts/imx7*": true,
        "**/arch/arm/boot/dts/imx6[a-t]*": true,
        "**/arch/arm/boot/dts/imx6[v-z]*": true,
        "**/arch/arm/boot/dts/imx6ul-*": true,
        "**/arch/arm/boot/dts/imx6ull-14*": true,
        "**/arch/arm/boot/dts/imx6ull-9*": true,
        "**/arch/arm/boot/dts/s[a-j]*": true,
        "**/arch/arm/boot/dts/s[l-z]*": true,
        "**/arch/arm/boot/dts/s3*": true,
        "**/arch/arm/boot/dts/s5*": true,

        "**/arch/arm/configs/[a-h]*": true,
        "**/arch/arm/configs/[j-z]*": true,
        "**/arch/arm/configs/i[n-z]*": true,
        "**/arch/arm/configs/imo*": true,
        "**/arch/arm/configs/imx_*": true
    },
}
```

##### 4.6. TFTP
```shell
#
# 注: 服务器(电脑)的远程传输路径设定为/home/ubuntu/xxx, 
#      路径下含tftp和nfs文件夹;
#      服务器ip设定为192.168.253.231
#
# 服务器安装TFTP
sudo apt-get install tftp-hpa tftpd-hpa

# 打开配置文件件/etc/default/tftpd-hpa, 在文件结尾处添加:
TFTP_DIRECTORY="/home/ubuntu/xxx/tftp"
TFTP_OPTIONS="-l -c -s"

# 重启tftp
sudo service tftpd-hpa restart

# 单板通过tftp下载服务器的文件
tftp -g -r zImage 192.168.253.231

# 单板通过tftp上传文件到服务器
tftp -p -l 123.txt 192.168.253.231
```

##### 4.7. NFS
```shell
# 服务器安装nfs
sudo apt-get install nfs-kernel-server rpcbind

# 配置文件, 打开/etc/exports
sudo vim /etc/exports

# 在文件结尾处中添加如下内容:
/home/ubuntu/xxx/nfs *(rw,nohide,insecure,no_subtree_check,async,no_root_squash)

# 重启NFS服务
sudo /etc/init.d/nfs-kernel-server restart

# 可以测试自己挂载自己
sudo mount -t nfs 127:0.0.1:/home/ubuntu/xxx/nfs /mnt

# 单板挂载Linux服务器:
mount -t nfs -o nolock,vers=3 192.168.253.231:/home/ubuntu/xxx/nfs /mnt
```

##### 4.8. SSH
```shell
# 服务器安装ssh
sudo apt-get install openssh-server

# 设置为开机自启动
sudo update-rc.d ssh defaults

# 重启ssh服务
sudo service sshd restart

# 检查ssh状态
sudo service sshd status

# 检查ssh程序进程
sudo ps -e | grep ssh
```

##### 4.9. Git
```shell
若clone失败, 可添加sudo权限试试: 
    sudo git clone xxx

github连接尽量使用ssh, 不用https, 即: git@github.com
假设本地分支为"main" <git branch -M main>
```

1）设置ssh密钥
```shell
创建(不断按Enter即可确认完毕): 
    ssh-keygen -t rsa -C "xxxxxxxx@xxx.com"

获得密钥(id_rsa是私人密钥, id_rsa.pub为公开密钥):
    cd ~/.ssh
    ls
    cat id_rsa.pub

复制密钥至github网站, 从"Settings"处进入"SSH and GPG keys", 选择"New SSH key", 进入粘贴, 然后点击"Add SSH key"完成
```

2）连接github
```shell
# "worker-name"为个人github账户名, 自行定义即可
git config --global user.name "worker-name"
git config --global user.email "xxxxxxxxx@xxx.com"

# 查看user_name
git config user.name
# 查看user_email
git config user.email
```

3）第一次创建本地连接
```shell
以ProjectDemo_V1.0为例:
在github创建仓库ProjectDemo_V1.0, 得到:
    git@github.com:worker-name/ProjectDemo_V1.0.git
本地创建ProjectDemo_V1.0文件夹, 并进入:
cd ~/GitHub/ProjectDemo_V1.0

# 初始化仓库
git init

# 创建并写入数据到README.md
# echo "# ProjectDemo_V1.0" >> README.md

# 添加文件到暂存区: 添加readme文件
git add README.md

# 将暂存区内容添加到仓库中, 并解释本次项目更新的缘由、注意事项或代码改动点
git commit -m "first commit"

# 重命名分支为"main"
git branch -M main

# 设置远程连接仓库
git remote add origin git@github.com:worker-name/ProjectDemo_V1.0.git

# 提交文件到github
git push -u origin main
```

4）文件更新提交
```shell
# 拉取github上的文件: 更新本地仓库
git pull origin main

# 添加所有文件到暂存区
git add ./*

# comment具体内容为: 解释本次项目更新的缘由、注意事项或代码改动点
git commit -m "comment"

# 提交文件到github
git push -u origin main
```

5）若报连接失败，可能是网络代理问题，可输入如下命令
```shell
git config --global --unset http.https://github.com.proxy
```

6）测试连接
```shell
输入命令: 
    ssh -T git@github.com

应显示如下数据, 表示连接成功:
    Hi USERNAME! You've successfully authenticated, but GitHub does not provide shell access.
```

7）移除仓库
```shell
查看当前已关联仓库: 
    git remote -v

假设结果为:
    origin  git@github.com:worker-name/ProjectDemo_V1.0.git (fetch)
    origin  git@github.com:worker-name/ProjectDemo_V1.0.git (push)

输入移除命令: 
    git remote remove origin
```

8）无法推送
```shell
出现如下问题:
! [rejected]        main -> main (non-fast-forward)
error: 无法推送一些引用到 'github.com:xxxxx/xxxxxxxx.git'

# 解决: 本地仓库与远程仓库不一致, 需要重新载入
git pull --rebase origin main
git push --set-upstream origin main
```

9）commit编辑器改vim
```shell
在.git路径下敲入命令: vim config. 如:
[core]
    repositoryformatversion = 0
    filemode = true
    bare = false
    logallrefupdates = true
    editor=vim
[remote "origin"]
    url = git@github.com:worker-name/MyDesign.git
    fetch = +refs/heads/*:refs/remotes/origin/*
[branch "main"]
    remote = origin
    merge = refs/heads/main
```

10）创建并切换分支（比如develop）
```shell
方法1: 
    git branch develop
    git checkout develop

方法2: 
    git checkout -b develop

或:
    # 创建develop分支, 并将远程分支trunk的内容拉取到本地
    git checkout -b develop origin/git@github.com:worker-name/MyDesign.git
```

11）将某分支的修改合并到当前分支，比如要将develop分支的内容合并到默认分支trunk中
```shell
git merge develop           # 必须先将本地分支切换为trunk再执行此命令
```

12）删除某个分支，比如develop
```shell
git branch -d develop       # 如有修改未合并到trunk, 无法删除
git branch -D develop       # 强制删除
```

13）删除文件，提交后报“尚未暂存以备提交的变更”，且github上也没有更新
```shell
解决方法: 
    git add --all
    再按之前的步骤commit和push即可
```

14）拉取文件，报“在合并前提交或贮藏您的修改”，原因是本地的文件比远程分支的更新
```shell
解决方法:
    1) 舍弃本地修改: 
        git reset --hard

    2) 手动备份本地文件: 可将本地文件剪切至其他地方, pull后再考虑是否手动对比合并;

    3) 自动备份本地文件
        # 备份到git栈中
        git stash
        # 拉取文件
        git pull origin xxx
        # 出栈, 更新本地文件
        git stash pop
        # 移除该项(如果未执行pop步骤, 或pop失败, 执行drop后将导致该文件永久丢失)
        git stash drop
```

15）分支
```shell
git一般使用如下几个分支:
    master(生产分支, 主分支, 一般禁止直接提交内容到此处, 而应该是由其他分支合并过来);
    hotfix(补丁分支, 当发现代码bug时, 可创建此分支, 修复bug后将其合并到master或develop);
    release(发布分支, 与hotfix类似, 但主要用于新功能发布, 在新功能测试OK后合并到master或develop);
    develop(开发分支, 包含所有要发布到下一个Release的代码, 即保存已开发好的相对稳定版本, 它的上级一般只有master);
    feature(功能分支, 与release分支类似, 但主要用于新功能开发, 开发完毕后合并到develop)

各分支流程:
    master ---> 创建develop
    master ---> 发现bug ---> 创建hotfix ---> 修复bug ---> 合并: master/develop
    develop ---> 各个版本迭代 ---> 合并: master
    develop ---> 创建release ---> 测试OK ---> 合并: develop & master
    develop ---> 创建feature ---> 各个feature版本迭代 ---> 合并: develop

    master保存绝对稳定的[最终]版本, develop保存相对稳定的[最新]版本, 为保证二者的稳定性, 不允许直接对其修改, 而应是由其他分支合并;
    假如要开发一个新功能, 那么基于develop创建一个feature分支, 后续所有修改都提交到该分支(各个版本, 如1.0, 2.0, ...), 功能开发完毕后合并到develop, 此时develop就是最新版本;
    新功能需要测试, 因为feature已合并到develop, 那么便可基于develop创建一个release分支, 提交测试, 测试OK后, 该新功能成功转正, release分支合并到develop和master, 此时master就是最终版本;
    master分支便可打包发布(创建Tag: git服务器点击右侧"Release", 之后右上方选择"Draft a new release");
    若后续发现bug, 则基于最终版本master创建hotfix分支, 修改完毕后合并到master和develop

操作:
    1) 另外创建一个文件夹:
        mkdir xxx
    2) 切换到此文件夹内:
        cd xxx
    3) 初始化git:
        git init
    4) 关联远程仓库:
        git remote add origin git@github.com:worker-name/ProjectDemo_V1.0.git
    5) 拉取develop分支:
        # 远程代码将被预拉取到本地, 但本地还不会看到相关代码
        git fetch origin develop
    6) 创建并切换到本地分支:
        # 上一步预拉取的代码就可以看到了 
        # (origin/develop不能缺少, 因为本地分支还没有关联develop)
        git checkout -b feature origin/develop
```

16）github.com无法进入
```shell
需修改: /etc/hosts文件
1) 进入ip查询网页: https://websites.ipaddress.com/, 在domain栏输入: github.com;
2) 获取github.com的ip地址, 网页拉至下方, 找到"what is ip address", 点开后得到ip;
3) 在/etc/hosts文件中增加: [ip 地址] github.com;
4) 重复2, 3点步骤, 分别获取以下网址的ip:
    www.github.com
    github.global.ssl.fastly.net
    assets-cdn.github.com
5) 保存/etc/hosts
    例:
    140.82.114.4 github.com
    140.82.114.4 www.github.com
    151.101.193.194 github.global.ssl.fastly.net
    185.199.108.153 assets-cdn.github.com
```

##### 4.10. VMware
```shell
VMware for Linux: 
https://www.vmware.com/cn/products/workstation-pro/workstation-pro-evaluation.html

输入命令:
sudo chmod +x ./VMware-Workstation-Full-16.2.4-20089737.x86_64.bundle
sudo ./VMware-Workstation-Full-16.2.4-20089737.x86_64.bundle

若打开时要求编译模块且出错, 需先卸载VMware, 按如下指令重新操作: 
1> 首先终端切换目录至~/Application, 作为git下载的路径
2> sudo git clone https://github.com/mkubecek/vmware-host-modules.git
3> sudo git config --global --add safe.directory ~/Application/vmware-host-modules
4> cd ~/Application/vmware-host-modules
5> sudo git checkout workstation-16.2.4
6> sudo make
7> sudo make install
8> sudo chmod +x ./VMware-Workstation-Full-16.2.4-20089737.x86_64.bundle
9> sudo ./VMware-Workstation-Full-16.2.4-20089737.x86_64.bundle
10> sudo vmware-modconfig --console --install-all

< 输入密钥 >
(也可以直接跳过第3步, 但如果第5步报错的话, 还是得走第3步的命令, 将vmware-host-modules目录添加进来)
(卸载: sudo vmware-installer -u vmware-workstation)
```

##### 4.11. gdb & JLink联调
```shell
a) Jlink需事先启动JLinkGDBServerCLExe: 
    sudo /opt/SEGGER/JLink/JLinkGDBServerCLExe -device MCIMX6Y2 -JLinkScriptFile ./scripts/jlink/MCIMX6Y2/jlink_init.jlinkscript
    (附jlink_init.jlinkscript文件内容, 仅针对imx6ull:
        void ConfigTargetSettings(void)
        {
            Report("Config JTAG Speed to 4000kHz");
            JTAG_Speed = 4000;
            CORESIGHT_AddAP(0, CORESIGHT_AHB_AP);
            CORESIGHT_AddAP(1, CORESIGHT_APB_AP);
            CORESIGHT_IndexAPBAPToUse = 1;
        }
     )
     (又或者启动JLinkGDBServerExe, 可以看到完整的命令 <if是interface的缩写, 可选择JTAG/SWO/...>:
        -select USB -device MCIMX6Y2 -endian little -if JTAG -speed auto -noir -LocalhostOnly -nologtofile -port 2331 -SWOPort 2332 -TelnetPort 2333)

b) gdb连接jlink调试步骤:
    1) target remote localhost:2331
    2) source ddr_init.script
    3) file xxx.elf
    4) load xxx.elf
    5) b main
    6) continue

c) 查看pc寄存器: p/x $pc
d) 设置pc寄存器的值: set var $pc=0X87800000

e) vscode & jlink & gdb联调:
    1) 重要的是配置launch.json, 文件内容如下(可执行文件为lcd.elf):
    {
        "version": "0.2.0",
        "configurations": [
            {
                "name": "(gdb) 启动",
                "targetArchitecture": "arm",
                "type": "cppdbg",
                "request": "launch",
                "program": "${workspaceFolder}/lcd.elf",
                "args": [],
                "stopAtEntry": false,
                "cwd": "${workspaceFolder}",
                "environment": [],
                "externalConsole": false,
                "MIMode": "gdb",
                "miDebuggerPath": "arm-linux-gnueabihf-gdb",
                // "miDebuggerServerAddress": "localhost:2331",
                "setupCommands": [
                    {
                        "description": "set gdb print style",
                        "text": "-enable-pretty-printing",
                        "ignoreFailures": true
                    },
                    {
                        "description": "set gdb disassembly style",
                        "text": "-gdb-set disassembly-flavor intel",
                        "ignoreFailures": true
                    },
                    {
                        "text": "target remote localhost:2331",
                    },
                    {
                        "text": "source ${workspaceFolder}/ddr_init.script",
                    },
                    {
                        "text": "file ${workspaceFolder}/lcd.elf",
                    },
                    {
                        "text": "load ${workspaceFolder}/lcd.elf",
                    },
                    {
                        "text": "b main",
                    }
                ],

                "launchCompleteCommand": "None"
            }
        ]
    }
    2) 先启动JLinkGDBServerCLExe, 再在vscode中开始运行调试即可
```

##### 4.12. java jdk
```shell
# 创建安装目录
sudo mkdir /usr/local/java/
 
# 下载JDK安装包, 将地址替换成要安装的版本的下载地址
# 或者直接去这个网站下载(清华大学镜像站)
wget https://mirrors.tuna.tsinghua.edu.cn/Adoptium/17/jdk/x64/linux/OpenJDK17U-jdk_x64_linux_hotspot_17.0.6_10.tar.gz

# 解压当前目录下的JDK压缩文件到安装目录, 将下面压缩包名字替换成你下载的
sudo tar -zxvf OpenJDK17U-jdk_x64_linux_hotspot_17.0.6_10.tar.gz -C /usr/local/java/
 
# 进入/usr/local/java/目录
cd /usr/local/java/
 
# 列出目录内的文件夹, 查看jdk名称, 这里是 jdk-17.0.8.1+1
ls
 
# 设置环境变量
sudo vim /etc/profile
# 在末尾添加对应变量, 将下面的jdk-17.0.8.1+1改成你前面查到的JDK文件名
# 移动到末尾
 
export JAVA_HOME=/usr/local/java/jdk-17.0.8.1+1
export JRE_HOME=${JAVA_HOME}/jre
export CLASSPATH=.:${JAVA_HOME}/lib:${JRE_HOME}/lib
export PATH=${JAVA_HOME}/bin:$PATH
 
# 应用修改后的环境变量
source /etc/profile
 
# 软链接程序到环境变量中, 将下面的jdk-17.0.8.1+1改成前面查到的JDK文件名
ln -sf /usr/local/java/jdk-17.0.8.1+1/bin/java /usr/bin/java
 
# 测试是否安装正常, 显示类似于 openjdk version "17.0.6" 2023-01-17 则为正常
java -version
```

##### 4.13. PetaLinux
```shell
1>, 安装依赖库:
    sudo apt-get -y install tofrodos iproute2 gawk gcc g++ git make net-tools \ libncurses5-dev tftpd zlib1g:i386 libssl-dev flex bison libselinux1 gnupg wget \ diffstat chrpath socat xterm autoconf libtool tar unzip texinfo zlib1g-dev \ gcc-multilib build-essential libsdl1.2-dev libglib2.0-dev screen pax gzip automake

2>, 若某些包安装报错, 提示版本不对, 可通过以下方式单独安装该包:
    sudo apt install aptitude
    sudo aptitude install <package>

3>, 安装至/opt/pkg/petalinux/2018.3目录下, 需使用普通用户安装. 为防权限不足, 需将安装目录的权限(所有者和组)临时交给普通用户
    sudo chown -R ubuntu /opt
    sudo chown -R ubuntu /opt/pkg
    sudo chown -R ubuntu /opt/pkg/petalinux
    sudo chown -R ubuntu /opt/pkg/petalinux/2018.3/
    sudo chgrp -R ubuntu /opt
    sudo chgrp -R ubuntu /opt/pkg
    sudo chgrp -R ubuntu /opt/pkg/petalinux
    sudo chgrp -R ubuntu /opt/pkg/petalinux/2018.3/

4>, 还需将ubuntu的sh由dash改成bash:
    sudo dpkg-reconfigure dash

5>, 执行安装
    ./petalinux-v2018.3-final-installer.run /opt/pkg/petalinux/2018.3

6>, 安装时若报错, 提示python版本问题, 可用如下方法解决
    安装python2: sudo apt install python2
    修改"/var/lib/dpkg/status", 在python2描述之前添加一段:
        Package: python
        Status: install ok installed
        Maintainer: Fake Entry <fake@example.com>
        Architecture: all
        Version: 2.7.18-3
        Description: fake package for petalinux
    相当于造假了一个python. 此时再安装就不会报错了

7>, 阅读安装协议, 按回车即可查看, 但不需要看完: 回车打开协议, 直接按'q'键退出, 按'y'键确定. 重复三次, 弹出来的界面选"否"即可

8>, 设置环境变量:
    source /opt/pkg/petalinux/2018.3/settings.sh

9>, 查看是否成功
    终端输入: echo $PETALINUX, 应能显示安装路径/opt/pkg/petalinux/2018.3
```

##### 4.14. Tips
```shell
-------------------------------------------------------------------------------------------------------------
1, 双系统时间不一致

终端输入: timedatectl set-local-rtc 1
查看结果: timedatectl ====> 应显示 RTC in local TZ: yes

-------------------------------------------------------------------------------------------------------------
2, USB权限问题

sudo chown -R [用户名] dev/ttyUSB0, 将权限从root手里夺过来即可

-------------------------------------------------------------------------------------------------------------
3, Windows、虚拟机、开发板三者互ping问题解决

3.1, Windows无法ping接开发板
在控制面板--系统和安全--Windows Defender防火墙--高级设置, 点开可以看到入站规则、出站规则相关的设置界面, 中间有个“Windows Defender防火墙属性”, 点击进入, 可以自定义“受保护的连接”, 取消勾选以太网即可. 也就是允许其他主机通过以太网入站

3.2, 虚拟机无法ping接开发板
将网络适配器改成桥接, 再手动设置ip即可, 如果是USB网卡, 注意此时网卡是连在主机上, 不是虚拟机

3.3, 当虚拟机弄成桥接后, Windows无法ping接虚拟机
在控制面板--更改适配器属性--以太网, 双击进入以太网属性弹窗, 要将“VMware Bridge Protocol”勾选, 且“DNE LightWeight Filter”要取消勾选！

-------------------------------------------------------------------------------------------------------------
4, ubuntu22.04桌面没有回收站

安装gnome-tweak-tool, 在“扩展”程序里面设置即可

-------------------------------------------------------------------------------------------------------------
5, 清理虚拟机空间

假设虚拟机路径为E:\VMware, 则在VMware\bin命令行下, 执行: 
vmware-vdiskmanager.exe -k E:\VMware\Ubuntu20.04\Ubuntu20.04.vmdk

-------------------------------------------------------------------------------------------------------------
6, linux增加字体库方法 (一般是WPS缺少字体)

1>, 拷贝字体库到/usr/share/fonts路径下, 或在fonts路径下新建文件夹xxx进行存放. 需使用sudo权限

2>, 在/usr/share/fonts/xxx路径下依次输入命令, 以生成字体索引信息、更新字体缓存:
    sudo mkfontscale
    sudo mkfontdir
    sudo fc-cache

-------------------------------------------------------------------------------------------------------------
7, 软件字体太小解决方案

主要是电脑分辨率较高导致, 考虑缩放软件界面. 以网易云音乐为例, 打开/usr/share/applications/netease-cloud-music.desktop, 找到Exec=这一行, 修改为:
    Exec=netease-cloud-music --force-device-scale-factor=1.25 %U
放大了1.25倍

-------------------------------------------------------------------------------------------------------------
8, QQ音乐闪退问题解决

打开/usr/share/applications/qqmusic.desktop文件, 修改Exec一栏为: 
Exec=/opt/qqmusic/qqmusic --no-sandbox %U

-------------------------------------------------------------------------------------------------------------
9, 向日葵桌面快捷方式, 右键没有“允许运行”选项

右键属性, 其他访问设为“只读”, 并勾选“允许执行文件”

-------------------------------------------------------------------------------------------------------------
10, 免安装软件如何生成桌面快捷方式? 

1> 假设可执行程序名为program, 软件包为package; 右键设置program的属性, 只读、允许执行文件; 
2> 拷贝软件包至/opt目录下(不拷贝也可以, 此时目录dir为软件所在的路径, 如dir = /opt/package/program, 或dir = /home/ubuntu/Application/package/program); 
3> 编写桌面文本.desktop, 其中: Exec = /opt/package/program 或者 Exec = /home/ubuntu/Application/package/program
(注意: 不能写成Exec = ~/Application/package/program, 该写法无法被识别)
4>复制desktop文件到/usr/share/applications目录下即可

-------------------------------------------------------------------------------------------------------------
11, 官网下载并安装搜狗输入法, 若报错提示未安装fcitx

可尝试安装:  sudo apt install fcitx;
若安装fcitx时提示未安装依赖, 可使用"sudo apt --fix-broken install". 然后重新安装搜狗输入法即可. 
若发现搜狗输入法无法切换成中文, 安装以下依赖库可解决: sudo apt install libqt5qml5 libqt5quick5 libqt5quickwidgets5 qml-module-qtquick2 libgsettings-qt1

-------------------------------------------------------------------------------------------------------------
12, handbrake-gtk找不到软件包

使用软件商店下载即可

-------------------------------------------------------------------------------------------------------------
13, 网易云音乐在ubuntu22.04系统下会运行异常

需修改脚本文件/opt/netease/netease-cloud-music/netease-cloud-music.bash, 参考:
    #!/bin/sh
    # HERE="$(dirname "$(readlink -f "${0}")")"
    HERE=/opt/netease/netease-cloud-music
    export LD_LIBRARY_PATH="${HERE}"/libs
    export QT_PLUGIN_PATH="${HERE}"/plugins 
    export QT_QPA_PLATFORM_PLUGIN_PATH="${HERE}"/plugins/platforms
    cd /lib/x86_64-linux-gnu/
    exec "${HERE}"/netease-cloud-music $@

-------------------------------------------------------------------------------------------------------------
14, Eclipse

1) 编译出错: arm-linux-gnueabihf-gcc: error: rdimon.specs: No such file or directory
    解决: 工程右键, "Properties -> C/C++ Build -> Settings -> GNU Arm Cross C Linker -> Miscellaneous", 在底下"Other linker flags"中删除rdimon.specs和lrdimon即可
2) 删除编辑器中间的竖线: windows -> preferences -> General -> Editors -> Text Editors, 取消勾选"show print margin"
3) debug:
    a) 指定jlink启动脚本: 选择甲壳虫, Debug Configuration, debugger调试栏, 在Other option添加: 
        -JLinkScriptFile /home/ubuntu/Application/SEGGER/jlink_init.jlinkscript
    b) Jlink程序应选择JLinkGDBServerCLExe

-------------------------------------------------------------------------------------------------------------
15, 因意外导致磁盘挂载错误(常见于/home), 导致系统启动时进入"You are in emergency mode"

1) 启动后, 根据提示在shell输入journatrl -xb, 在弹出的消息中不断下拉, 找到错误描述(红色或橙色字体), 错误信息会显示uuid
2) 打开/etc/fstab文件, 根据uuid找到对应行, 假设uuid对应/home, 其挂载于/dev/sda3, 则退出文件后在shell输入: 
    unmount /dev/sda3
    fsck -y /dev/sda3
之后reboot重启即可

-------------------------------------------------------------------------------------------------------------
16, Vivado无法生成比特流: IP模块过期问题, 需要获得可用的license证书

登陆网站进行下载(免费不要钱): http://www.xilinx.com/getlicense
导入证书后, 还需手动Reset Output Product, 然后Generate Output Product ----> 即复位后重新生成顶层文件(但不需要点击Create HDL Warpper)
备注:
使用Block Design设计FPGA时, 会有一个bd文件, 而vivado在编译的时候编译的是.v文件, 因此还需将bd文件转换成可综合的verilog文件
Generate Output Product: 用于生成bd下一层的顶层(里面包含了你调用的所有核)
Create HDL Warpper:      用于生成bd上一层的顶层(让这个bd可综合)
```
