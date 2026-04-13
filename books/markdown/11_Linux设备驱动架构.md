<h1 align="center">第11章 Linux设备驱动架构</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 平台架构](#1-平台架构)
  - [1.1. 文件描述符](#11-文件描述符)
    - [1.1.1. open](#111-open)
    - [1.1.2. 系统调用](#112-系统调用)
    - [1.1.3. vfs\_open](#113-vfs_open)
    - [1.1.4. inode](#114-inode)
    - [1.1.5. file](#115-file)
    - [1.1.6. close](#116-close)
    - [1.1.7. write](#117-write)
    - [1.1.8. read](#118-read)
    - [1.1.9. seek](#119-seek)
    - [1.1.10. mmap](#1110-mmap)
    - [1.1.11. ioctrl](#1111-ioctrl)
  - [1.2. 字符设备驱动](#12-字符设备驱动)
    - [1.2.1. file\_operations](#121-file_operations)
    - [1.2.2. chrdevs与设备号](#122-chrdevs与设备号)
    - [1.2.3. cdev](#123-cdev)
    - [1.2.4. 资源拷贝](#124-资源拷贝)
    - [1.2.5. 驱动模块](#125-驱动模块)
    - [1.2.6. 设备节点](#126-设备节点)
  - [1.3. kobject与kset](#13-kobject与kset)
  - [1.4. 设备树](#14-设备树)
    - [1.4.1. 语法](#141-语法)
    - [1.4.2. dtc](#142-dtc)
    - [1.4.3. device\_node](#143-device_node)
    - [1.4.4. of函数](#144-of函数)
  - [1.5. device与platform总线](#15-device与platform总线)
    - [1.5.1. platform\_device](#151-platform_device)
    - [1.5.2. platform\_driver](#152-platform_driver)
    - [1.5.3. 总线-设备-驱动匹配](#153-总线-设备-驱动匹配)
  - [1.6. devm](#16-devm)
  - [1.7. 内核线程](#17-内核线程)
    - [1.7.1. 工作队列](#171-工作队列)
  - [1.8. 内核调试](#18-内核调试)
- [2. 驱动模块](#2-驱动模块)
  - [2.1. 时钟](#21-时钟)
    - [2.1.1. clk\_hw](#211-clk_hw)
    - [2.1.2. clk](#212-clk)
  - [2.2. 调节器](#22-调节器)
    - [2.2.1. regulator\_config](#221-regulator_config)
    - [2.2.2. regulator\_desc](#222-regulator_desc)
    - [2.2.3. 开关对象：regulator\_dev](#223-开关对象regulator_dev)
    - [2.2.4. 消费对象：regulator](#224-消费对象regulator)
  - [2.3. 电源管理](#23-电源管理)
    - [2.3.1. dev\_pm\_ops](#231-dev_pm_ops)
    - [2.3.2. dev\_pm\_info](#232-dev_pm_info)
  - [2.4. gpio](#24-gpio)
    - [2.4.1. pinctrl](#241-pinctrl)
    - [2.4.2. gpio\_chip](#242-gpio_chip)
    - [2.4.3. gpio\_desc](#243-gpio_desc)
  - [2.5. 中断](#25-中断)
    - [2.5.1. 虚拟中断号](#251-虚拟中断号)
    - [2.5.2. request\_irq](#252-request_irq)
    - [2.5.3. 软中断](#253-软中断)
    - [2.5.4. tasklet](#254-tasklet)
  - [2.6. pwm](#26-pwm)
    - [2.6.1. pwm\_device](#261-pwm_device)
    - [2.6.2. pwm\_chip](#262-pwm_chip)
  - [2.7. 输入设备](#27-输入设备)
    - [2.7.1. input\_value](#271-input_value)
    - [2.7.2. input\_dev](#272-input_dev)
    - [2.7.3. 事件报告](#273-事件报告)
    - [2.7.4. input\_handler](#274-input_handler)
    - [2.7.5. input\_event](#275-input_event)
  - [2.8. spi](#28-spi)
    - [2.8.1. spi\_master](#281-spi_master)
    - [2.8.2. spi\_message](#282-spi_message)
    - [2.8.3. spi\_device](#283-spi_device)
    - [2.8.4. spi总线](#284-spi总线)
    - [2.8.5. spi\_driver](#285-spi_driver)
  - [2.9. i2c](#29-i2c)
    - [2.9.1. i2c\_adapter](#291-i2c_adapter)
    - [2.9.2. i2c\_client](#292-i2c_client)
    - [2.9.3. i2c总线](#293-i2c总线)
    - [2.9.4. i2c\_driver](#294-i2c_driver)
  - [2.10. uart](#210-uart)
    - [2.10.1. tty\_driver](#2101-tty_driver)
    - [2.10.2. uart\_port](#2102-uart_port)
  - [2.11. dma](#211-dma)
  - [2.12. framebuffer](#212-framebuffer)
    - [2.12.1. 屏幕参数](#2121-屏幕参数)
    - [2.12.2. fb\_info](#2122-fb_info)
  - [2.13. 混杂设备](#213-混杂设备)

-----------------------------------------------------------------------------
### 1. 平台架构
#### 1.1. 文件描述符
在上一章节《Linux内核机制》中，我们看过了不少示例，其中就出现过文件描述符，它常用的变量名叫做“fd”，英文全称为file descriptor。
比如在“异步通知”这一节，就出现过这么一个示例：
```c
/* 定义一个文件描述符 */
int fd = 0;

/* 信号处理函数 */
void template_signal_func(int signum)
{
    int ret;
    char buffer[32];

    if (fd <= 0)
        return;

    /* 根据fd找到file结构体, 并调用结构体中的read成员函数 */
    ret = read(fd, buffer, sizeof(buffer));
    if (ret)
        printf("read data success ! data is: %s\n", buffer);
    else
        printf("read data failed!\n");
}

int main(int argc, char **argv)
{
    int fd;
    int flags;

    /* 打开一个设备文件 */
    /* 创建一个file结构体, 保存到全局file数组, 并返回它的数组下标作为文件描述符 */
    fd = open("/dev/template", O_RDWR | O_NONBLOCK);
    if (fd < 0)
        return -1;

    /* 根据文件描述符找到file结构体, 传递进程描述符给驱动 */
    fcntl(fd, F_SETOWN, getpid());
    /* 根据文件描述符找到file结构体, 并令file->f_flags |= FASYNC */
    flags = fcntl(fd, F_GETFL);
    fcntl(fd, F_SETFL, flags | FASYNC);

    /* 关联信号回调函数 */
    signal(SIGIO, template_signal_func);

    for (;;) {
        ...
    }

    /* 关闭文件描述符, 本质是销毁对应的file结构体 */
    close(fd);
    return 0;
}
```

所以，我们一般用open函数来得到一个fd，并用close函数来释放它；当设备文件被“open”之后，fd就代表了这个设备文件，此后通过操作fd，便相当于操作设备文件。从示例中也知道，fd本质是一个整型变量，只是一个数字，open函数需要做的，就是将fd与设备文件关联到一起。
下面便逐一分析open、close的调用过程。

##### 1.1.1. open
    （敬请期待）

##### 1.1.2. 系统调用
    （敬请期待）

##### 1.1.3. vfs_open
    （敬请期待）

##### 1.1.4. inode
    （敬请期待）

##### 1.1.5. file
    （敬请期待）

##### 1.1.6. close
    （敬请期待）

##### 1.1.7. write
    （敬请期待）

##### 1.1.8. read
    （敬请期待）

##### 1.1.9. seek
    （敬请期待）

##### 1.1.10. mmap
write和read函数位于用户空间，需要经过系统调用，以及层层嵌套，才能访问到内核空间的驱动程序，如果一个设备文件需要频繁读写，效率自然跟不上；况且，每次读写都需要调用write/read，在用户空间和内核空间之间反复切换，也会给系统带来极大开销。
mmap是一种直接访问内存的方式，直接将内核空间暴露给用户空间，CPU可以直接操作内核空间的内存，而不需要再进行系统调用。比较典型的如显示屏、摄像头等。
应用程序可使用如下接口：
```c
/*!
 * @param addr: 映射到的地址, 可指定, 或为NULL; 为NULL时由Linux自动分配
 * @param lenth: 映射的大小
 * @param prot: 通常为 PROT_READ | PROT_WRITE
 *              PROT_EXEC:   Pages may be executed.
 *              PROT_READ:   Pages may be read.
 *              PROT_WRITE:  Pages may be written.
 *              PROT_NONE:   Pages may not be accessed.
 * @param flags: MAP_SHARED, MAP_SHARED_VALIDATE, MAP_PRIVATE
 * @param fd: 文件描述符
 * @param offset: 文件偏移量, 一般为0
 */
void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
int munmap(void *addr, size_t length);
```

mmap对应内核空间中file_operations结构体的mmap函数成员，原型为：
```c
int (*mmap) (struct file *, struct vm_area_struct *);
```

作用是建立虚拟地址到物理地址的页表。开发者在实现mmap时，可在其中调用以下函数一次性建立所有页表: 
```c
/*!
 * @param vma: 虚拟内存区域指针
 * @param addr: 虚拟地址的起始值
 * @param pfn: 要映射的物理地址所在的物理页帧号, 
 *          可将物理地址 >> PAGE_SHIFT(PAGE_SHIFT = 12, 即4096, 大小为4K)得到
 * @param size: 要映射的区域大小, 比如为一页(PAGE_SIZE, 一般为4096, 即4K)
 * @param prot: vma的保护属性
 */
int remap_pfn_range(struct vm_area_struct *vma, unsigned long addr, 
                unsigned long pfn, unsigned long size, pgprot_t prot)
```

mmap用法可参考“drivers/video/fbdev/msxfb.c”，这是一个imx6ull的framebuffer驱动程序，对应函数为mxsfb_mmap；这里仿照它写个模板：
```c
static char buffer[1024] = {0};

static int template_mmap(struct file *file, struct vm_area_struct *vma)
{
    unsigned long buffer_phy = virt_to_phys(buffer);
    size_t buffer_len = sizeof(buffer);
    
    buffer_len = buffer_len < (vma->end - vma->start)   
                        buffer_len : (vma->end - vma->start);
    
    /* 假设不允许超过1页大小， PAGE_SIZE = 4096 (4K) */
    if (buffer_len > PAGE_SIZE)
        return -EINVAL;
    
    /* 
     * 定义详见 <arch/arm/include/asm/pgtable.h>, 
     * #define pgprot_writecombine(prot)    \
     *              (((prot) & (~L_PTE_MT_MASK)) | L_PTE_MT_BUFFERABLE)
     * #define L_PTE_MT_BUFFERABLE          (_AT(pteval_t, 0x01) << 2)
     * L_PTE_MT_BUFFERABLE ===> 无cache, 但使用buffer. ===>
     *      即: CPU ---> cache ---> buffer ---> RAM
     */
    vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);

    /* PAGE_SHIFT = 12, buffer_phy >> 12, 即除以4K, 得到物理页序号(第几页) */
    if (remap_pfn_range(vma, vma->vm_start, 
                buffer_phy >> PAGE_SHIFT, buffer_len, vma->vm_page_prot)) {
        dev_dbg(file->device, "mmap remap_pfn_range failed\n");
        return -ENOBUFS;
    }

    return 0;
}
```

其实就是先将buffer的地址（虚拟地址）转为物理地址，再将物理地址通过remap_pfn_range转为页表（也就是又映射了一遍虚拟地址）。
其中vm_area_struct结构体定义如下：
```c
/* "include/linux/mm_types.h" */

struct vm_area_struct {
    /* The first cache line has the info for VMA tree walking. */

    /* Our start address within vm_mm. */
    unsigned long vm_start;
    /* The first byte after our end address within vm_mm. */
    unsigned long vm_end;

    /* linked list of VM areas per task, sorted by address */
    struct vm_area_struct *vm_next, *vm_prev;
    /* Flags, see mm.h. */
    unsigned long vm_flags;

    ...
}
```

在《Linux内核机制》的“内存管理”一章中，我们已见过vm_area_struct，一个vm_area_struct表示一块虚拟内存，vm_start成员即本块虚拟内存的起始地址。vm_area_struct其实也是mm_struct结构体的成员（指针，链表），而后者又是task_struct结构体的成员（成员名为mm），即每一个进程都有一个vm_area_struct结构体链表，链表中的每一个节点表示一块虚拟内存，由vm_next和vm_prev连接链表的各个节点。mm_struct还包含一个pgd_t *pgd成员，指向一个页目录表，也是当前进程的内存页表起始地址。
L_PTE_MT_BUFFERABLE是一种不使用cache的配置方式，实际上，处理器和内存之间隔着一块cache，由于cache速度远比内存快，适合用于与处理器的快速交互。对于某段时间内经常使用的变量，以及该变量附近的变量，可以直接从cache中加载。处理器传递到内存的数据，也会预存到cache。对于处理器 ---> 寄存器的情况，如果数据停留在cache，将导致寄存器未能及时收到数据，引起硬件响应不灵敏。
对于读操作，即RAM ---> cache ---> CPU，可以提高读的速度；对于写操作，考虑到前文所述，有两种方式：
- 1）Write through：CPU ---> cache ---> RAM，全程高速，CPU数据写到cache， cache立即写给内存，由于每次都需要访问内存，故实际上效率并不高；
- 2）Write back：CPU ---> cache ---> buffer ---> RAM，CPU数据写到cache，cache写给写缓冲器，再由写缓冲器低速写给内存。一般只有在cache将被新数据覆盖的时候，才会将当前数据写入到内存进行保存；由于CPU不需要一直访问内存，故而相对高效。不过也有缺点，因为数据往往只是保存在缓存中，并没有及时写入到内存和硬盘，如果有人调皮突然重启了CPU，数据就玩完了。所以需要借助其他的技术，比如NVRAM，以保证掉电后cache或buffer的数据仍能保留。

cache选择:
- 1）CPU ---> Register，硬件应及时响应，不应使用cache；
- 2）CPU ---> Framebuffer，显示器应实时更新，不应使用cache；
- 3）CPU ---> DMA，数据应及时传递给硬件，不应使用cache；
- 4）普通变量访问，可以使用cache。

##### 1.1.11. ioctrl
应用程序除了使用write/read之外，有时候也想获得驱动程序的一些特定信息，比如想获得一头大象的年龄，又想获得大象的身高，单纯依靠read函数并不能有效区分数据的类型；故而引入了ioctl。
ioctl本质就是一个switch...case，应用程序需要传入“命令”作为函数参数，以供驱动程序识别。比如可以这样写：
```c
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

#define CMD_GET_AGE                 _IOR('a', 0, unsigend int)
#define CMD_GET_HEIGHT              _IOR('h', 0, unsigend int)

int main(unsigned int argc, char **argv)
{
    int fd;
    int ret;
    unsigned int age, height;

    fd = open("/dev/elephant", O_RDWR | O_NONBLOCK);
    if (fd < 0)
        goto out;

    ret = ioctl(fd, CMD_GET_AGE, &age);
    if (ret < 0) {
        close(fd);
        goto out;
    }

    ret = ioctl(fd, CMD_GET_HEIGHT, &height);
    if (ret < 0) {
        close(fd);
        goto out;
    }

    printf("Age and height of the elephant are: %d, %d\n", age, height);

    close(fd);
    return 0;

out:
    return -1;
}
```

CMD_GET_AGE和CMD_GET_HEIGHT其实应该在驱动程序定义，因为驱动程序本身就要依靠它们来选择执行分支，应用程序不过是使用罢了。ioctl最终在驱动程序的函数原型为：
```c
long (*unlocked_ioctl) (struct file *filp, unsigned int cmd, unsigned long args);
long (*compat_ioctl) (struct file *filp, unsigned int cmd, unsigned long args);
```

32位程序运行在32位内核，或64位程序运行在64位内核，均使用unlocked_ioctl；32位程序运行在64位内核，将调用compat_ioctl。两个函数均作为file_operations结构体的成员函数指针，如同上文所述的open/close/read/write/mmap等，由file结构体去调用。cmd参数即类似CMD_GET_AGE和CMD_GET_HEIGHT，args为将要读写的参数，一般传入变量的地址，以便数据的传递。
关于ioctl的cmd参数, 一般需按如下格式：
```c
// (include/uapi/asm-generic/ioctl.h)
#define _IOC_NONE                   0U
#define _IOC_WRITE                  1U
#define _IOC_READ                   2U

/*!
 * 32位cmd:
 * bit[31:30]: _IOC_DIRBITS(2bits), direction, 
 *          可以为: _IOC_NONE, _IOC_WRITE, _IOC_READ, _IOC_READ | _IOC_WRITE
 * bit[29:16]: _IOC_SIZEBITS(14bits), size, 比如sizeof(unsigned int)
 * bit[15:8]:  _IOC_TYPEBITS(8bits), type, 一般填入某个魔数, 0 ~ 255
 * bit[7:0]:   _IOC_NRBITS(8bits), nr, 命令编号, 0 ~ 255
 */
#define _IOC_NRSHIFT                0
#define _IOC_TYPESHIFT              (_IOC_NRSHIFT+_IOC_NRBITS)
#define _IOC_SIZESHIFT              (_IOC_TYPESHIFT+_IOC_TYPEBITS)
#define _IOC_DIRSHIFT               (_IOC_SIZESHIFT+_IOC_SIZEBITS)

/* cmd最终为: */
#define _IOC(dir, type, nr, size) \
    (((dir)  << _IOC_DIRSHIFT) | \
     ((type) << _IOC_TYPESHIFT) | \
     ((nr)   << _IOC_NRSHIFT) | \
     ((size) << _IOC_SIZESHIFT))
     
#define _IOC_TYPECHECK(t)           sizeof(t)

/* 比如可读可写: */
#define _IOWR(type, nr, size)   \
        _IOC(_IOC_READ | _IOC_WRITE, (type), (nr), (_IOC_TYPECHECK(size)))

/* 类似的还有_IO, _IOW, _IOR; 比如可以这样用: */
_IOWR('x', 0, unsigned int)
_IO('x', 0, unsigned int)

/* 还有一种反向获取某个位域的方法 (nr: cmd): */
#define _IOC_DIR(nr)                (((nr) >> _IOC_DIRSHIFT) & _IOC_DIRMASK)

/* 类似的还有_IOC_TYPE, _IOC_NR, _IOC_SIZE, IOC_IN, IOC_OUT, IOC_INOUT */
```

有关file_operations结构体，请看下一章节。

-----------------------------------------------------------------------------
#### 1.2. 字符设备驱动
##### 1.2.1. file_operations
上一节已阐述了应用程序如何通过文件描述符构建并传递file结构体，最终调用到驱动程序定义的open/close/write/read等函数，即，驱动程序只需定义并初始化自己的函数接口，让应用程序调用到即可。根据设备驱动的种类不同，字符设备、块设备、网络设备都有自己的一套接口方式，如下。
字符设备采用的是file_operations结构体，其中包含open、write、read、poll、ioctl、release（close）等函数成员：
```c
struct file_operations
{
    /* THIS_MODULE */
    struct  module *owner;

    ssize_t (*read) (struct file *, char __user *, size_t, loff_t *);
    ssize_t (*write) (struct file *, const char __user *, size_t, loff_t *);

    /* POLL机制 */
    unsigned int (*poll) (struct file *, struct poll_table_struct *);

    /* 32位处理器 */
    long    (*unlocked_ioctl) (struct file *, unsigned int, unsigned long);
    /* 64位处理器 */
    long    (*compat_ioctl) (struct file *, unsigned int, unsigned long);

    /* 内存映射 */
    int     (*mmap) (struct file *, struct vm_area_struct *);

    int     (*open) (struct inode *, struct file *);
    int     (*release) (struct inode *, struct file *);

    /* 异步通知 */
    int     (*fasync) (int, struct file *, int);
};
```

对于file_operations的open成员，它具有两个参数，inode和file。在Linux中，设备驱动会在/dev路径下生成一个节点，比如显示屏，便对应/dev/fb0节点。inode结构体记录了该节点的属性，包括设备号、设备的私有资源等；当应用层调用open函数打开一个设备节点后，根据传入的设备路径（设备节点名称，如“/dev/fb0”），找到其对应的inode结构体；在inode结构体有一个cdev结构体指针，保存着file_operations结构体的地址（ops）；再之后创建一个file结构体，将cdev->ops指针保存的地址复制给file结构体的f_ops成员。file结构体会被注册到全局file数组，并返回数组的下标，也就是被称为文件描述符的fd值，此后根据fd的数值，便能从全局file数组中找到对应的file结构体，取出它的f_ops成员，便能访问file_operations结构体。这些上一节已做过详细分析，不再赘述。
块设备使用block_device_operations结构体作为函数接口，但同样具有open和release函数成员。
```c
struct block_device_operations
{
    int   (*open) (struct block_device *, fmode_t);
    void  (*release) (struct gendisk *, fmode_t);
    int   (*ioctl) (struct block_device *, fmode_t, unsigned, unsigned long);
    int   (*compat_ioctl) (struct block_device *, fmode_t, unsigned, unsigned long);
    /* 获得驱动器信息 */
    int   (*getgeo) (struct block_device *, struct hd_geometry*);

    /* THIS_MODULE */
    struct  module *owner;
};
```

网络设备使用的是net_device_ops。
```c
struct net_device_ops
{
    /* ifconfig eth up时被调用 */
    int         (*ndo_open) (struct net_device *dev);
    /* ifconfig eth down时被调用 */
    int         (*ndo_stop) (struct net_device *dev);
    /* 数据发送时, 作为协议接口层dev_queue_xmit的子函数被自动调用 */
    netdev_tx_t (*ndo_start_xmit) (struct sk_buff *skb, struct net_device *dev);
    /* 物理地址设置, hwaddr */
    int         (*ndo_set_mac_address) (struct net_device *dev, void *addr);
    /* 发送超时函数 */
    void        (*ndo_tx_timeout) (struct net_device *dev);
};
```

块设备一般随着读写内存、flash等存储设备时自动调用open和close，而网络设备可通过ifconfig ethx up/down自动调用ndo_open和ndo_stop，并不需要创建file结构体返回fd。不过，块设备和字符设备都需要占有一个设备号，而网络设备不体现在/dev路径下，也不占有设备号，或者说，网络设备不是一个“文件”。开发者仍可以通过ifconfig来查看已注册的网络设备，而且，打开网络设备后也会返回一个fd，只是，字符设备文件返回的fd叫文件描述符，而网络设备返回的叫套接字（socket）。

##### 1.2.2. chrdevs与设备号
chrdevs是一个全局数组，大小为CHRDEV_MAJOR_HASH_SIZE（255），其定义在（fs/char_dev.c）：
```c
#define CHRDEV_MAJOR_HASH_SIZE          255

static struct char_device_struct {
    struct char_device_struct *next;
    unsigned int major;
    unsigned int baseminor;
    int minorct;
    char name[64];
    struct cdev *cdev;
} *chrdevs[CHRDEV_MAJOR_HASH_SIZE];
```

看CHRDEV_MAJOR_HASH_SIZE这个名字，如果简单翻译成中文，就是“字符设备_主_哈希_大小”，光是“哈希”这个词，便可以想到，chrdevs其实就是一个哈希散列表。一方面，chrdevs可以存储最大255个char_device_struct结构体地址，而每个char_device_struct又可以通过next成员连接多个不同的char_device_struct；如果说chrdevs是一棵树干，那255个char_device_struct就是树枝，每个树枝的next成员就是树枝上的各个分叉，组成一个所谓的哈希散列表。
chrdevs数组的各个下标，我们可以称它为“major”，也就是“主设备号”，一个chrdevs就有255个主设备号（0~254）；每个主设备号对应一组char_device_struct。同一组内的各个char_device_struct通过next成员连接，它们的major成员相同，就是这个主设备号的值，而baseminor成员被称为“起始次设备号”，minorct成员表示“次设备号的范围”。如果一个char_device_struct的baseminor是10，minorct是3，则表示它占据了次设备号10，11，12，一共3个号码。
一般我们将主设备号和次设备号合并，统称为“设备号”，合成的规则是这样的：
```c
/* "include/linux/kdev_t.h" */

#define MKDEV(major, minor) \
        (unsigned int)(((major) << (20)) | ((minor) & ((1 << 20) - 1)))
```

如果我们定义设备号是一个32位的整型变量，那么最高12位表示主设备号，低20位表示次设备号，每个字符设备的设备号均不同。就好像一个人的身份证号码，可以代表一个设备驱动的唯一性。
也可以从设备号反推出主设备号和次设备号：
```c
/* "include/linux/kdev_t.h" */

#define MINORBITS   20
#define MINORMASK   ((1U << MINORBITS) - 1)

#define MAJOR(dev)  ((unsigned int) ((dev) >> MINORBITS))
#define MINOR(dev)  ((unsigned int) ((dev) & MINORMASK))
```

这样看来，主设备号和之前应用程序的fd竟有异曲同工之妙，相当于我们可以创建一个char_device_struct结构体，然后填充到chrdevs全局数组的某个位置，将其数组下标作为主设备号，反过来保存到char_device_struct的major成员，然后返回给驱动程序。以后根据主设备号，就能从全局数组中拿到char_device_struct，也就拿到了该驱动的资源（驱动资源保存在char_device_struct的cdev指针中，下一节将展开分析）。
次设备号则与主设备号不同，它并不表示数组的什么下标，只是作为char_device_struct的一个附加id；因为char_device_struct哈希散列表的原因，即使通过主设备号拿到char_device_struct的地址，得到的也将是“一组”char_device_struct的第一个，而非最终想要的——此时就需要次设备号作为附加判断条件，从该组链表中遍历，若该次设备号在某个char_device_struct的baseminor ~ （baseminor + minorct）之间，说明该char_device_struct即最终结果。
我们可以从创建一个字符设备开始，来进一步理解上述过程。创建字符设备，其实就是从chrdevs数组中找到一个空闲的位置，将它的下标作为主设备号返回，然后创建一个char_device_struct结构体存到那个位置去；又或者，指定字符设备使用某个主设备号，然后创建一个char_device_struct结构体，根据起始次设备号的大小插入到那个位置的链表中去。注销则是它的反操作，一般如果chrdevs[major]中还有其他的链表项，注销只需删掉自己在链表中的位置就好了；如果就只有自己一个链表项，还需额外令chrdevs[major] = NULL。
目前注册/注销字符设备有两种方式，旧方式简单粗暴，直接占据一整个chrdevs[major]，链表项只有它一个，其他字符设备都无法再插入进来；新方式则采用哈希散列表，如上所述。
注册/注销字符设备（旧方式）：
```c
/* "include/linux/fs.h" */

/* 注册 */
static inline int register_chrdev(unsigned int major, 
                    const char *name, const struct file_operations *fops);

/* 注销 */
static inline void unregister_chrdev(unsigned int major, const char *name);
```

注册/注销字符设备（新方式）：
```c
/* "fs/char_dev.c" */  

/* 注册: 自动分配设备号 */
int alloc_chrdev_region(dev_t *dev, unsigned baseminor, 
                                    unsigned count, const char *name);
/* 注册: 指定设备号 */
int register_chrdev_region(dev_t from, unsigned count, const char *name);

/* 注销 */
void unregister_chrdev_region(dev_t, unsigned);
```

##### 1.2.3. cdev
字符设备需要cdev结构体来描述（include/linux/cdev.h）：
```c
struct cdev {
    struct kobject kobj;
    struct module *owner;                       /* THIS_MODULE */
    const struct file_operations *ops;          /* 字符设备操作函数 */
    struct list_head list;                      /* cdev组成链表 */
    dev_t dev;                                  /* 设备号 */
    unsigned int count;                         /* 次设备号的数量 */
};

/* 以下函数顾名思义 */
void cdev_init(struct cdev *cdev, const struct file_operations *fops);
struct cdev *cdev_alloc(void);
void cdev_put(struct cdev *p);

/* 
 * 内核中有一个全局数组cdev_map->probes[], 以散列表形式管理; 
 * cdev_add将创建一个新的probe结构体, 插入到散列表中 
 */
int cdev_add(struct cdev *p, dev_t dev, unsigned count);
void cdev_del(struct cdev *p);
```

可见，file_operations结构体指针其实是cdev结构体的一个成员，前者定义之后，需要将其地址传递给后者，此后只需操作cdev，便能操作file_operations。
需要注意的是，虽然主设备号由chrdevs全局数组提供，但cdev也单独构建了一个全局数组cdev_map->probes[]，原理与chrdevs十分相似（待补充）。

##### 1.2.4. 资源拷贝
用户空间要读写内核空间的数据，需要借助write/read函数，以实现资源的拷贝。一般我们可以通过memcpy来复制数据，只要知道源地址和目的地址、长度就可以了。比如这样写：
```c
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/err.h>
#include <linux/uaccess.h>

static char *buffer = NULL;

static ssize_t template_write(struct file *filp, 
                    const char __user *user, size_t size, loff_t *offset)
{
    if (buffer)
        kfree(buffer);

    buffer = kmalloc(sizeof(*buffer) * size, GFP_KERNEL);
    if (IS_ERR_OR_NULL(buffer)) {
        buffer = NULL;
        return -ENOMEM;
    }

    memcpy(buffer, user, size);
    return size;
}
```

看起来的确可行，但却有一定危险性，系统并没有确认用户空间的资源地址user是不是合法的，包括：
- 1）user地址是否有效，非NULL，且没有超出内存容量；
- 2）user地址是否属于用户空间，而不是内核空间。

第一点完全可以像处理buffer一样解决，第二点则需要宏access_ok实现。access_ok本质是调用宏__range_ok，功能是判断地址是否位于进程的用户空间，即查询地址的限定范围。在《Linux内核机制》的“进程管理”中，我们知道进程空间大小为4G，而用户空间占用3G，剩下的1G作为内核空间，若我们检查到地址的处于0 ~ （0xC0000000 - 1）这个范围，便表示其确实是用户空间的一份子。
在“include/linux/uaccess.h”文件中可以看到__range_ok的定义：
```c
/*!
 * __chk_user_ptr: 检查addr是否为0;
 * %0: flag = current_thread_info()->addr_limit;
 * %1: rocksum
 * %2: addr
 * %3: size
 * %4: current_thread_info()->addr_limit, 已初始化存到%0寄存器
 * cc: 发生进位(包括溢出)时, cc标志置1
 * 
 * 1) adds: rocksum = addr + size, 若结果超出0xffffffff, cc = 1;
 * 2) sbcccs: 带cc后缀, 仅当cc = 0时执行:
 *          如上一个步骤cc = 1, 退出内联汇编, 返回flags = addr_limit;
 *          rocksum = (addr + size) - current_thread_info()->addr_limit;
 *          若rocksum > 0, cc = 1; 否则cc = 0;
 * 3) movcc: 带cc后缀, 仅当cc = 0时执行:
 *          如上一个步骤cc = 1, 退出内联汇编, 返回flags = addr_limit;
 *          置flags = 0, 返回flags
 * 
 * 故:
 *  flags == 0情况: addr + size < addr_limit, 即处于当前进程用户空间内;
 *  flags != 0情况: addr + size > addr_limit或根本不在本进程内
 */
#define __range_ok(addr, size) ({ \
    unsigned long flag, roksum; \
    __chk_user_ptr(addr); \
    __asm__("adds %1, %2, %3; sbcccs %1, %1, %0; movcc %0, #0" \
        : "=&r" (flag), "=&r" (roksum) \
        : "r" (addr), "Ir" (size), "0" (current_thread_info()->addr_limit) \
        : "cc"); \
    flag; })

/* __range_ok返回0, 说明地址合法 */
#define access_ok(type, addr, size)    (__range_ok(addr, size) == 0)
```

addr_limit在“进程管理”中有提及，对于内核线程，它的范围是0 ~ 0xffffffff，而用户线程的范围是0 ~ 0xbfffffff，故内核线程的资源拷贝是自由的，因为大家都同属于内核，内核线程拷贝内核空间的资源，理所应当；而用户线程则禁止user的地址是0xc0000000 ~ 0xffffffff中的任一个，以防止用户偷窥内核的隐私，更严禁擅改内核的数据（黑客行为）！
所以之前的例程可以改一改，这样写：
```c
static ssize_t template_write(struct file *filp, 
                    const char __user *user, size_t size, loff_t *offset)
{
    ...

    if (access_ok(VERIFY_WRITE, user, size)) {
        kfree(buffer);
        buffer = NULL;

        return -EINVAL;
    }
    
    memcpy(buffer, user, size);
    return size;
}
```

每次都写一个access_ok的判断似乎有点繁琐，那么内核也提供了一组接口，将这个判断封装了进去，如下：
```c
/* "arch/arm/include/asm/uaccess.h" */

/* 从用户空间拷贝: 将用户空间的资源拷贝到内核空间 */
static inline unsigned long __must_check 
        copy_from_user(void *to, const void __user *from, unsigned long n)
{
    if (access_ok(VERIFY_READ, from, n)) {
        /* 数据拷贝 (来自: arch/arm/lib/copy_from_user.S), 相当于memcpy */
        n = __copy_from_user(to, from, n);
    }
    else
        memset(to, 0, n);
    return n;
}

/* 拷贝到用户空间: 将内核空间的资源拷贝到用户空间 */
static inline unsigned long __must_check 
        copy_to_user(void __user *to, const void *from, unsigned long n)
{
    if (access_ok(VERIFY_WRITE, to, n)) {
        /* 数据拷贝 (来自: arch/arm/lib/copy_from_user.S), 相当于memcpy */
        n = __copy_to_user(to, from, n);
    }
    return n;
}
```

后面涉及用户空间与内核空间的资源拷贝时，便可以使用copy_from_user、copy_to_user这两个函数；但需要注意的是，__range_ok需要取用current_thread_info函数，其本质是通过栈指针获取当前的线程控制块thread_info，也就是说，栈指针必须是某个线程的栈指针，如果在中断中调用它们，栈指针将是irq_sp，无法得到正确的thread_info。请在进程上下文中使用copy_from_user/copy_to_user。
这样前面的例程又可以改一改，顺便可以提供一个read的模板：
```c
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/err.h>
#include <linux/uaccess.h>

#define BUFFER_LEN          (128)

static char buffer[BUFFER_LEN];

static ssize_t template_write(struct file *filp, 
                    const char __user *user, size_t size, loff_t *offset)
{
    size_t lenth = size < BUFFER_LEN   size : BUFFER_LEN;

    if (!user || !lenth)
        return -EINVAL;

    memset(buffer, 0, BUFFER_LEN);
    return copy_from_user(buffer, user, lenth);
}

static ssize_t template_read(struct file *filp, 
                    const char __user *user, size_t size, loff_t *offset)
{
    size_t lenth = size < BUFFER_LEN   size : BUFFER_LEN;

    if (!user || !lenth)
        return -EINVAL;

    return copy_to_user(user, buffer, lenth);
}
```

##### 1.2.5. 驱动模块
```shell
# 加载驱动模块
# 方法1
insmod xxx.ko
# 方法2(可以解决模块之间的依赖关系)
modprobe xxx.ko

# 卸载驱动模块
# 方法1
rmmod xxx.ko
# 方法2
modprobe -r xxx.ko

# 查看系统中存在的模块
lsmod
# 查看系统中所有设备
cat /proc/devices
# 查看已加载的驱动模块xxx.ko的主设备号
ls /dev/xxx -l
```

##### 1.2.6. 设备节点
```shell
# 有时候我们可以手动创建设备节点，自己定义主次设备号
# (但一般不推荐这样做，建议在代码中利用register_chrdev实现自动创建)
#
# c: 字符设备，233: 主设备号，0: 次设备号
mknod /dev/xxx c 233 0
```

到这里让我们总结一下字符设备驱动的执行流程：
```
1) 模块加载: insmod xxx.ko或modprobe xxx.ko, 产生一个设备文件/dev/xxx, 并有唯一的inode结构体(包含其主次设备号)与之对应;
2) 应用层调用open函数, 发生系统调用 ---> 软中断触发 ---> 用户态转换为内核态;
3) 内核函数sys_open将被调用, 创建一个file结构体, 插入到fd数组中; 并根据文件地址"/dev/xxx"获取对应的inode结构体, 判断出设备的类型;

以字符设备为例: 
4) 假设设备类型为字符设备, 则调用inode结构体中的chrdev_open函数(字符设备、块设备、网络设备均对应一个自己的open和close函数);
5) 在chrdev_open函数中, 根据主次设备号, 查找chrdev_map数组中对应设备驱动结构体(比如字符设备为cdev);
6) 将cdev结构体交给inode, 并取出cdev结构体中的file_operations结构体, 将file_operations传给file结构体;
7) 调用file_operations中的open函数, 完成驱动程序的初始化;
8) 将file结构体在fd数组中的索引下标返回给用户空间, 作为设备驱动文件的设备描述符fd;
9) 读写或操作设备文件: 根据设备描述符找到fd数组中的file结构体, 并取出其中的file_operations结构体, 执行write/read/ioctl...函数;
10) 模块卸载: rmmod xxx.ko或modprobe -r xxx.ko, 根据fd找到file结构体, 根据其中的file_operations结构体执行release函数;
11) 将inode结构体指向cdev的地址改回空指针, 从fd数组中分离file结构体, 并将其销毁.
```

-----------------------------------------------------------------------------
#### 1.3. kobject与kset
1个kobject表示1个目录，在<linux/kobject.h>中包含如下定义：
```c
struct kobject {
    /* kobject名称, 也即目录名 */
    const char          *name;
    /* kobject链表, 往往可以表示同级目录 */
    struct list_head    entry;
    /* 父kobject, 表示上一级目录 */
    struct kobject      *parent;
    /* kobject类, 表示同一类(ktype相同)的kobject集合, 或者称为同类目录 */
    struct kset         *kset;
    /* kboject类型, 同类的kobject会被归到同一个kset下 */
    struct kobj_type    *ktype;
    struct kernfs_node  *sd;
    /* kobject的引用计数 */
    struct kref         kref;

    unsigned int state_initialized:1;
    unsigned int state_in_sysfs:1;
    unsigned int state_add_uevent_sent:1;
    unsigned int state_remove_uevent_sent:1;
    unsigned int uevent_suppress:1;
};
```

1个kset表示多个kobject的集合：
```c
struct kset {
    /* kobject链表头, ktype相同的kobject将插入到此链表头之后, 形成下级目录 */
    struct list_head list;
    spinlock_t list_lock;
    /* kset本质也是一个kobject, 也是一个目录 */
    struct kobject kobj;
    /* 事件上报, 如热插拔设备, 动态加载模型 */
    const struct kset_uevent_ops *uevent_ops;
};
```

可通过以下接口创建和设置kobject：
```c
/* 设置kobject::name属性 */
int kobject_set_name(struct kobject *kobj, const char *name, ...);

/* 初始化kobject */
void kobject_init(struct kobject *kobj, struct kobj_type *ktype);

/*！
 * 注册kobject到sysfs; 
 * parent: 上级目录, 为NULL表示/sys/目录; fmt: 即kobject_set_name 
 */
int kobject_add(struct kobject *kobj, struct kobject *parent, const char *fmt, ...);

/* 分配并初始化kobject, 直接看函数内容好了 */
struct kobject *kobject_create(void)
{
    struct kobject *kobj;

    kobj = kzalloc(sizeof(*kobj), GFP_KERNEL);
    if (!kobj)
        return NULL;

    kobject_init(kobj, &dynamic_kobj_ktype);
    return kobj;
}

/* 初始化并注册kobject: kobject_init + kobject_add */
int kobject_init_and_add(struct kobject *kobj, 
            struct kobj_type *ktype, struct kobject *parent, const char *fmt, ...);

/* 分配, 初始化并注册kobject: kobject_create + kobject_add */
struct kobject *kobject_create_and_add(const char *name, struct kobject *parent);

/* 移除kobject, 即删除/sys下的kobject */
void kobject_del(struct kobject *kobj);

/* 引用 +/- 1: kobj->kref +/- 1 */
struct kobject *kobject_get(struct kobject *kobj);
void kobject_put(struct kobject *kobj);
```

kset也有自己的一套接口：
```c
/* 初始化kset和kset->kobj */
void kset_init(struct kset *kset);

/*!
 * 初始化并注册kset;
 * 自带调用kset_init, 故使用kset_register前不需要再使用kset_init 
 */
int kset_register(struct kset *kset);

/* 注销kset */
void kset_unregister(struct kset *kset);

/* 自动分配一个kset并完成初始化和注册 */
struct kset *kset_create_and_add(const char *name, 
                    const struct kset_uevent_ops *u, struct kobject *parent_kobj);
```

kset有一个成员uevent_ops，用于上报kobject的相关事件，主要包括：
```c
enum kobject_action {
    KOBJ_ADD,
    KOBJ_REMOVE,
    KOBJ_CHANGE,
    KOBJ_MOVE,
    KOBJ_ONLINE,
    KOBJ_OFFLINE,
    KOBJ_MAX
};
```

以下API可实现上报的方法：
```c
int kobject_uevent(struct kobject *kobj, enum kobject_action action);
```

-----------------------------------------------------------------------------
#### 1.4. 设备树
进入本章节之前，先了解一下设备树的几种格式。
对于C语言，编码的源文件是以.c为后缀，包含的头文件是.h，编译生成的二进制文件是.o，编译器是gcc；
对于设备树，编码的源文件是.dts，包含的头文件是.dtsi，编译生成的二进制文件是.dtb，编译器是dtc。
与C语言不同的是，设备树文件基本都是在定义变量，不包含任何的执行语句；换言之，设备树dts只是一个配置文件，它最终是要被C语言当成普通文件“open”和解析的。
设备树用于记录CPU和单板上的硬件资源，包括寄存器地址、中断号、引脚配置等；dtsi文件一般用于记录CPU相关的资源，与单板无关；dts文件可以是CPU资源的补充，但更多是单板的资源配置。故，当多块不同的单板使用同一款CPU时，它们引用的dtsi应该是同一个；如果单板的资源也相同（比如引脚配置），则各单板也共用同一份dts。由于硬件资源被集中到设备树文件中，内核代码就不必再去单独列一份寄存器资源表，更无需为自己的单板写一份板件配置代码，更何况，单板有什么资源与内核有什么干系呢？

##### 1.4.1. 语法
设备树文件.dts和.dtsi的语法完全一样，它们之间的关系，就如同C语言的.c和.h。
设备树文件存放在内核源码“arch/arm/boot/dts”目录下，包括dts、dtsi和生成的dtb。随便打开一个am4372.dtsi，这是ti的ARM Cortex-A9处理器am437x的公共设备树头文件，简单摘抄部分内容：
```c
/* 设备树注释方式与C语言一样; 语句后需以";"结尾 */
/* 可包含.h头文件 */
#include <dt-bindings/gpio/gpio.h>
#include <dt-bindings/interrupt-controller/arm-gic.h>

/*!
 * '/': 根节点, 和通用的树结构一样, 一个设备树只有一个根节点
 *          根节点的特点: 无父节点和兄弟节点
 *
 * 节点下可以挂接多个节点, 每个节点可能拥有自己的属性
 * 根节点属性: compatible, interrupt-parent, #address-cells, #size-cells
 * 子节点: chosen, memory@0, aliases, cpus, gic, ocp@44000000, ...
 *
 * 节点
 *      @: 后面一般接当前设备的寄存器地址. 该地址在代码中无用, 但可用于区分同名的节点
 *          (设备节点可能同名, 但设备地址一定不同)
 *      &: 引用其他节点. 被引用的节点会自动生成一个独一无二phandle属性值
 *          (未被引用过的节点也有phandle属性, 但属性值为-1)
 *      full_name: 全路径, 从根节点开始算起. 如: "/ocp@44000000/serial@48022000"
 *      name: 节点名称, 不含路径和@, 如: "serial". name一般与name属性相同, 见下文
 *          (由于不包含"@设备地址", 值可重复. 如"gpio@1", "gpio@2", name都是"gpio")
 *
 * 属性值
 *      "": 表示属性值为字符串. 一个属性值可以是多个字符串, 中间用','隔开
 *      <>: 表示属性值是32位整型. 如: reg = <0x400 0x4>
 *      []: 表示属性值是16位整型. 如: mac-address = [ 00 00 00 00 00 00 ]
 *      /bits/: 指定位数(8/16/32/64). 如: opp-hz = /bits/ 64 <800000000>;
 *      
 * name: 名称, 目前基本已不再显式地出现在dts中, 但并不是说没有这个属性 ===>
 *      内核代码手动添加, 它由节点的full_name切片得到 (最后一个'/'和'\0'之间)
 * compatible: 兼容属性, 表示节点的基本信息, 格式一般为: 厂商名,产品系列名,产品名
 * device_type: 设备类型
 * #address-cells: 表示子节点的reg属性该以几个连续的数值表示一个地址
 * #size-cells: 表示子节点的reg属性该以几个连续的数值表示一个长度
 * reg: 寄存器属性, 属性值一般为地址 + 长度. 如: 
 *      #address-cells = <2>;
 *      #size-cells = <1>;
 *      node {
 *          compatible = "template";
 *          reg = <0x200 0x400 0x4 0x600 0x800 0xC>;
 *      };
 *      
 *      因父节点属性#address-cells为2, 故reg属性需两个数表示地址, 即[0x200 0x400];
 *      因父节点属性#size-cells为1, 故reg属性需一个数表示地址, 即0x4;
 *      故 ===>
 *          地址1范围: 0x200 ~ 0x200 + 0x4; 地址2范围: 0x400 ~ 0x400 + 0x4
 *          地址3范围: 0x600 ~ 0x600 + 0xC; 地址4范围: 0x800 ~ 0x800 + 0xC
 * interrupt-controller: 空属性, bool类型; 有此属性时, 表示该设备节点是一个中断控制器
 * #interrupt-cells: 表示子节点的interrupts属性需要几个数值来描述中断信息. 如:
 *      #interrupt-cells = <2>;
 *      node {
 *          interrupts = <16 0>;
 *      };
 *
 *      父节点属性#interrupt-cells为2, 故interrupts需两个数表示中断信息, 即[16 0];
 *      一般第1个值(16)表示中断号, 第2个值表示中断触发类型(0) 
 *      (上/下边沿触发, 或高/低电平触发)
 * interrupt-parent: 本节点所属的中断控制器, 即父中断控制器; 
 *      (常引用中断控制器节点, 故一般是一个phandle值)
 * status: 表示当前节点的开关状态. 属性值为"okay"时, 节点使能; 为"disabled"则禁用
 *      (使能或禁用不会影响生成的dtb, 最终是要由内核代码自己判断status属性值来决定)
 *      (热插拔设备可以设置为"disabled", 后期可转为"okay"; 但"fail"则表示永久禁用)
 */

/ {
    /*!
     * 根节点属性1
     * 属性名: compatible
     * 属性值类型: 字符串
     * 属性值: value = "ti,am4372", "ti,am43"
     * 第一个属性值: str1 = value = "ti,am4372"
     * 第二个属性值: str2 = value + strlen(value) = "ti,am43"
     * 属性值长度: size = strlen(str1) + strlen(str2)
     */
    compatible = "ti,am4372", "ti,am43";

    /*!
     * 根节点属性2
     * 属性名: interrupt-parent
     * 属性值类型: 32位整型
     * 属性值: phandle (wakeupgen是某一个节点的名字, 被引用后生成非负数的id号)
     * 属性值长度: sizeof(unsigned int)
     * (各节点的phandle数值不重复, 可遍历整个设备树比较phandle, 获得wakeupgen)
     */
    interrupt-parent = <&wakeupgen>;

    /* 见前文 (根节点注释内容) */
    #address-cells = <1>;
    #size-cells = <1>;

    /* 不是一个真实的设备, 主要用于给uboot和内核提供bootargs, 比如console (tty) */
    chosen { };

    /*!
     * 根节点的子节点: memory
     * full_name (路径): "/memory@0"
     * name (名称): "memory" (name是full_name最后一个'/'起始的内容, 并剔除'@')
     */
    memory@0 {
        device_type = "memory";

        /* 父节点为根节点, #address-cells = <1>, #size-cells = <1> */
        reg = <0 0>;
    };

    /*!
     * 根节点的子节点: aliases
     * 该节点在代码中需特殊处理, 用于给其他节点起别名
     * dtc编译后, 各个属性会被展开, 比如serial0:
     *      serial0 = "/ocp@44000000/serial@48022000"
     */
    aliases {
        i2c0 = &i2c0;
        i2c1 = &i2c1;
        i2c2 = &i2c2;
        serial0 = &uart0;
        serial1 = &uart1;
        serial2 = &uart2;
        serial3 = &uart3;
    };

    cpus {
        #address-cells = <1>;
        #size-cells = <0>;

        /* cpus的子节点, 根节点的孙节点 */
        cpu: cpu@0 {
            compatible = "arm,cortex-a9";
            enable-method = "ti,am4372";
            device_type = "cpu";

            /* 父节点cpus的#size-cells = <0>, 故只有address */
            reg = <0>;

            /* dpll_mpu_ck是时钟控制器-设备树节点 */
            clocks = <&dpll_mpu_ck>;
            clock-names = "cpu";

            operating-points-v2 = <&cpu0_opp_table>;

            clock-latency = <300000>; /* From omap-cpufreq driver */
            cpu-idle-states = <&mpu_gate>;
        };
    };

    /* 中断控制器-设备树节点 */
    gic: interrupt-controller@48241000 {
        compatible = "arm,cortex-a9-gic";

        /* 空属性, 内核代码需判断是否有该属性, 有, 则注册为中断控制器 (irq_domain) */
        interrupt-controller;

        /* 引用gic的节点, interrupts属性需要3个数值描述 */
        #interrupt-cells = <3>;
        reg = <0x48241000 0x1000>,
              <0x48240100 0x0100>;
        interrupt-parent = <&gic>;
    };

    ocp@44000000 {
        compatible = "ti,am4372-l3-noc", "simple-bus";
        #address-cells = <1>;
        #size-cells = <1>;
        ranges;
        ti,hwmods = "l3_main";
        ti,no-idle;
        reg = <0x44000000 0x400000
               0x44800000 0x400000>;

        /* 中断信息: 中断组(PPI, SGI, SPI), 中断号, 中断触发类型 */
        interrupts = <GIC_SPI 9 IRQ_TYPE_LEVEL_HIGH>,
                 <GIC_SPI 10 IRQ_TYPE_LEVEL_HIGH>;

        uart1: serial@48022000 {
            compatible = "ti,am4372-uart","ti,omap2-uart";
            reg = <0x48022000 0x2000>;
            interrupts = <GIC_SPI 73 IRQ_TYPE_LEVEL_HIGH>;
            ti,hwmods = "uart2";

            /* 暂时关闭. 内核需判断status的值, 以决定是否转化为platform_device */
            status = "disabled";
        };
    
    };
};
```

基于am4372.dtsi，可由根据具体单板编写.dts文件，只需包含一下am4372.dtsi即可。比如可以写一个template.dts：
```c
/* 声明设备树版本 */
/dts-v1/;

/* 包含dtsi文件, 就好像C语言包含.h文件一样 */
#include "am4372.dtsi"
#include <dt-bindings/pinctrl/am43xx.h>
#include <dt-bindings/pwm/pwm.h>
#include <dt-bindings/gpio/gpio.h>

/* 根节点内容补充; 不需要使用'&'进行引用 */
/ {
    model = "TI AM437x GP EVM";
    compatible = "ti,am437x-gp-evm","ti,am4372","ti,am43";

    aliases {
        display0 = &lcd0;
    };

    chosen {
        stdout-path = &uart0;
    };
};

/* 节点内容补充, 因为不是根节点, 需要使用'&'来引用, 表示继续填充节点usb1 */
&usb1 {
    dr_mode = "otg";

    /* status可能在dtsi是disabled, 这里改成okay, 直接开放 */
    status = "okay";

    /* pinctrl, 引脚配置 */
    pinctrl-names = "default";
    pinctrl-0 = <&usb1_pins>;
};
```

##### 1.4.2. dtc
要编译设备树，首先得获取dtc编译器。在Linux内核源码“scripts/dtc”目录下可以找到一个可执行文件dtc，这就是编译器。
设备树文件也是可以包含.h文件的，前提是.h文件只能存放宏定义，其他语法并不能被设备树识别和支持。.h文件定义的宏可以直接用于设备树dts文件中，编译时会将宏自动展开（预处理）为具体的值。
假设有这么一个目录结构：
```
.
├── dt-bindings
│   ├── arm-gic.h
│   ├── gpio.h
│   ├── imx6ul
│   │   ├── imx6ul-clock.h
│   │   └── imx6ul-pinfunc.h
│   ├── imx6ull
│   │   ├── imx6ull-pinfunc.h
│   │   └── imx6ull-pinfunc-snvs.h
│   ├── input.h
│   └── irq.h
├── imx6ull
│   ├── imx6ull.dtsi
│   ├── imx6ull_template_board.dtb
│   ├── imx6ull_template_board.dts
│   └── Makefile
├── Makefile
└── skeleton.dtsi
```

可编写Makefile来编译设备树：
```Makefile
#
# Makefile for Device Tree
#
# Author:      Yang Yujun
# Created on:  2024.04.12

TARGET          :=  imx6ull_template_board

DT_DIRS         :=  $(shell pwd)
DT_FILE         :=  $(DT_DIRS)/imx6ull

# usage: dtc -I <sources> -O <target> -i <includes> -o $@ $^
DTC             :=  $(DT_DIRS)/dtc/dtc
DTS             :=  $(DT_FILE)/$(TARGET).dts
DTB             :=  $(DT_FILE)/$(TARGET).dtb

INCLUDES        :=  $(DT_DIRS)/  \
                    $(DT_FILE)/  \
                    $(DT_DIRS)/dt-bindings/

DTC_INCLUDES    :=  $(patsubst %, -i %, $(INCLUDES))
CXX_INCLUDES    :=  $(patsubst %, -I %, $(INCLUDES))

PRE             :=  $(DT_FILE)/.$(TARGET).dts
DEP             :=  $(PRE).d
TEMP            :=  $(PRE).temp

BUILD_FLAGS     :=  -nostdinc -undef -D__DTS__ -x assembler-with-cpp

all:
    cpp -Wp,-MD,$(DEP) $(BUILD_FLAGS) $(CXX_INCLUDES) -o $(TEMP) $(DTS)
    $(DTC) -I dts -O dts $(DTC_INCLUDES) -o $(PRE) $(TEMP)
    $(DTC) -I dts -O dtb -o $(DTB) $(PRE)

clean:
    rm -rf 

distclean:
    rm -rf $(DTB) $(TEMP) $(DEP) $(PRE)

check:
    $(DTC) -q -I dts -O dtb $(DTC_INCLUDES) $(DTS)

version:
    $(DTC) -v

# end of file
```

Makefile先后使用了cpp和dtc两个编译器，imx6ull_template_board.dts首先由cpp编译为.imx6ull_template_board.dts.temp，同时由“-Mp,-MD”选项生成.imx6ull_template_board.dts.d；
最后由dtc编译.temp为.imx6ull_template_board.dts，然后再将其输出为imx6ull_template_board.dtb。这里的“.imx6ull_template_board.dts”是“imx6ull_template_board.dts”展开所有的宏、phandle，以及合并imx6ull.dtsi之后的设备树全貌，比如aliases节点就会被展开。

imx6ull.dtsi：
```c
/ {
    aliases {
        can0 = &flexcan1;
        can1 = &flexcan2;
        ethernet0 = &fec1;
        ethernet1 = &fec2;
    };
};
```

.imx6ull_template_board.dts：
```c
/ {
    aliases {
        can0 = "/soc/aips-bus@02000000/can@02090000";
        can1 = "/soc/aips-bus@02000000/can@02094000";
        ethernet0 = "/soc/aips-bus@02100000/ethernet@02188000";
        ethernet1 = "/soc/aips-bus@02000000/ethernet@020b4000";
    };
};
```

可以看到，原先的引用节点的写法，被展开为具体节点的全路径。
还有就是合并imx6ull.dtsi，这使得设备树所有节点（dtsi和dts）全部集中到一起，最终dtb文件的内容顺序也将按照这个最终的dts文件排布。比如imx6ull.dtsi是以aliases节点开头：
```c
#include <dt-bindings/imx6ul-clock.h>
#include <dt-bindings/gpio.h>
#include <dt-bindings/arm-gic.h>
#include <dt-bindings/imx6ull-pinfunc.h>
#include <dt-bindings/imx6ull-pinfunc-snvs.h>
#include "../skeleton.dtsi"

/ {
    aliases {
        can0 = &flexcan1;
        can1 = &flexcan2;
        ethernet0 = &fec1;
        ethernet1 = &fec2;
    };
};
```

imx6ull_template_board.dts则是以model属性开头：
```c
/dts-v1/;

#include <dt-bindings/input.h>
#include "imx6ull.dtsi"

/ {
    model = "Freescale i.MX6 ULL Template Board";
    compatible = "fsl,imx6ull,template", "fsl,imx6ull";

    chosen {
        stdout-path = &uart1;
    };

    memory {
        reg = <0x80000000 0x20000000>;
    };
};
```

最终.imx6ull_template_board.dts呈现的结果就是二者的合并与结构重排：
```c
/dts-v1/;

/ {
    #address-cells = <0x1>;
    #size-cells = <0x1>;
    model = "Freescale i.MX6 ULL Template Board";
    compatible = "fsl,imx6ull,template", "fsl,imx6ull";

    chosen {
        stdout-path = "/soc/aips-bus@02000000/spba-bus@02000000/serial@02020000";
    };

    aliases {
        can0 = "/soc/aips-bus@02000000/can@02090000";
        can1 = "/soc/aips-bus@02000000/can@02094000";
        ethernet0 = "/soc/aips-bus@02100000/ethernet@02188000";
        ethernet1 = "/soc/aips-bus@02000000/ethernet@020b4000";
    };
};
```

这里自动补充了#address-cells和#size-cells两个属性；另外，如果节点被其他节点引用，且引用方式为<&节点名>的形式（<>内表示整数），被引用的节点也会凭空多出一个phandle属性。需注意的是，像“stdout-path = &uart1”这种写法并不会生成phandle，因为它写的并不是“stdout-path = <&uart1>”，非整型数；其实最后是解析为一个字符串，代表节点全路径：
```c
stdout-path = "/soc/aips-bus@02000000/spba-bus@02000000/serial@02020000"
```

##### 1.4.3. device_node
imx6ull_template_board.dtb文件最终由.imx6ull_template_board.dts转化生成，“hexdump -C imx6ull_template_board.dtb”可查看：
```
00000000  d0 0d fe ed 00 00 86 5a  00 00 00 38 00 00 7d a0  |.......Z...8..}.|
00000010  00 00 00 28 00 00 00 11  00 00 00 10 00 00 00 00  |...(............|
00000020  00 00 08 ba 00 00 7d 68  00 00 00 00 00 00 00 00  |......}h........|
00000030  00 00 00 00 00 00 00 00  00 00 00 01 00 00 00 00  |................|
00000040  00 00 00 03 00 00 00 04  00 00 00 00 00 00 00 01  |................|
00000050  00 00 00 03 00 00 00 04  00 00 00 0f 00 00 00 01  |................|
00000060  00 00 00 03 00 00 00 20  00 00 00 1b 46 72 65 65  |....... ....Free|
00000070  73 63 61 6c 65 20 69 2e  4d 58 36 20 55 4c 4c 20  |scale i.MX6 ULL |
00000080  31 34 78 31 34 20 42 6f  61 72 64 00 00 00 00 03  |14x14 Board.....|
00000090  00 00 00 1f 00 00 00 21  66 73 6c 2c 69 6d 78 36  |.......!fsl,imx6|
000000a0  75 6c 6c 2d 74 6f 70 65  65 74 00 66 73 6c 2c 69  |ull-topeet.fsl,i|
000000b0  6d 78 36 75 6c 6c 00 00  00 00 00 01 63 68 6f 73  |mx6ull......chos|
000000c0  65 6e 00 00 00 00 00 03  00 00 00 39 00 00 00 2c  |en.........9...,|
000000d0  2f 73 6f 63 2f 61 69 70  73 2d 62 75 73 40 30 32  |/soc/aips-bus@02|
000000e0  30 30 30 30 30 30 2f 73  70 62 61 2d 62 75 73 40  |000000/spba-bus@|
000000f0  30 32 30 30 30 30 30 30  2f 73 65 72 69 61 6c 40  |02000000/serial@|
00000100  30 32 30 32 30 30 30 30  00 00 00 00 00 00 00 02  |02020000........|
00000110  00 00 00 01 61 6c 69 61  73 65 73 00 00 00 00 03  |....aliases.....|
00000120  00 00 00 24 00 00 00 38  2f 73 6f 63 2f 61 69 70  |...$...8/soc/aip|
00000130  73 2d 62 75 73 40 30 32  30 30 30 30 30 30 2f 63  |s-bus@02000000/c|
00000140  61 6e 40 30 32 30 39 30  30 30 30 00 00 00 00 03  |an@02090000.....|
```

| 数据 (4字节)      | 含义                                                                                                          |
| ----------------- | ------------------------------------------------------------------------------------------------------------- |
| **`D0 0D FE ED`** | 魔数，用于dtb校验；固定数值，放在dtb文件开头；看到这个数就表示这是一个设备树文件                              |
| **`00 00 00 01`** | 1）表示所有节点的开始，与0x00000009对应；<br> 2）表示一个节点的开始，后面接的就是节点的内容；与0x00000002对应 |
| **`00 00 00 02`** | 表示一个节点的结束，前面接的就是节点的内容; 与0x00000001对应                                                  |
| **`00 00 00 03`** | 表示一个节点的属性，后面接的是该属性的值 （属性值和属性名称是分开存放的，这里仅包含值，没有名称）             |
| **`00 00 00 04`** | 表示一个节点的属性，这是一个空属性，没有属性值                                                                |
| **`00 00 00 09`** | 表示所有节点的结束；与0x00000001对应                                                                          |

下面来逐帧解析dtb的内容。
- header
前40个字节表示dtb文件的头部，每4个字节一组（即刚好一个unsigned int），分布如下：

| 名称              | 对应数据    | 含义                                 |
| ----------------- | ----------- | ------------------------------------ |
| magic             | D0 0D FE ED | 魔数, 固定为0xd00dfeed               |
| totalsize         | 00 00 86 5A | 整个设备树的大小 = 34394B = 34.394KB |
| off_dt_struct     | 00 00 00 38 | block的偏移位置 = 56字节             |
| off_dt_strings    | 00 00 7D A0 | string block的偏移位置 = 32160字节   |
| off_mem_rsvmap    | 00 00 00 28 | 保留内存区                           |
| version           | 00 00 00 11 | 设备树版本 = 17                      |
| last_comp_version | 00 00 00 10 | 向后兼容的版本 = 16                  |
| boot_cpuid_phys   | 00 00 00 00 | 用于多核系统下主CPU启动的物理ID      |
| size_dt_strings   | 00 00 08 BA | string block的大小 = 2234字节        |
| size_dt_struct    | 00 00 76 68 | block的大小 = 30312字节              |

魔数和设备树大小这些都很好理解，重点在于block（dt_struct）和string block（dt_strings）。前者用于存放节点的名字，以及属性值；后者则存放属性的名称——即属性值和属性名称存在于两个不同的区域。block处于设备树起始偏移56个字节的位置，也就是第56个字节开始，往下总共30312个字节，都是block的区域；而剩下的部分，从第（30312 + 56）个字节开始，一直到设备树末尾，全都是string block的范围，共2234个字节。
- dt_struct
从第56个字节开始，第1个数据就是00000001，从前文我们知道，这表示所有节点的起始；直接划到第（30312 + 56 - 4）字节的位置，可以看到00000009，前后呼应，即一整个dt_struct的区域：
```
00007d90  00 00 00 00 00 00 00 02  00 00 00 02 00 00 00 09  |................|
00007da0  23 61 64 64 72 65 73 73  2d 63 65 6c 6c 73 00 23  |#address-cells.#|
00007db0  73 69 7a 65 2d 63 65 6c  6c 73 00 6d 6f 64 65 6c  |size-cells.model|
00007dc0  00 63 6f 6d 70 61 74 69  62 6c 65 00 73 74 64 6f  |.compatible.stdo|
00007dd0  75 74 2d 70 61 74 68 00  63 61 6e 30 00 63 61 6e  |ut-path.can0.can|
```
以00000009作为分界，前面的是dt_struct，后面是dt_strings。
回到第56个字节处：
| 数据        | 含义                                                                                                                                                                 |
| ----------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 00 00 00 01 | 节点起始, 第一个节点是根节点                                                                                                                                         |
| 00 00 00 00 | 节点名字. 根节点没有名字, 不体现在dtb中 (内核代码可以自己指定名字, 即: '/')                                                                                          |
| 00 00 00 03 | 属性起始                                                                                                                                                             |
| 00 00 00 04 | 属性值的长度: 4字节                                                                                                                                                  |
| 00 00 00 00 | 属性名称在strings block的偏移位置: 0                                                                                                                                 |
| 00 00 00 01 | 属性值: #address-cells = <1>                                                                                                                                         |
| 00 00 00 03 | 属性起始                                                                                                                                                             |
| 00 00 00 04 | 属性值的长度: 4字节                                                                                                                                                  |
| 00 00 00 0F | 属性名称在strings block的偏移位置: 15                                                                                                                                |
| 00 00 00 01 | 属性值: #size-cells = <1>                                                                                                                                            |
| 00 00 00 03 | 属性起始                                                                                                                                                             |
| 00 00 00 20 | 属性值的长度: 32字节 (含'\0')                                                                                                                                        |
| 00 00 00 1B | 属性名称在strings block的偏移位置: 27                                                                                                                                |
| 46 72 65 65 | 属性值: model = "Freescale i.MX6 ULL Template Board" <br> 46 = 'F', 72 = 'r', ..., 64 = 'd',  倒数第二个00表示'\0', 由于还没有凑齐4个字节, 再补一个00 (即最后一个00) |
| ...         |                                                                                                                                                                      |
| 61 72 64 00 | model属性的最后3个字符 (即"Board"的最后3个字符'a', 'r', 'd')                                                                                                         |
| 00 00 00 03 | 属性起始                                                                                                                                                             |
| ...         | compatible = "fsl,imx6ull-topeet", "fsl,imx6ull"                                                                                                                     |
| 00 00 00 00 | 第1个00表示结束符，最后3个00是为了保证4字节对齐, 凑数的                                                                                                              |
| 00 00 00 01 | 新节点起始. 这里是chosen节点                                                                                                                                         |
| 63 68 6F 73 | 节点名: chos                                                                                                                                                         |
| 65 6E 00 00 | 节点名: en                                                                                                                                                           |
| 00 00 00 03 | 属性起始                                                                                                                                                             |
| 00 00 00 39 | 属性值的长度: 73字节 (含'\0')                                                                                                                                        |
| 00 00 00 2C | 属性名称在strings block的偏移位置: 44                                                                                                                                |
| 2F 73 6F 63 | 属性值: stdout-path = "/soc/aips-bus@02000000/spba-bus@02000000/serial@02020000"                                                                                     |
| ...         |                                                                                                                                                                      |
| 00 00 00 02 | 本节点结束. 这里是chosen节点                                                                                                                                         |
| 00 00 00 01 | 新节点起始. 这里是aliases节点                                                                                                                                        |
| ...         | ...                                                                                                                                                                  |
| 00 00 00 02 | 根节点的最后一个子节点结束 (chosen/aliases的兄弟节点)                                                                                                                |
| 00 00 00 02 | 根节点结束                                                                                                                                                           |
| 00 00 00 09 | 所有节点结束. dt_struct结束                                                                                                                                          |

总结一下，一个节点包括的内容为：
| 0x00000001 | 节点名称 | 属性信息 | 子节点 | 0x00000002 |
| ---------- | -------- | -------- | ------ | ---------- |

一个属性包括的内容为：
| 0x00000003 | 属性值长度 | 属性名称在dt_strings的偏移 | 属性值 |
| ---------- | ---------- | -------------------------- | ------ |

属性信息并不需要结束的表示符，因为属性值只有两种，等于0x0（“\0”），或者大于等于0x20（空格），当出现0x1/0x2/0x3时，基本就可以认为是新节点/节点结束/是新属性。另外，如果是空属性（没有属性值），则不含属性值字段。比如ranges属性：
```c
soc {
    #address-cells = <0x1>;
    #size-cells = <0x1>;
    compatible = "simple-bus";
    interrupt-parent = <0x5>;
    ranges;
};
```

它在dtb中只有0x00000003、属性长度（0x00000000）和偏移（0x000001F8），显然属性长度等于0，且没有属性值。

- dt_strings
属性信息的偏移数就是属性名称在strings block中的位置，我们知道，strings block位于整个dtb偏移32160个字节处，也就是十六进制0x7DA0。
对于根节点的几个属性，从之前分析dt_struct那里可以提取它的偏移信息：

| 所属节点   | 属性           | 名称在strings block的偏移 | 偏移 (在dtb的地址) |
| ---------- | -------------- | ------------------------- | ------------------ |
| 根节点     | #address-cells | 0                         | 0x00007DA0         |
| 根节点     | #size-cells    | 15                        | 0x00007DAF         |
| 根节点     | model          | 27                        | 0x000077BB         |
| 根节点     | compatible     | 33                        | 0x000077C1         |
| chosen节点 | stdout-path    | 44                        | 0x000077CC         |

这一区域的内容为：
```
00007d90  00 00 00 00 00 00 00 02  00 00 00 02 00 00 00 09  |................|
00007da0  23 61 64 64 72 65 73 73  2d 63 65 6c 6c 73 00 23  |#address-cells.#|
00007db0  73 69 7a 65 2d 63 65 6c  6c 73 00 6d 6f 64 65 6c  |size-cells.model|
00007dc0  00 63 6f 6d 70 61 74 69  62 6c 65 00 73 74 64 6f  |.compatible.stdo|
00007dd0  75 74 2d 70 61 74 68 00  63 61 6e 30 00 63 61 6e  |ut-path.can0.can|
```

结合右侧区域内的十六进制数据解析，确确实实就是这些属性对应的名称。
于是，根据header，我们得到了dt_struct和dt_strings的起始位置，从dt_struct中逐帧读取到各节点信息（名称和子节点）、各属性信息（属性长度和属性值，但属性名称不包含在此，而是给出一个在dt_strings的偏移地址）；各属性根据自己的偏移地址，再到dt_strings中读取自己的属性名称。
看起来似乎已比较清晰，但查找效率并不太高；最好是一次性把这些节点、属性全部查找并提取出来，保存到我们内存中，以后就不必再去检索dtb。

内核将一个节点封装为device_node结构体，又将一个属性封装成property结构体。先来看属性：
```c
/* <linux/of.h> */

struct property {
    char    *name;              /* 属性名称, 从dt_strings中拿到 */
    int     length;             /* 属性长度, 从dt_struct中拿到 */
    void    *value;             /* 属性值 */
    struct property *next;      /* 兄弟属性, 一个节点下多条属性, 链表连接 */

    unsigned long _flags;
    unsigned int unique_id;
    struct bin_attribute attr;
};
```

这里的name、value都是指针，不过并不是指向dtb中某一段地址，而是直接从堆区，或指定一个内存池分配内存后，把dtb对应的内容拷贝过来，也就是C++里面常说的深拷贝，以后即使dtb文件在内存中阵亡了，也丝毫不影响property的正常使用。
再来看节点：
```c
/* <linux/of.h> */

struct device_node {
    const char *name;               /* 节点名称, 不含'/'和'@', 可能同名 */
    const char *type;               /* 设备类型, 节点属性type解析得到 */
    phandle phandle;                /* phandle, 默认值为-1 */
    const char *full_name;          /* 节点路径, 全名, 从根节点开始算起 */
    struct fwnode_handle fwnode;    /* 新型用法, device_node的升级版 */

    struct  property *properties;   /* 节点下所有属性组成链表, 这是链表头 */
    struct  property *deadprops;    /* 移除掉的属性链表 */
    struct  device_node *parent;    /* 父节点, 每个节点只有一个父节点 */
    struct  device_node *child;     /* 子节点, 只存放第一个子节点 */
    struct  device_node *sibling;   /* 兄弟节点，所有兄弟节点组成链表 */

    struct  kobject kobj;
    unsigned long _flags;
    void    *data;
};
```

并不是所有的节点都有name属性，故需要代码手动添加，可以将full_name进行切片，从最后一个“/”开始，到“@”或“\0”结束，作为name成员的内容。比如：
```
full_name = "/soc/aips-bus@02000000/spba-bus@02000000/serial@02020000"
===> name = serial
```

child成员用于记录本节点下的第一个子节点，该子节点的sibling成员则记录它后面相邻的兄弟节点，而该兄弟节点的sibling成员又记录它后面相邻的兄弟节点，组成一串链表。当你得到一个device_node，并希望知道它下属的所有子节点时，只需要先获得child成员，然后再获得child->sibling，就可以得到一串链表，这就是所有的子节点。
内核有一个宏专门做这个事情：
```c
struct device_node *__of_get_next_child(const struct device_node *node, struct device_node *prev)
{
    struct device_node *next;

    if (!node)
        return NULL;

    /* 获取下一个子节点 */
    next = prev ? prev->sibling : node->child;
    for (; next; next = next->sibling)
        if (of_node_get(next))
            break;
    of_node_put(prev);
    return next;
}

/* 遍历, 逐个取出所有子节点 */
#define __for_each_child_of_node(parent, child) \
    for (child = __of_get_next_child(parent, NULL); child != NULL; \
         child = __of_get_next_child(parent, child))
```

##### 1.4.4. of函数
Linux内核有一套操作设备树节点和属性的API，它们基本都是以of开头，比如映射物理地址为虚拟地址：
```c
/* <drivers/of/address.c> */

/* 该函数用于直接内存映射, 一次性实现对reg属性的获取和虚拟地址映射 */
void __iomem *of_iomap(struct device_node *np, int index)
{
    struct resource res;

    if (of_address_to_resource(np, index, &res))
        return NULL;

    return ioremap(res.start, resource_size(&res));
}
EXPORT_SYMBOL(of_iomap);
```

这里调用了of_address_to_resource，将当前设备节点的第index个reg属性值（起始地址和长度）解析存到resource结构体中；事实上，对device_node会转化为platform_device的节点，系统初始化时会也会去解析它们的reg属性、interrupts属性，构建struct resource结构体，驱动程序可以通过platform_get_resource来获得它们。
还有以下各种of函数：
```c
/* 增加node引用计数 */
struct device_node *of_node_get(struct device_node *node)
{
    if (node)
        kobject_get(&node->kobj);
    return node;
}

/* 减少node引用计数, 与of_node_get成对使用 */
void of_node_put(struct device_node *node)
{
    if (node)
        kobject_put(&node->kobj);
}

/* 判断是否为根节点 (特点是没有父节点) */
static inline bool of_node_is_root(const struct device_node *node)
{
    return node && (node->parent == NULL);
}

/* 获取node的full_name (节点全路径) */
static inline const char *of_node_full_name(const struct device_node *np)
{
    return np ? np->full_name : "<no-node>";
}
    
/*!
 * 获取node的序号, 如
 *  aliases {
 *      serial0 = "/soc/aips-bus@02000000/spba-bus@02000000/serial@02020000";
 *      serial1 = "/soc/aips-bus@02100000/serial@021e8000";
 *      serial2 = "/soc/aips-bus@02100000/serial@021ec000";
 *      serial3 = "/soc/aips-bus@02100000/serial@021f0000";
 *  };
 * 
 * serialx的id就是x ===> 如:
 *      np = of_find_node_by_path("/soc/aips-bus@02100000/serial@021ec000");
 *      id = of_alias_get_id(np, "serial");
 *      ===> id = 2
 */
int of_alias_get_id(struct device_node *np, const char *stem);

/* 获取node节点 */
/* from: 起始节点, 从from开始找 */

/* 1. 通过full_name查找: path与node->full_name比较, 相同则返回node */
static inline struct device_node *of_find_node_by_path(const char *path);

/* 2. 通过name查找: name与node->name比较, 相同则返回node */
struct device_node *of_find_node_by_name(struct device_node *from, const char *name);

/* 3. 通过类型查找: type与node->type比较, 相同则返回np */
struct device_node *of_find_node_by_type(struct device_node *from, const char *type);

/* 4. 通过compatible属性查找: compat与node的compatible任一值相同则返回node */
struct device_node *of_find_compatible_node(struct device_node *from,
                                        const char *type, const char *compat);

/* 5. 通过of_device_id查找: matches为of_device_id数组, 匹配成功的项存到match */
struct device_node *of_find_matching_node_and_match(
                                        struct device_node *from,
                                        const struct of_device_id *matches,
                                        const struct of_device_id **match);

/* 6. 通过phandle查找: 当节点被其他节点引用时, 该节点拥有非负数、唯一的phandle值 */
struct device_node *of_find_node_by_phandle(phandle handle);

/* 判断compat是否与节点device的任意compatible属性值相同 */
int of_device_is_compatible(const struct device_node *device, const char *compat);

/* 判断节点device的status属性是否为okay */
bool of_device_is_available(const struct device_node *device);

/* 比较matches和node的compatible属性值, 任一匹配成功时返回匹配项 (of_device_id) */
const struct of_device_id *of_match_node(const struct of_device_id *matches, 
                                            const struct device_node *node);

/* 将compatible属性值切片(从第一个','开始, 长度为len)后存到modalias */
int of_modalias_node(struct device_node *node, char *modalias, int len);

/* 获取父节点 */
struct device_node *of_get_parent(const struct device_node *node);

/* 获取子节点 */
struct device_node *of_get_child_by_name(const struct device_node *node, const char *name);

/* 获取子节点的数量 */
static inline int of_get_child_count(const struct device_node *np);

/* 获取status属性为okay的子节点的数量 */
static inline int of_get_available_child_count(const struct device_node *np);

/* 获取父节点 (node->parent), 常用于遍历, 层层往上 */
struct device_node *of_get_next_parent(struct device_node *node);

/* 获取兄弟节点 (node->sibling), 常用于遍历 */
struct device_node *of_get_next_child(const struct device_node *node,
                                            struct device_node *prev);

/* 获取status属性为okay的兄弟节点, 常用于遍历 */
struct device_node *of_get_next_available_child(
    const struct device_node *node, struct device_node *prev);

/* 从np->properties链表中获取符合name的属性; lenp为该属性的长度 (字节数) */
struct property *of_find_property(const struct device_node *np,
                                        const char *name, int *lenp);

/* 读bool, 即属性值为空的属性, 只要属性名存在即返回true */
static inline bool of_property_read_bool(const struct device_node *np, const char *propname);
 
/* 属性值是字符串, 将字符串到out_string */
int of_property_read_string(const struct device_node *np,
                            const char *propname, const char **out_string);

/* 属性值是字符串, 与string进行匹配 */
int of_property_match_string(const struct device_node *np,
                            const char *propname, const char *string);

/* 属性值是按字节/16位/32位/64位存放的, 当成数组将它们读出 */
static inline int of_property_read_u8_array(const struct device_node *np,
                            const char *propname, u8 *out_values, size_t sz);
static inline int of_property_read_u16_array(const struct device_node *np,
                            const char *propname, u16 *out_values, size_t sz);
static inline int of_property_read_u32_array(const struct device_node *np,
                            const char *propname, u32 *out_values, size_t sz);
static inline int of_property_read_u64_array(const struct device_node *np,
                            const char *propname, u64 *out_values, size_t sz);

/* 调用对应的of_property_read_xx_array, 数组长度为1 */
static inline int of_property_read_u8(const struct device_node *np,
                                    const char *propname, u8 *out_value);
static inline int of_property_read_u16(const struct device_node *np,
                                    const char *propname, u16 *out_value);
static inline int of_property_read_u32(const struct device_node *np,
                                    const char *propname,u32 *out_value);
int of_property_read_u64(const struct device_node *np,
                                    const char *propname, u64 *out_value);

/* 不需要整个array, 只取出第index个属性值 */
int of_property_read_u32_index(const struct device_node *np,
                            const char *propname, u32 index, u32 *out_value);

/* np->parent: #address-cells和#size_cells的属性值 */
int of_n_addr_cells(struct device_node *np);
int of_n_size_cells(struct device_node *np);

/*!
 * 将属性list_name的各个值解析到out_args结构中
 * Example:
 *
 * phandle1: node1 {
 *      #list-cells = <2>;
 * }
 *
 * phandle2: node2 {
 *      #list-cells = <1>;
 * }
 *
 * node3 {
 *      list = <&phandle1 1 2 
                &phandle2 3>;
 * }
 * 
 * To get a device_node of the `node2' node you may call this:
 * of_parse_phandle_with_args(node3, "list", "#list-cells", 1, &args);
 *
 * struct of_phandle_args {
 *    struct device_node *np;
 *    int args_count;
 *    uint32_t args[16];
 * };
 */
int of_parse_phandle_with_args(const struct device_node *np,
                        const char *list_name, const char *cells_name, int index,
                        struct of_phandle_args *out_args);
```

-----------------------------------------------------------------------------
#### 1.5. device与platform总线
##### 1.5.1. platform_device
shell命令“ls /sys/devices/platform”，可以查看所有的paltform_device。
一个platform_device的定义是这样的：
```c
struct platform_device {
    const char    *name;
    int    id;
    bool    id_auto;
    struct device    dev;
    u32    num_resources;
    struct resource    *resource;

    const struct platform_device_id    *id_entry;
    
    /* Driver name to force a match */
    char *driver_override;

    /* MFD cell pointer */
    struct mfd_cell *mfd_cell;

    /* arch specific additions */
    struct pdev_archdata    archdata;
};
```

一般只需关注name，dev，num_resources，resource和driver_override即可。dev是一个通用设备结构体，简单看一下它的局部（仅保留常见的成员）：
```c
struct device {
    struct device *parent;

    struct device_private *p;
    struct kobject kobj;

    /* initial name of the device */
    const char    *init_name;
    const struct device_type *type;

    /* mutex to synchronize calls to its driver. */
    struct mutex mutex;

    /* type of bus device is on */
    struct bus_type    *bus;

    /* which driver has allocated this device */
    struct device_driver *driver;

    /* Platform specific data, device core doesn't touch it */
    void *platform_data;

    /* Driver data, set and get with dev_set/get_drvdata */
    void *driver_data;

    struct dev_pm_info    power;
    struct dev_pm_domain *pm_domain;

    ...

    /* associated device tree node */
    struct device_node   *of_node;
    /* firmware device node */
    struct fwnode_handle *fwnode;

    /* dev_t, creates the sysfs "dev" */
    dev_t   devt;
    /* device instance */
    u32     id;

    ...
    struct class *class;
    ...

    /* platform_device 注销时被调用 */
    void (*release)(struct device *dev);
    ...
};
```

resource一般用来表示硬件资源，包括内存，中断等：
```c
struct resource {
    /* 起始地址 */
    resource_size_t start;
    /* 结束地址; size = end - start + 1 */
    resource_size_t end;

    const char *name;
    unsigned long flags;
    struct resource *parent, *sibling, *child;
};
```

flags常见有如下取值：
```c
/* PCI/ISA I/O ports */
#define IORESOURCE_IO       0x00000100

#define IORESOURCE_MEM      0x00000200

/* Register offsets */
#define IORESOURCE_REG      0x00000300

#define IORESOURCE_IRQ      0x00000400
#define IORESOURCE_DMA      0x00000800
#define IORESOURCE_BUS      0x00001000
```

注册platform_device：
```c
int platform_device_register(struct platform_device *);
```

注销platform_device：
```c
void platform_device_unregister(struct platform_device *);
```

platform_device有两种注册方式，一种是手动注册，开发者可自由定义platform_device，填充其成员后发起platform_device_register；另一种是自动注册，由系统初始化时检索设备树节点，自动调用platform_device_register。即：
```
1)arch/arm/mach-xxx下建立对应板层文件, 定义和初始化struct platform_device结构体(填充成员struct resource, release函数指针等);

2) 设备树device_node解析, 将以下几类节点转化为platform_device:
    a) 根节点下含有compatible属性, 且status属性为"okay"的子节点; 根节点的孙节点不会被转化, 除非满足b, c, d中的其中一个;
    b) compatible属性为"simple-bus", 或"simple-mfd", 或"isa"的节点, 其对应的子节点会被转化为platform_device (子节点必须要含有compatible属性, 且status属性为"okay");
    c) 含有条件b所述compatible属性的节点x: 如果其子节点y也含有这些compatible, 将引起递归调用, 使孙节点z也转化;如果没有, 孙节点z需由子节点y的probe函数来主动发起转化(需以子节点y作为parent, 触发条件a), 比如usb; 也可能不发起转化, 比如spi;
    d) spi和i2c节点, 就是满足条件b的节点x下两类特殊子节点; 根据条件b, 它们作为子节点会被转化为platform_device;根据条件c, spi和i2c可主动选择子节点是否也转化: 因为子节点要挂接在SPI总线和I2C总线上, 将自由转化为spi_device和i2c_client, 而不是platform_device.
```

重点看一下设备树节点转化方式。
内核初始化时，从start_kernel函数最终调用rest_init，rest_init将创建两个内核线程，一个叫kernel_init，另一个叫kthreadd。kernel_init又将调用kernel_init_freeable，流程如下：
```c
start_kernel();
    ---> rest_init();
        ---> kernel_thread(kernel_init, NULL, CLONE_FS);

kernel_init(void *unused)
    ---> kernel_init_freeable();
        ---> do_basic_setup();
            ---> do_initcalls();
```

对于do_initcalls，我们之前在“隐式调用”那一节已经提过。
```c
/* init/main.c */

static void __init do_initcalls(void)
{
    int level;

    /* initcall_levels数组长度为9 */
    for (level = 0; level < ARRAY_SIZE(initcall_levels) - 1; level++)
        do_initcall_level(level);
}

/* 其中: */
static void __init do_initcall_level(int level)
{
    initcall_t *fn;

    /* 执行当前段中的每一个函数 */
    for (fn = initcall_levels[level]; fn < initcall_levels[level+1]; fn++)
        do_one_initcall(*fn);
}
```

initcall_levels[9]的其中一个段，存放的是arch_initcall：
```c
/* <linux/init.h> */

#define __define_initcall(fn, id) \
    static initcall_t __initcall_##fn##id __used \
    __attribute__((__section__(".initcall" #id ".init"))) = fn;

#define arch_initcall(fn)       __define_initcall(fn, 3)
#define arch_initcall_sync(fn)  __define_initcall(fn, 3s)
```

在“driver_of/platform.c”中则有这么一段代码：
```c
#ifndef CONFIG_PPC
static int __init of_platform_default_populate_init(void)
{
    struct device_node *node;

    if (!of_have_populated_dt())
        return -ENODEV;

    /*
     * Handle ramoops explicitly, since it is inside /reserved-memory,
     * which lacks a "compatible" property.
     */
    node = of_find_node_by_path("/reserved-memory");
    if (node) {
        node = of_find_compatible_node(node, NULL, "ramoops");
        if (node)
            of_platform_device_create(node, NULL, NULL);
    }

    /* Populate everything else. */
    of_platform_default_populate(NULL, NULL, NULL);

    return 0;
}

arch_initcall_sync(of_platform_default_populate_init);
#endif
```

是的，of_platform_default_populate_init存放于段“.initcall.3s.init”中，系统初始化时由do_initcalls函数进行调用。这里of_platform_default_populate函数即用于转化设备树节点为platform_device，不过它也只是调用一个别的函数：
```c
/* driver_of/platform.c */

int of_platform_default_populate(struct device_node *root,
                 const struct of_dev_auxdata *lookup,
                 struct device *parent)
{
    return of_platform_populate(root, of_default_bus_match_table, lookup,
                    parent);
}

/* 其中: */
const struct of_device_id of_default_bus_match_table[] = {
    { .compatible = "simple-bus", },
    { .compatible = "simple-mfd", },
    { .compatible = "isa", },

#ifdef CONFIG_ARM_AMBA
    { .compatible = "arm,amba-bus", },
#endif

    {} /* Empty terminated list */
};

int of_platform_populate(struct device_node *root,
            const struct of_device_id *matches,
            const struct of_dev_auxdata *lookup,
            struct device *parent)
{
    struct device_node *child;
    int rc = 0;

    root = root ? of_node_get(root) : of_find_node_by_path("/");
    if (!root)
        return -EINVAL;

    /*!
     * 从"/"根节点开始, 转化各个子节点为platform_device;
     * 1. 正常情况下, 只有根节点的下一级带compatible的节点才能转化, 下下级不可以转;
     * 2. 但如果根节点的下级节点, compatible属性是matches其中一个, 那么:
     *      这个下级节点的下级节点, 如果带有compatible属性, 也可以转;
     *      然后递归: 如果下下级节点也满足matches, 则惠及子孙万代...
     */
    for_each_child_of_node(root, child) {
        rc = of_platform_bus_create(child, matches, lookup, parent, true);
        if (rc) {
            of_node_put(child);
            break;
        }
    }
    of_node_set_flag(root, OF_POPULATED_BUS);

    of_node_put(root);
    return rc;
}
```

of_platform_bus_create是我们的核心函数，就是它负责转化工作：
```c
of_platform_bus_create(child, matches, lookup, parent, true);
    ---> dev = of_platform_device_create_pdata(bus, bus_id, platform_data, parent);
        ---> dev = of_device_alloc(np, bus_id, parent);
        ---> of_device_add(dev);
```

of_device_alloc用于创建并返回一个platform_device，即上述代码的dev变量。这个函数十分重要，需要我们观其全貌：
```c
struct platform_device *of_device_alloc(struct device_node *np,
                            const char *bus_id, struct device *parent)
{
    struct platform_device *dev;
    int rc, i, num_reg = 0, num_irq;
    struct resource *res, temp_res;

    /* 创建一个platform_device */
    dev = platform_device_alloc("", -1);
    if (!dev)
        return NULL;

    /* 计算有多少组reg属性值, 一组reg属性(地址 + 长度)对应一个resources结构体 */
    while (of_address_to_resource(np, num_reg, &temp_res) == 0)
        num_reg++;
    /* 计算有多少个interrupts属性值, 一组irq属性也对应一个resources结构体 */
    num_irq = of_irq_count(np);

    /* Populate the resource table */
    if (num_irq || num_reg) {
        /* 为reg属性和interrupts属性申请分配resources数组 */
        res = kzalloc(sizeof(*res) * (num_irq + num_reg), GFP_KERNEL);
        if (!res) {
            platform_device_put(dev);
            return NULL;
        }

        /* 长度 */
        dev->num_resources = num_reg + num_irq;
        dev->resource = res;
        for (i = 0; i < num_reg; i++, res++) {
            /* reg属性逐组解析到resources */
            rc = of_address_to_resource(np, i, res);
            WARN_ON(rc);
        }

        /* 中断信息解析到resources */
        if (of_irq_to_resource_table(np, res, num_irq) != num_irq)
            pr_debug("not all legacy IRQ resources mapped for %s\n",
                 np->name);
    }

    /* 保存设备树节点信息 */
    dev->dev.of_node = of_node_get(np);
    dev->dev.fwnode = &np->fwnode;
    dev->dev.parent = parent ? : &platform_bus;

    if (bus_id)
        dev_set_name(&dev->dev, "%s", bus_id);
    else
        of_device_make_bus_id(&dev->dev);

    return dev;
}
```

这样就将reg属性和中断属性都保存到了platform_device::resource成员中，以后可通过操作platform_device结构体获得它们。

##### 1.5.2. platform_driver
直接看定义：
```c
struct platform_driver {
    int (*probe)(struct platform_device *);
    int (*remove)(struct platform_device *);
    void (*shutdown)(struct platform_device *);
    int (*suspend)(struct platform_device *, pm_message_t state);
    int (*resume)(struct platform_device *);
    struct device_driver driver;
    const struct platform_device_id *id_table;
    bool prevent_deferred_probe;
};
```

其中：
```c
struct platform_device_id {
    char name[20];
    kernel_ulong_t driver_data;
};

struct device_driver {
    const char  *name;
    struct bus_type *bus;

    struct module *owner;
    /* used for built-in modules */
    const char  *mod_name;

    /* disables bind/unbind via sysfs */
    bool suppress_bind_attrs;

    const struct of_device_id  *of_match_table;
    const struct acpi_device_id  *acpi_match_table;

    int (*probe) (struct device *dev);
    int (*remove) (struct device *dev);
    void (*shutdown) (struct device *dev);
    int (*suspend) (struct device *dev, pm_message_t state);
    int (*resume) (struct device *dev);
    const struct attribute_group **groups;

    const struct dev_pm_ops *pm;

    struct driver_private *p;
};

struct of_device_id {
    char  name[32];
    char  type[32];
    char  compatible[128];
    const void *data;
};
```

shell命令“ls /sys/bus/platform/drivers”，可以查看所有的platform_driver。
注册platform_driver：
```c
int __platform_driver_register(struct platform_driver *, struct module *);

#define platform_driver_register(drv)   \
                __platform_driver_register(drv, THIS_MODULE)
```

注销platform_driver：
```c
void platform_driver_unregister(struct platform_driver *);
```

##### 1.5.3. 总线-设备-驱动匹配
先看一个platform总线的定义，重点是其中的platform_match函数（match成员）：
```c
struct bus_type platform_bus_type = {
    .name           = "platform",
    .dev_groups     = platform_dev_groups,
    .match          = platform_match,
    .uevent         = platform_uevent,
    .pm             = &platform_dev_pm_ops,
};
EXPORT_SYMBOL_GPL(platform_bus_type);
```

bus_type部分定义如下：
```c
struct bus_type {
    const char  *name;
    const char  *dev_name;
    struct device  *dev_root;

    /* use dev_groups instead */
    struct device_attribute  *dev_attrs;
    ...

    int (*match)(struct device *dev, struct device_driver *drv);
    int (*uevent)(struct device *dev, struct kobj_uevent_env *env);
    int (*probe)(struct device *dev);
    int (*remove)(struct device *dev);
    void (*shutdown)(struct device *dev);

    ...

    int (*suspend)(struct device *dev, pm_message_t state);
    int (*resume)(struct device *dev);

    const struct dev_pm_ops *pm;
    ...

    struct subsys_private *p;
    ...
};
```

其中：
```c
struct subsys_private {
    struct kset subsys;
    struct kset *devices_kset;
    struct list_head interfaces;
    struct mutex mutex;

    struct kset *drivers_kset;
    struct klist klist_devices;                             /* 设备注册后挂接到此 */
    struct klist klist_drivers;                             /* 驱动注册后挂接到此 */
    struct blocking_notifier_head bus_notifier;
    unsigned int drivers_autoprobe:1;
    struct bus_type *bus;

    struct kset glue_dirs;
    struct class *class;
};
```

这里简单梳理一下流程：
```
1)内核中使用struct bus_type定义了一个platform_bus_type全局变量, 作为platform总线的通用接口;

2)platform_bus_type只初始化部分成员, 剩余成员在platform_bus_init中调用: bus_register(&platform_bus_type)继续补充;

3) struct subsys_private *priv = kzalloc(sizeof(struct subsys_private), GFP_KERNEL);
   priv->drivers_autoprobe = 1;
   klist_init(&priv->klist_devices, klist_devices_get, klist_devices_put);
   klist_init(&priv->klist_drivers, NULL, NULL);
   以上函数在bus_register函数中依次调用, 完成subsys_private结构体初始化, 包括设备链表klist_devices, 驱动链表klist_drivers
```

有新设备注册：
```c
platform_device_register(pdev) (drivers/base/platform.c)
---> platform_device_add(pdev) (drivers/base/platform.c)
    ---> pdev->dev.bus = &platform_bus_type; (drivers/base/platform.c)
    ---> device_add(&pdev->dev);
        ---> bus_add_device(dev); (drivers/base/core.c)
            ---> klist_add_tail(&dev->p->knode_bus, &bus->p->klist_devices); (drivers/base/bus.c)
        ---> bus_probe_device(dev); (drivers/base/core.c)
            ---> device_attach(dev); (drivers/base/bus.c)
                ---> bus_for_each_drv(dev->bus, NULL, dev, __device_attach); (drivers/base/dd.c)
                    ---> while ((drv = next_driver(&i)) && !error)  (drivers/base/bus.c)
                        ---> drv_priv = container_of(n, struct driver_private, knode_bus) (drivers/base/bus.c)
                        ---> return drv_priv->driver;
                    ---> error = __device_attach(drv, data); (drivers/base/bus.c)
                        ---> driver_match_device(drv, dev); (drivers/base/dd.c)
                            ---> drv->bus->match   platform_match(drv, dev); (drivers/base/base.h)
                                ---> (platform_match函数留在后面分析)
                        ---> driver_probe_device(drv, dev); (drivers/base/dd.c)
                            ---> really_probe(drv, dev); (drivers/base/dd.c)
                                ---> dev->bus->probe   未定义
                                ---> drv->probe   drv->probe(dev); (执行驱动程序的probe函数)
```

platform_device注册，本质是将其下的device成员挂接到全局设备链表bus->p->klist_devices中，然后从它的同级别链表bus->p->klist_drivers从逐一取出驱动结构device_driver，根据platform_match函数定义的规则进行名字或节点类型的比较，当双方一致时即匹配成功。每一个驱动可以与多个platform_device进行匹配，而每一个platform_device只能对应唯一的platform_driver。

注册新驱动的方式与platform_device类似：
```c
platform_driver_register(drv); (include/linux/platform_device.h)
---> __platform_driver_register(drv, THIS_MODULE); (drivers/base/platform.c)
    ---> drv->driver.bus = &platform_bus_type; (drivers/base/platform.c)
    ---> drv->driver.probe = platform_drv_probe;
    ---> drv->driver.remove = platform_drv_remove;
    ---> drv->driver.shutdown = platform_drv_shutdown;
    ---> driver_register(&drv->driver);
        ---> bus_add_driver(drv); (drivers/base/driver.c)
            ---> klist_add_tail(&priv->knode_bus, &bus->p->klist_drivers); (drivers/base/bus.c)
            ---> driver_attach(drv);
                ---> bus_for_each_dev(drv->bus, NULL, drv, __driver_attach); (drivers/base/dd.c)
                    ---> while ((dev = next_device(&i)) && !error) (drivers/base/bus.c)
                    --->    error = __driver_attach(dev, data);
                        ---> driver_match_device(drv, dev)); (drivers/base/dd.c)
                            ---> ...
                        ---> driver_probe_device(drv, dev); (drivers/base/dd.c)
                            ---> really_probe(dev, drv); (drivers/base/dd.c)
                                ---> ...
```

注册设备和注册驱动，终极都是调用really_probe，然后调用drv->probe(dev)。
从上述流程可知，所谓platform_device注册，本质是：
```c
klist_add_tail(&dev->p->knode_bus, &bus->p->klist_devices);
```

而platform_driver：
```c
klist_add_tail(&priv->knode_bus, &bus->p->klist_drivers);
```

即挂接platform_device::dev::p::knode_bus成员到platform总线的全局链表platform_bus_type.p->klist_devices；
而挂接platform_driver::driver::p::knode_bus成员到总线的另一个全局链表platform_bus_type.p->klist_drivers。
对于总线来说，成员p是一个“struct subsys_private”类型，在本小节的开头已列出它的定义；对于设备来说，p是一个“struct device_private”类型，初始化时也会将device结构体指针保存给p->device；而对于驱动，p又是一个“struct driver_private”类型，初始化时也会将device_driver结构体指针保存给p->driver。新注册的设备、驱动的p->knode_bus成员会分别插入到两个全局链表的尾部，以后通过knode_bus这个地址，便可从全局链表中反推出device_private和driver_private结构体地址（本质是利用container_of），然后取出p->device和p->driver，便能得到device和device_driver结构体了。这一整个操作被封装成了两个函数：next_device和next_driver。比如next_device是这么写的：
```c
static struct device *next_device(struct klist_iter *i)
{
    /* i用于记录当前已取到全局链表的哪一个链表项 */
    /* 从全局链表中获得当前的knode_bus (knode_bus的类型就是struct klist_node) */
    struct klist_node *n = klist_next(i);
    struct device *dev = NULL;
    struct device_private *dev_prv;

    if (n) {
        /* dev_prv = container_of(n, struct device_private, knode_bus) */
        dev_prv = to_device_private_bus(n);
        dev = dev_prv->device;
    }
    return dev;
}
```

获得device和device_driver之后，比较两个结构体中的内容，判断是否门当户对。之前我们有一个函数没有展开，那就是platform_match(drv, dev)，它的内容为：
```c
static int platform_match(struct device *dev, struct device_driver *drv)
{
    /* 通过device和device_driver反推得到platform_device和platform_driver */
    struct platform_device *pdev = to_platform_device(dev);
    struct platform_driver *pdrv = to_platform_driver(drv);

    /* When driver_override is set, only bind to the matching driver */
    if (pdev->driver_override)
        return !strcmp(pdev->driver_override, drv->name);

    /* Attempt an OF style match first: of_device_id */
    if (of_driver_match_device(dev, drv))
        return 1;

    /* Then try ACPI style match */
    if (acpi_driver_match_device(dev, drv))
        return 1;

    /* Then try to match against the id table */
    if (pdrv->id_table)
        return platform_match_id(pdrv->id_table, pdev) != NULL;

    /* fall-back to driver name match */
    return (strcmp(pdev->name, drv->name) == 0);
}
```

观察函数也可以知道设备-驱动匹配的几种方式了，按照优先级分别是：driver_override、of_device_id、id_table、name。

-----------------------------------------------------------------------------
#### 1.6. devm
    （敬请期待）

-----------------------------------------------------------------------------
#### 1.7. 内核线程
##### 1.7.1. 工作队列
工作队列，其实就是单独定义一个内核线程，用于处理各种杂活。一些线程不愿意处理的事务，或者是有快进快出需求的中断或高优先级的线程，无法在短时间内搞定所有的工作，就只能托管给其它值得信任的伙伴，帮忙处理。工作队列由此而生。
内核中使用work_struct表示一个工作，这些工作组成了一个工作队列（struct workqueue_struct）, 而内核又将以一个工作者线程（struct worker）来处理一个工作队列。
work_struct定义如下：
```c
/* <include/linux/workqueue.h> */
typedef void (*work_func_t)(struct work_struct *work);

struct work_struct {
    atomic_long_t data;
    struct list_head entry;
    work_func_t func;
};
```

每个工作通过work->entry这个链表项进行连接，并挂接到工作队列中，工作者线程将以循环方式取出工作队列中的每一个work，并执行其中的work->func函数。work->entry只有在启动队列时才会挂接到工作队列，当func执行完毕后，会自动从工作队列中删除，当下一次启动时再插回去。
最常用的全局工作队列链表是system_wq，使用schedule_work函数可以直接添加进去：
```c
struct workqueue_struct *system_wq;

/* 启动队列(将work插入到全局链表system_wq中) */
static inline bool schedule_work(struct work_struct *work)
{
    /* 将工作项work添加到工作队列system_wq中 */
    return queue_work(system_wq, work);
}
```

工作队列由工作者线程处理，一般不需要我们新增；主要是work的构建。以下接口用于定义一个工作：
```c
#define __INIT_WORK(_work, _func, _onstack)    \
    do {                                            \
        __init_work((_work), _onstack);    \
        (_work)->data = (atomic_long_t) WORK_DATA_INIT(); \
        INIT_LIST_HEAD(&(_work)->entry);   \
        (_work)->func = (_func);    \
    } while (0)

#define INIT_WORK(_work, _func)         __INIT_WORK((_work), (_func), 0)

#define __WORK_INITIALIZER(n, f) {     \
    .data = WORK_DATA_STATIC_INIT(),    \
    .entry = { &(n).entry, &(n).entry },    \
    .func = (f),       \
    __WORK_INIT_LOCKDEP_MAP(#n, &(n))    \
}    
#define DECLARE_WORK(n, f)      \
    struct work_struct n = __WORK_INITIALIZER(n, f)
```

-----------------------------------------------------------------------------
#### 1.8. 内核调试
    （敬请期待）

-----------------------------------------------------------------------------
### 2. 驱动模块
#### 2.1. 时钟
每个芯片必有时钟，时钟是芯片的心跳，也是各类外设接口的时钟源；内核中为clock制定了一个框架：CCF，也即Common Clock Framework。
通过配置：
CONFIG_COMMON_CLK，CONFIG_CLKDEV_LOOKUP，CONFIG_HAVE_CLK_PREPARE，CONFIG_COMMON_CLK_DEBUG来开启它。
时钟包括如下要素：时钟源（晶振），倍频器（pll），分频器（div），复用（mux），使能开关（gate），分散在以下文件中：
```c
时钟使能: 
drivers/clk/clk-gate.c

时钟分频: 
drivers/clk/clk-divider.c, drivers/clk/clk-fractional-divider.c

时钟复用: 
drivers/clk/clk-mux.c
```

在设备树中有两类时钟节点，举个例子：
1）CPU内置时钟源
```c
ckil: clock@0 {
    compatible = "fixed-clock";
    reg = <0>;
    #clock-cells = <0>;
    clock-frequency = <32768>;
    clock-output-names = "ckil";
};

/* 外部24M晶振源 */
osc: clock@1 {
    compatible = "fixed-clock";
    reg = <1>;
    #clock-cells = <0>;
    clock-frequency = <24000000>;
    clock-output-names = "osc";
};
```

这两个节点很明显都是给CPU提供时钟的来源，一个是32.768 KHz，一个是24 MHz，都拥有3个共同属性：#clock-cells，clock-frequency，clock-output-names。“fixed-clock”表示固定时钟, “drivers/clk/clk-fixed-rate.c”将处理此节点。

2）CPU节点
```c
cpu0: cpu@0 {
    compatible = "arm,cortex-a7";
    device_type = "cpu";
    reg = <0>;
    clock-latency = <61036>; /* two CLK32 periods */
    ...
    clocks = <&clks IMX6UL_CLK_ARM>,
            <&clks IMX6UL_CLK_PLL2_BUS>,
            <&clks IMX6UL_CLK_PLL2_PFD2>,
            <&clks IMX6UL_CA7_SECONDARY_SEL>,
            <&clks IMX6UL_CLK_STEP>,
            <&clks IMX6UL_CLK_PLL1_SW>,
            <&clks IMX6UL_CLK_PLL1_SYS>,
            <&clks IMX6UL_PLL1_BYPASS>,
            <&clks IMX6UL_CLK_PLL1>,
            <&clks IMX6UL_PLL1_BYPASS_SRC>,
            <&clks IMX6UL_CLK_OSC>;
    clock-names = "arm", "pll2_bus",  "pll2_pfd2_396m", "secondary_sel", 
                "step", "pll1_sw", "pll1_sys", "pll1_bypass", "pll1", 
                "pll1_bypass_src", "osc";
};

/* 串口节点 */
uart1: serial@02020000 {
    compatible = "fsl,imx6ul-uart",
                "fsl,imx6q-uart", "fsl,imx21-uart";
    reg = <0x02020000 0x4000>;
    interrupts = <GIC_SPI 26 IRQ_TYPE_LEVEL_HIGH>;
    clocks = <&clks IMX6UL_CLK_UART1_IPG>,
            <&clks IMX6UL_CLK_UART1_SERIAL>;
    clock-names = "ipg", "per";
    status = "disabled";
};
```

这是一个imx6ull芯片的设备树节点，权当举例；对于CPU和串口，显然都是时钟的使用者，也叫消费者；这两副节点也有共同属性：clocks和clock-names。后者对应前者的各个配置，比如ipg，就对应<&clks IMX6UL_CLK_UART1_IPG>。
将时钟源称为clock-provider，将时钟使用者称为clock-consumer；通过分辨是否有#clock-cells属性或clocks属性，即可区分二者。再来，对于clocks = <&clks IMX6UL_CLK_UART1_IPG>，&clks可在imx6ull.dtsi中找到该节点：
```c
clks: ccm@020c4000 {
    compatible = "fsl,imx6ul-ccm";
    reg = <0x020c4000 0x4000>;
    interrupts = <GIC_SPI 87 IRQ_TYPE_LEVEL_HIGH>,
                <GIC_SPI 88 IRQ_TYPE_LEVEL_HIGH>;
    #clock-cells = <1>;
    clocks = <&ckil>, <&osc>, <&ipp_di0>, <&ipp_di1>;
    clock-names = "ckil", "osc", "ipp_di0", "ipp_di1";
};
```

imx6ull有两个时钟基地址，一个是ccm（0x020C4000），另一个是anatop（0x020c8000）。前者主宰时钟的控制（CCR），状态（CSR），分频（CCDR），复用（CxCMR）， 开关（CCGR：CCM Clock Gate Register），是各个外设的时钟配置寄存器；后者掌管倍频器PLL，是时钟总体频率的配置寄存器。PLL将在内核启动时完成所有寄存器的初始化，包括PLL_ARM，PLL_SYS。对于imx6ull，详见“arch/arm/mach-imx/clk-imx6ul.c”。
所以anatop设置了系统时钟频率（可查看芯片手册时钟树），此后不再重复配置。
内核按照IMX6UL_CLK_DUMMY ~ IMX6UL_CLK_END（宏，表示0~236）构建了一个clks数组，设备树clocks属性的&clks可以找到该数组，而IMX6UL_CLK_UART1_IPG就表示clks[IMX6UL_CLK_UART1_IPG]。全局数组clks通过imx6ul_clocks_init函数完成创建和初始化，包括anatop、ccm，全部放在clks数组中；clks数组是一个clk结构体类型：
```c
/* drivers/clk/clk.c */

struct clk {
    /* 通过clk_get获得的clk, core成员与clk_hw->core成员为同一个 */
    struct clk_core     *core;
    /* device->id */
    const char         *dev_id;
    /* 设备树节点中的clock-names */
    const char         *con_id;
    unsigned long       min_rate;
    /* 通常为0xffffffff */
    unsigned long       max_rate;
    /* clk链表, 将挂接在core->clks链表中: hlist_add_head */
    struct hlist_node   clks_node;
};
```

而数组用来存储各个clks地址：
```c
/* <arch/arm/mach-imx/clk-imx6ul.c> */

static struct clk *clks[IMX6UL_CLK_END];

/* clk_data变量包含两个成员: **clks和clk_num, 表示clks数组地址, 以及它的个数 */
static struct clk_onecell_data clk_data;
```

imx6ul_clocks_init通过设备树的compatible属性匹配调用，在系统初始化时执行。看CLK_OF_DECLARE所指向的compatible属性名便可知。
```c
/* arch/arm/mach-imx/clk-imx6ul.c */

static void __init imx6ul_clocks_init(struct device_node *ccm_node)
{
    ...
    np = of_find_compatible_node(NULL, NULL, "fsl,imx6ul-anatop");
    base = of_iomap(np, 0);
    ...

    /* 创建各种clk, 包括倍频, 复用, 固定时钟源, 开关gate, ... */
    /* 操作的是anatop时钟基地址base */
    clks[...] = imx_xxxx("name", "parent", base + offset, ...);
    ...

    /* 切换为ccm */
    np = ccm_node;
    base = of_iomap(np, 0);
    ...

    /* 创建各种clk, 包括各种外设的clk */
    /* 操作的是ccm时钟基地址base */
    clks[...] = imx_xxxx("name", "parent", base + offset, ...);
    ...

    clk_data.clks = clks;
    clk_data.clk_num = ARRAY_SIZE(clks);

    /*!
     * @brief   注册为clock-provider
     * @param   np: ccm设备树节点
     * @param   clk_src_get: 获取clks数组中某一项: return clk_data->clks[idx]; 
     *                 其中idx = 0 ~ (IMX6UL_CLK_END - 1), 
     *                 由clocks属性的第2项得到(第1项是&clks)
     * @param   data: clk_onecell_data, 用于获取clks[idx]
     * @note    函数内部将分配和初始化一个struct of_clk_provider结构体, 
     *                 并插入到全局链表of_clk_providers中; 
     *                 以后clk_get函数将根据此链表获得clk_data
     */
    of_clk_add_provider(np, of_clk_src_onecell_get, &clk_data);
    ...
}
CLK_OF_DECLARE(imx6ul, "fsl,imx6ul-ccm", imx6ul_clocks_init);
```

其实clk结构体并不能代表一个clock，因为它的各个成员大多无关紧要；一般我们希望修改时钟频率、或打开/关闭时钟，不是依靠clk，而是它的的核心成员core指针，但core指针也跟硬件联系不大，而是要依靠core的成员hw指针。且看下一节。

##### 2.1.1. clk_hw
clk结构下有一个clk_core类型的成员core指针，而core结构下还有一个clk_hw类型的成员hw指针。内核使用clk_register创建并注册一个clk：struct clk *clk_register(struct device *dev, struct clk_hw *hw)，其中一个参数也是hw；此函数将拷贝hw->init的内容搬迁至clk_core结构体中，包括clk_ops，最终创建并返回hw->clk。所以，虽然hw是clk某个成员的成员，但其实clk来源于hw，只不过中间都是指针传递，可以方便我们快速检索罢了。
clk_register函数的具体用法可参考“drivers/clk/clk-fixed-rate.c”， 或者“drivers/clk/clk-gate.c”，又或者复用和分频，这些时钟模块会将clk_register二次封装，如：
```
固定时钟:   clk_register_fixed_rate_with_accuracy
分频器:     _register_divider
开关:       clk_register_gate
时钟复用:   clk_register_mux_table
...
```

就称它们为时钟模块注册函数好了。
一个clk_hw的结构如下：
```c
/* include/linux/clk-provider.h */
struct clk_hw {
    struct clk_core         *core;
    struct clk              *clk;
    const struct clk_init_data *init;
};

/* 其中: */
struct clk_init_data {
    const char              *name;
    const struct clk_ops    *ops;
    const char              **parent_names;
    u8                      num_parents;
    unsigned long           flags;
};
```

clk_init_data仅是一个中间的临时变量，它会在各时钟模块注册函数中定义（也就是一个局部变量，负责参数传递下一级，非永久性），当时钟初始化函数调用imx_xxxx时，对应的模块函数，比如clk_register_gate（gate：时钟开关）将被调用，简单看一下：
```c
/* linux/clk-provider.h */
struct clk_gate {
    struct clk_hw hw;
    void __iomem  *reg;
    u8          bit_idx;
    u8          flags;
    spinlock_t  *lock;
};

/* drivers/clk/clk-gate.c */
/* 真正用于控制时钟硬件的接口, 负责打开/关闭时钟; 而非使用clk、clk_core结构体控制 */
const struct clk_ops clk_gate_ops = {
    .enable = clk_gate_enable,
    .disable = clk_gate_disable,
    .is_enabled = clk_gate_is_enabled,
};
EXPORT_SYMBOL_GPL(clk_gate_ops);

struct clk *clk_register_gate(struct device *dev, const char *name, 
                            const char *parent_name, unsigned long flags,
                            void __iomem *reg, u8 bit_idx, u8 clk_gate_flags, 
                            spinlock_t *lock)
{
    struct clk_gate *gate;
    struct clk *clk;
    /* 临时变量, 传递给hw->init */
    struct clk_init_data init;
    ...

    /* allocate the gate */
    gate = kzalloc(sizeof(struct clk_gate), GFP_KERNEL);
    ...

    /* 初始化init */
    init.name = name;
    init.ops = &clk_gate_ops;
    ...

    /* struct clk_gate assignments */
    /* 时钟地址保存于此, 对于imx6ull, 即寄存器ccgr0 ~ 6的地址 */
    gate->reg = reg;
    /* 当前外设时钟使能位的位置, ccgr寄存器每两个bit控制一个时钟开关 */
    gate->bit_idx = bit_idx;
    gate->flags = clk_gate_flags;
    gate->lock = lock;
    gate->hw.init = &init;

    /*!
     * clk_hw来自于gate结构体, 而clk_hw也作为clk_core的指针成员;
     * 得到clk结构体, 可得到clk_core, 继而得到clk_hw, 再反算出clk_gate;
     * 得到clk_core, 也能得到clk_ops (clk_gate_ops), 从而控制时钟
     */
    clk = clk_register(dev, &gate->hw);
    ...

    return clk;
}
EXPORT_SYMBOL_GPL(clk_register_gate);
```

clk_gate才是真正可以控制硬件的结构，因为它保存了时钟寄存器的地址reg，保存了使能位的偏移bit_idx，就连clk_hw也是clk_gate的一个真正的成员，而不是指针。故当我们需要打开一个时钟时，可以先获得一个clk结构体，进行如下调用：
```c
clk->core->ops->enable(clk->core->hw);
```

即调用clk_gate_ops.enable ---> clk_gate_enable，后者根据传入的hw指针，利用内核container_of反推出clk_gate的地址，从而获得时钟寄存器gate->reg，以及偏移位bit_idx，然后将寄存器的值取出置位便可。一个简单的例子可以这样写：
```c
static int clk_gate_enable(struct clk_hw *hw)
{
    struct clk_gate *gate = to_clk_gate(hw);
    unsigned long flags;
    u32 reg;

    if (gate->lock)
        spin_lock_irqsave(gate->lock, flags);

    reg = readl(gate->reg);
    reg |= (1UL << gate->bit_idx);
    writel(reg, gate->reg);

    if (gate->lock)
        spin_unlock_irqrestore(gate->lock, flags);
}
```

##### 2.1.2. clk
clk结构体在上一节已经有所介绍，还有一个clk_core，已是未见其人，先闻其声。它的结构如下：
```c
struct clk_core {
    const char          *name;
    const struct clk_ops    *ops;
    struct clk_hw       *hw;
    struct module       *owner;
    struct clk_core     *parent;
    const char          **parent_names;
    struct clk_core     **parents;
    u8                  num_parents;
    u8                  new_parent_index;

    /* 时钟频率 */
    unsigned long       rate;                           
    unsigned long       req_rate;
    unsigned long       new_rate;
    struct clk_core     *new_parent;
    struct clk_core     *new_child;
    unsigned long       flags;
    unsigned int        enable_count;
    unsigned int        prepare_count;
    unsigned long       accuracy;
    int                 phase;
    struct hlist_head   children;
    struct hlist_node   child_node;
    struct hlist_node   debug_node;

    /* struct clk链表头, 同一个core的各个clk被挂接于此 */
    struct hlist_head   clks;
    unsigned int        notifier_count;

    struct kref         ref;
};
```

确确实实有一个hw指针，和一个ops函数接口。clk_ops由clk_register的时候传递得来，可能来自clk_gate，也可能来自clk_mux，或者其他。如果是clk_gate，那ops往下调用的就是clk_gate_ops；如果是clk_mux，那ops往下调用的就是clk_mux_ops。
```c
struct clk_ops {
    int  (*prepare)(struct clk_hw *hw);
    void (*unprepare)(struct clk_hw *hw);
    int  (*is_prepared)(struct clk_hw *hw);
    void (*unprepare_unused)(struct clk_hw *hw);
    int  (*enable)(struct clk_hw *hw);
    void (*disable)(struct clk_hw *hw);
    int  (*is_enabled)(struct clk_hw *hw);
    void (*disable_unused)(struct clk_hw *hw);
    unsigned long (*recalc_rate)(struct clk_hw *hw, unsigned long parent_rate);
    long (*round_rate)(struct clk_hw *hw, unsigned long rate, 
                        unsigned long *parent_rate);

    long (*determine_rate)(struct clk_hw *hw, unsigned long rate, 
                        unsigned long min_rate, unsigned long max_rate, 
                        unsigned long *best_parent_rate, 
                        struct clk_hw **best_parent_hw);
    
    int  (*set_parent)(struct clk_hw *hw, u8 index);
    u8   (*get_parent)(struct clk_hw *hw);
    int  (*set_rate)(struct clk_hw *hw, 
                        unsigned long rate, unsigned long parent_rate);
    int  (*set_rate_and_parent)(struct clk_hw *hw, 
                        unsigned long rate, unsigned long parent_rate, u8 index);
                        
    unsigned long (*recalc_accuracy)(struct clk_hw *hw, 
                        unsigned long parent_accuracy);
                        
    int  (*get_phase)(struct clk_hw *hw);
    int  (*set_phase)(struct clk_hw *hw, int degrees);
    void (*init)(struct clk_hw *hw);
    int  (*debug_init)(struct clk_hw *hw, struct dentry *dentry);
};
```

函数成员看起来很多，用的时候其实只定义几个。每一个clk不一定都实现了enable，也不一定都实现了set_rate，其他函数成员也一样，都有可能为NULL；哪些函数有入口，取决它所关联的时钟模块，如clk_gate是一个时钟开关，就会有enable和disable的入口。clk_ops会定义在各个时钟模块的.c文件中，由芯片原厂提供。

CCF时钟系统常用如下API：
```c
/* drivers/clk/clkdev.c */

/*!
 * @brief 根据id名称获取clk, 本质是通过clock-names检索
 * @param dev: &pdev->dev
 * @param id: clock-names, 如"ipg"
 */
struct clk *clk_get(struct device *dev, const char *id);
/* 使能时钟, 调用clk->core->ops->enable, 不会睡眠 */
int clk_enable(struct clk *clk);
/* 禁止时钟, 调用clk->core->ops->disable, 不会睡眠 */
void clk_disable(struct clk *clk);
/* 获取时钟频率, return clk->core->rate */
unsigned long clk_get_rate(struct clk *clk);

void clk_put(struct clk *clk);
long clk_round_rate(struct clk *clk, unsigned long rate);
/* 设置时钟频率, 调用clk->core->ops->set_rate */
int clk_set_rate(struct clk *clk, unsigned long rate);
int clk_set_parent(struct clk *clk, struct clk *parent);
/* return clk->core->parent->hw->clk */
struct clk *clk_get_parent(struct clk *clk);
/* 时钟打开前的准备工作, 如pll启动 */
int clk_prepare(struct clk *clk);
void clk_unprepare(struct clk *clk);
/* clk_prepare + clk_enable, 可能会睡眠 */
int clk_prepare_enable(struct clk *clk);
/* clk_disable + clk_unprepare, 可能会睡眠 */
void clk_disable_unprepare(struct clk *clk);
```

关于clk_get，简单分析一下流程：
```c
clk_get(&pdev->dev, "ipg")
    ---> clk = __of_clk_get_by_name(dev->of_node, dev_id, con_id);
        ---> index = of_property_match_string(np, "clock-names", name);
        ---> clk = __of_clk_get(np, index, dev_id, name);
            ---> rc = of_parse_phandle_with_args(np, "clocks", "#clock-cells", index, &clkspec);
            ---> clk = __of_clk_get_from_provider(&clkspec, dev_id, con_id);
```

其中：
```c
struct clk *__of_clk_get_from_provider(struct of_phandle_args *clkspec, 
                                        const char *dev_id, const char *con_id)
{
    struct of_clk_provider *provider;
    struct clk *clk = ERR_PTR(-EPROBE_DEFER);

    ...
    /* 从全局链表of_clk_providers中依次比较节点地址, 找到时钟源 */
    /* 对于imx6ull, provider->node = of_find_node_by_name("/", "ccm") */
    list_for_each_entry(provider, &of_clk_providers, link) {
        if (provider->node == clkspec->np) {
            /*! 
             * 获取时钟源的clk, 最终调用clk_src_get, 
             * 返回provider->data->clks[clkspec->args[0]] 
             */
            clk = provider->get(clkspec, provider->data);
        }

        if (!IS_ERR(clk)) {
            /* 基于clk->core->hw创建一个新的clk, 本质为: clk->core = hw->core */
            clk = __clk_create_clk(__clk_get_hw(clk), dev_id, con_id);

            if (!IS_ERR(clk) && !__clk_get(clk)) {
                __clk_free_clk(clk);
                clk = ERR_PTR(-ENOENT);
            }

            break;
        }
    }
    ...

    return clk;
}
```

之前我们在imx6ul_clocks_init函数中知道，clks数组会作为全局变量clk_data的结构体成员，和回调函数of_clk_src_onecell_get一起注册为clock-provider。所谓注册，其实就是将它们两个添加到新构建的结构体 of_clk_provider中，并将后者挂接到全局链表of_clk_providers。
我们这里的__of_clk_get_from_provider函数，就是从这个全局链表中取出 of_clk_provider，然后得到函数of_clk_src_onecell_get（被provider->get函数调用），以及clk_data，再根据时钟名称“ipg”找到时钟对应的序号IMX6UL_CLK_IPG，从而获得clk_data.clks[IMX6UL_CLK_IPG]。即：
```c
clk = provider->data->clks[IMX6UL_CLK_IPG];
```

不过内核并不直接使用这样获得clk，而是再创建一个新的，并将旧clk的部分内容复制过去（最重要的是clk_core和clk_hw），然后将新clk插入到clk_core.clks链表中。
```c
struct clk *__clk_create_clk(struct clk_hw *hw, 
                            const char *dev_id, const char *con_id)
{
    struct clk *clk;
    ...

    clk = kzalloc(sizeof(*clk), GFP_KERNEL);
    if (!clk)
        return ERR_PTR(-ENOMEM);

    /* clk和hw共用同一个core */
    clk->core = hw->core;
    clk->dev_id = dev_id;
    clk->con_id = con_id;
    clk->max_rate = ULONG_MAX;

    clk_prepare_lock();
    /* clk插入到core的链表中 */
    hlist_add_head(&clk->clks_node, &hw->core->clks);
    clk_prepare_unlock();

    return clk;
}
```

关于hlist_add_head，首先要知道，hw是随着具体的时钟模块结构体创建的，比如clk_gate；hw->core则是在clk_register函数中创建。这里插入clks_node链表项到core->clks链表，其实就是挂接在了该时钟模块之下（如clk_gate）。

-----------------------------------------------------------------------------
#### 2.2. 调节器
设备树中一般有这种节点：
```c
regulators {
    compatible = "simple-bus";
    #address-cells = <1>;
    #size-cells = <0>;

    reg_sd1_vmmc: regulator@1 {
        compatible = "regulator-fixed";
        regulator-name = "VSD_3V3";
        regulator-min-microvolt = <3300000>;
        regulator-max-microvolt = <3300000>;
        gpio = <&gpio1 9 GPIO_ACTIVE_HIGH>;
        enable-active-high;
    };

    reg_gpio_dvfs: regulator-gpio {
        compatible = "regulator-gpio";
        pinctrl-names = "default";
        pinctrl-0 = <&pinctrl_dvfs>;
        regulator-min-microvolt = <1300000>;
        regulator-max-microvolt = <1400000>;
        regulator-name = "gpio_dvfs";
        regulator-type = "voltage";
        gpios = <&gpio5 3 GPIO_ACTIVE_HIGH>;
        states = <1300000 0x1 1400000 0x0>;
    };
};
```

reg_sd1_vmmc和reg_gpio_dvfs表示两个调压器。前者是一个固定调节器（“regulator-fixed”），注意到它的min和max是相等的，即电压幅值无法被调节，只能打开或关闭；GPIO1_9即用于控制电源开关，高电平有效。后者是一个可变调节器（“regulator-gpio”）， dvfs全称为“dynamic voltage and frequency scaling”（动态电压频率调整），调压范围在1300000 ~ 1400000之间。再来，reg_gpio_dvfs这里使用了一个GPIO5_3，结合dvfs的含义，可能这是要用GPIO5_3做一个PWM控制器。
现在应该清楚了，regulators节点下根本不是什么电源芯片，而是控制电源的一种手段， 可能是一个开关，或者PWM，或者通过i2c等通信协议去改变电源芯片的输出，本质就是一种“调节”方法。
还包括一些设置值，如开机时是否打开电源开关，调节器的类型（电压/电流)，可调节的范围，诸如此类。把它当成一个gpio节点就好了，普普通通的一个字符设备。

##### 2.2.1. regulator_config
前面的设备树节点中，min和max是一种约束条件，内核中也存在一个和电气约束有关的结构体：
```c
/* <include/linux/machine.h> */

struct regulation_constraints {
    /* The value of "regulator-name" */
    const char *name;

    /* The value of "regulator-min-microvolt", 最小输出电压 */
    int min_uV;
    /* The value of "regulator-max-microvolt", 最大输出电压 */
    int max_uV;
    /* The value of "regulator-microvolt-offset", 用于补偿电压下降 */
    int uV_offset;

    /* The value of "regulator-min-microamp", 最小输出电流 */
    int min_uA;
    /* The value of "regulator-max-microamp", 最大输出电流 */
    int max_uA;

    unsigned int valid_modes_mask;
    unsigned int valid_ops_mask;

    /* 输入电压, 一般是另一个regulator节点, 即"xxx-supply"属性值: phandle */
    int input_uV;

    /* regulator suspend states, 详见函数"of_get_regulation_constraints" */
    /* 系统处于磁盘模式时的调节器状态 */
    struct regulator_state state_disk;
    /* 系统处于内存模式时的调节器状态 */
    struct regulator_state state_mem;
    /* 系统处于待机模式时的调节器状态 */
    struct regulator_state state_standby;
    /* suspend state to set at init */
    suspend_state_t initial_state;

    /* 与"regulator-initial-mode"有关, 启动时设置的相关模式 */
    unsigned int initial_mode;

    /* The value of "regulator-ramp-delay", 若value为0, ramp_delay不会被赋值 */
    unsigned int ramp_delay;
    /* The value of "regulator-enable-ramp-delay" */
    unsigned int enable_time;

    /* = has "regulator-always-on" ? true : false, 系统启动后永不关闭 */
    unsigned always_on:1;
    /* = has "regulator-boot-on" ? true : false, bootloader或fireware使能标志 */
    unsigned boot_on:1;
    /* if min == max, apply_uV = true */
    unsigned apply_uV:1;
    /*!
     * The value of "regulator-ramp-delay", 
     * 若value为0, ramp_disable = true; 关闭ramp_delay 
     */
    unsigned ramp_disable:1;
};
```

valid_ops_mask有如下几种取值，可按位置多个：
```c
#define REGULATOR_CHANGE_VOLTAGE    0x1  /* if min_uV != max_uV */
#define REGULATOR_CHANGE_CURRENT    0x2  /* if min_uA != max_uA */
#define REGULATOR_CHANGE_MODE       0x4 
#define REGULATOR_CHANGE_STATUS     0x8  /* if !always_on */
#define REGULATOR_CHANGE_DRMS       0x10
#define REGULATOR_CHANGE_BYPASS     0x20 /* if has "regulator-allow-bypass" */
```

regulation_constraints自身又被嵌到另一个结构体中：
```c
struct regulator_init_data {
    /* 供电来源的名字, 没有输入源的话就置NULL */
    const char *supply_regulator;
    struct regulation_constraints constraints;

    /* consumer_supplies数组的个数 */
    int num_consumer_supplies;
    struct regulator_consumer_supply *consumer_supplies;

    /* optional regulator machine specific init */
    int (*regulator_init)(void *driver_data);
    /* core does not touch this */
    void *driver_data;
};
```

如此，只需定义一个regulator_init_data，便能描述一个regulator节点。比如设备树节点可以转化成：
```c
struct regulator_init_data reg_init_data[] = {
    [0] = {
        .supply_regulator = NULL,
        .constraints = {
            .name = "VSD_3V3",
            .min_uV = 3300000,
            .max_uV = 3300000,
            .valid_ops_mask = REGULATOR_CHANGE_STATUS,
            .apply_uV = true,
        }
    },
    [1] = {
        .supply_regulator = NULL,
        .constraints = {
            .name = "gpio_dvfs",
            .min_uV = 1300000,
            .max_uV = 1400000,
            .valid_ops_mask = REGULATOR_CHANGE_VOLTAGE | REGULATOR_CHANGE_STATUS,
        }
    },
};
```

还可以再套一层，将regulator_init_data放到另一个结构体里面：
```c
/* <include/linux/regulator/driver.h> */

struct regulator_config {
    struct device *dev;
    const struct regulator_init_data *init_data;
    /* 相当于私有变量地址, regulator_register会把它转存到regulator_dev->reg_data */
    void *driver_data;
    /* 可以取 pdev->dev.of_node */
    struct device_node *of_node;
    struct regmap *regmap;

    /* 开关是否可用: gpio有效, gpio_is_valid(ena_gpio) */
    bool ena_gpio_initialized;
    /* 开关, 某个Gpio号: of_get_named_gpio(np, "gpio", 0) */
    int ena_gpio;
    unsigned int ena_gpio_invert:1;
    /* Gpio初始状态, 包括方向, 初始电平, 输出方式(推挽/开漏)等; 标志取自gpio.h */
    unsigned int ena_gpio_flags;
};
```

##### 2.2.2. regulator_desc
regulator_config中没有包含操作函数集，那它一定是在另一个参数：regulator_desc。 事实上，regulator_desc用来描述一些静态信息：
```c
struct regulator_desc {
    const char *name;
    /* 可以取constraints.name, 即设备树"regulator-name"属性值 */
    const char *supply_name;
    const char *of_match;
    const char *regulators_node;

    int (*of_parse_cb)(struct device_node *,
                        const struct regulator_desc *, struct regulator_config *);

    /* compatible同名时, id用来区分 */
    int id;
    bool continuous_voltage_range;
    /* 调节器可输出的数值数量, 对于fixed-regulator, 无法调节, 该值固定为1 */
    unsigned n_voltages;
    /* 操作函数集 */
    const struct regulator_ops *ops;
    int irq;
    /* REGULATOR_VOLTAGE/REGULATOR_CURRENT */
    enum regulator_type type;
    /* THIS_MODULE */
    struct module *owner;

    /* 可调到的最小电压值 */
    unsigned int min_uV;
    /* 调压步长 */
    unsigned int uV_step;
    unsigned int linear_min_sel;
    int fixed_uV;
    unsigned int ramp_delay;
    ...
};
```

regulator_ops定义如下，里面各个成员，看函数名就能知道它们的用途了。值得一提的是，对于fixed-regulator，这里的函数一个也不用实现，因为本身就没法调。
```c
struct regulator_ops {
    /* enumerate supported voltages */
    int (*list_voltage) (struct regulator_dev *, unsigned selector);

    /* get/set regulator voltage */
    int (*set_voltage) (struct regulator_dev *, 
                            int min_uV, int max_uV, unsigned *selector);
    int (*map_voltage)(struct regulator_dev *, int min_uV, int max_uV);
    int (*set_voltage_sel) (struct regulator_dev *, unsigned selector);
    int (*get_voltage) (struct regulator_dev *);
    int (*get_voltage_sel) (struct regulator_dev *);

    /* get/set regulator current  */
    int (*set_current_limit) (struct regulator_dev *, int min_uA, int max_uA);
    int (*get_current_limit) (struct regulator_dev *);

    /* enable/disable regulator */
    int (*enable) (struct regulator_dev *);
    int (*disable) (struct regulator_dev *);
    int (*is_enabled) (struct regulator_dev *);

    /* get/set regulator operating mode (defined in consumer.h) */
    int (*set_mode) (struct regulator_dev *, unsigned int mode);
    unsigned int (*get_mode) (struct regulator_dev *);

    /* Time taken to enable or set voltage on the regulator */
    int (*enable_time) (struct regulator_dev *);
    int (*set_ramp_delay) (struct regulator_dev *, int ramp_delay);
    int (*set_voltage_time_sel) (struct regulator_dev *, 
                    unsigned int old_selector, unsigned int new_selector);

    /* report regulator status */
    int (*get_status)(struct regulator_dev *);

    /* get most efficient regulator operating mode for load */
    unsigned int (*get_optimum_mode) (struct regulator_dev *, 
                        int input_uV, int output_uV, int load_uA);
    /* set the load on the regulator */
    int (*set_load)(struct regulator_dev *, int load_uA);

    /* control and report on bypass mode */
    int (*set_bypass)(struct regulator_dev *dev, bool enable);
    int (*get_bypass)(struct regulator_dev *dev, bool *enable);

    /* set regulator suspend voltage */
    int (*set_suspend_voltage) (struct regulator_dev *, int uV);
    /* enable/disable regulator in suspend state */
    int (*set_suspend_enable) (struct regulator_dev *);
    int (*set_suspend_disable) (struct regulator_dev *);
    /* set regulator suspend operating mode (defined in consumer.h) */
    int (*set_suspend_mode) (struct regulator_dev *, unsigned int mode);
};
```

注册regulator，需要regulator_desc和regulator_config作为参数传入：
```c
struct regulator_dev * regulator_register(const struct regulator_desc *regulator_desc, const struct regulator_config *cfg);
```

注销regulator：
```c
void regulator_unregister(struct regulator_dev *rdev);
```

##### 2.2.3. 开关对象：regulator_dev
regulator_dev用来表示一个具体的开关设备，也就是开关本身，电源需经过开关才能给消费者供电。regulator_dev需要关联着某个regulator_desc，以实现调节器功能。
```c
struct regulator_dev {
    /* 对应的regulator_desc, 里面有操作函数集 */
    const struct regulator_desc *desc;

    /* 独占属性, 当我正在使用电源的时候, 其他设备都得歇着. 根据需要安排 */
    int exclusive;

    /*!
     * 每当enable的时候, 计数器++;
     * disable的时候, 计数器--;
     * 防止某个设备关掉电源, 导致其他设备阵亡
     */
    u32 use_count;
    /* 每当调用一次regulator_get, 计数器++; regulator_put的时候, 计数器-- */
    u32 open_count;
    u32 bypass_count;

    /* 所有的调节器, 会插入到全局链表regulator_list */
    struct list_head list;
    /* 本调节器的所有消费者, 也就是regulator结构体, 会组成一个链表. 这里是链表头 */
    struct list_head consumer_list;

    ...

    struct module *owner;
    struct device dev;
    /* 调节器的约束属性, 由set_machine_constraints(rdev, constraints)传递过来 */
    struct regulation_constraints *constraints;
    /* for tree */
    struct regulator *supply;
    const char *supply_name;
    struct regmap *regmap;

    struct delayed_work disable_work;
    int deferred_disables;

    /* 这就是一个私有变量, 不过只能给调节器驱动使用, 消费者不要去动它 */
    void *reg_data;
    struct dentry *debugfs;

    /* 开关电源的开关, 即gpio */
    struct regulator_enable_gpio *ena_pin;
    /* 开关的状态, 也是gpio的状态, 开或关 */
    unsigned int ena_gpio_state:1;

    /* 调节器最后一次disable的时间 */
    unsigned long last_off_jiffy;
};
```

展开看一看regulator_register：
```c
struct regulator_dev * regulator_register(const struct regulator_desc *regulator_desc, const struct regulator_config *cfg)
{
    const struct regulation_constraints *constraints = NULL;
    const struct regulator_init_data *init_data;
    struct regulator_config *config = NULL;
    struct regulator_dev *rdev;
    ...

    rdev = kzalloc(sizeof(struct regulator_dev), GFP_KERNEL);
    ...

    /* 将cfg拷贝一份给config */
    config = kmemdup(cfg, sizeof(*cfg), GFP_KERNEL);
    ...

    rdev->reg_data = config->driver_data;
    rdev->desc = regulator_desc;
    INIT_DELAYED_WORK(&rdev->disable_work, regulator_disable_work);
    ...

    if (init_data && init_data->regulator_init) {
        ret = init_data->regulator_init(rdev->reg_data);
        ...

    /* register with sysfs */
    rdev->dev.class = &regulator_class;
    rdev->dev.parent = dev;
    dev_set_name(&rdev->dev, "regulator.%lu", 
                    (unsigned long) atomic_inc_return(&regulator_no));
    ret = device_register(&rdev->dev);
    ...

    /*!
     * gpiod_request_one(gpio_to_desc(ena_gpio),
     *                      ena_gpio_flags,rdev_get_name(rdev))
     * rdev->pin将赋值为ena_gpio对应的regulator_enable_gpio结构体
     */
    if ((config->ena_gpio || config->ena_gpio_initialized) && 
        gpio_is_valid(config->ena_gpio)) {
        ret = regulator_ena_gpio_request(rdev, config);
        ...
    }
    ...

    /*!
     * 将constraints拷贝一份给rdev->constraints, 并控制调节器 ===> 
     * 使其按constraints的约束条件执行 
     */
    constraints = &init_data->constraints;
    ret = set_machine_constraints(rdev, constraints);
    ...

    /* 一个调节器就是一个设备, 组成regulator_list链表 */
    list_add(&rdev->list, &regulator_list);
    ...

    return rdev;
}
```

##### 2.2.4. 消费对象：regulator
开关/调节器输出的对象即电源消费者，如SD卡、LCD等。消费者使用regulator结构体描述：
```c
/* <inlcude/linux/regulator/internal.h> */

struct regulator {
    struct device *dev;
    /* 当前调节器下所有的消费者组成一个链表, 链表头为rdev->consumer_list */
    struct list_head list;
    unsigned int always_on:1;
    unsigned int bypass:1;
    int uA_load;
    int min_uV;
    int max_uV;
    char *supply_name;
    struct device_attribute dev_attr;
    /* 指向它对应的调节器 */
    struct regulator_dev *rdev;
    struct dentry *debugfs;
};
```

消费者用户只需获得一个regulator结构体，便可以找到它对应的regulator_dev，然后找到regulator_desc，然后得到regulator_ops...；后续的各种使能/关闭/设置电压...就按这个路线操作ops里面的函数集即可。
除了PMIC这种调压器需要使用i2c来和它沟通以外，大部分调节器都是开关电源，所谓的enable/disable，无非就是一个gpio_set_value；设置电压可能就是gpio模拟pwm。
消费者可以操作如下API：
```c
/*! 
 * @brief  分配并初始化一个regulator (电源消费者, 即调节器调压后供给的对象)
 * @param  dev: 取&pdev->dev也不错
 * @param  id: 设备树属性名"id-supply"
 * @retval 分配一个regulator, rdev成员指向根据"id ---> phandle"找到的regulator_dev
 */
struct regulator *regulator_get(struct device *dev, const char *id);
void regulator_put(struct regulator *regulator)

/*!
 * 开关函数
 * 若regulator->rdev->pin不为空, 将直接调用gpio_set_value来控制电源开关 
 */
int regulator_enable(struct regulator *regulator);
int regulator_disable(struct regulator *regulator);
int regulator_is_enabled(struct regulator *regulator);

int regulator_list_voltage(struct regulator *regulator, unsigned selector);
int regulator_set_voltage(struct regulator *regulator, int min_uV, int max_uV);
int regulator_get_voltage(struct regulator *regulator);
```

-----------------------------------------------------------------------------
#### 2.3. 电源管理
电源管理（power management），简称pm。所谓电源管理，类似于电脑的省电策略，是应该开省电模式，还是均衡模式，又或者是野兽模式。一般来说，当设备挂机的时候，最好让它减少耗电；当设备需要工作的时候，理当恢复供电。除开供电方式，还有时钟、IO模式等，适当时候关闭/开启时钟，也能减少CPU的运行负荷。

##### 2.3.1. dev_pm_ops
直接看函数集：
```c
struct dev_pm_ops {
    /* 类型1 */
    /* 挂起前准备工作, 函数结束后本设备下不能再注册子设备 */
    int (*prepare)(struct device *dev);
    /* 恢复前准备工作 */
    void (*complete)(struct device *dev);
    /* 挂起, 即休眠 */
    int (*suspend)(struct device *dev);
    /* 恢复, 即唤醒 */
    int (*resume)(struct device *dev);
    int (*freeze)(struct device *dev);
    int (*thaw)(struct device *dev);
    int (*poweroff)(struct device *dev);
    int (*restore)(struct device *dev);

    /* 类型2 */
    /* 晚于其他设备进行挂起操作, 即先等其他设备挂起后, 自己再挂起 */
    int (*suspend_late)(struct device *dev);
    /* 早于其他设备进行恢复操作, 即自己先恢复 */
    int (*resume_early)(struct device *dev);
    int (*freeze_late)(struct device *dev);
    int (*thaw_early)(struct device *dev);
    int (*poweroff_late)(struct device *dev);
    int (*restore_early)(struct device *dev);
    int (*suspend_noirq)(struct device *dev);
    int (*resume_noirq)(struct device *dev);
    int (*freeze_noirq)(struct device *dev);
    int (*thaw_noirq)(struct device *dev);
    int (*poweroff_noirq)(struct device *dev);
    int (*restore_noirq)(struct device *dev);

    /* 类型3 */
    int (*runtime_suspend)(struct device *dev);
    int (*runtime_resume)(struct device *dev);
    int (*runtime_idle)(struct device *dev);
};
```

dev_pm_ops是device_driver结构体的成员，在platform_driver结构体初始化的时候就应该指定它，如下:
```c
static struct platform_driver template_driver = {
    .probe = template_probe,
    .remove = template_remove,

    .driver = {
        .name = "template",
        .of_match_table = template_dt_ids,

        /* dev_pm_ops */
        .pm = &template_pmops,
    },
};
```

这意味着pm的调用工作由platform来封装，通过pdev->dev来驱动dev_pm_ops的各个函数执行。template_pmops可以这样写：
```c
static const struct dev_pm_ops template_pmops = {
    SET_SYSTEM_SLEEP_PM_OPS(template_suspend, template_resume)
    SET_RUNTIME_PM_OPS(template_runtime_suspend,
                template_runtime_resume, NULL)
};
```

居然是用宏来填我们这个结构体，不得不再看看SET_SYSTEM_SLEEP_PM_OPS和SET_RUNTIME_PM_OPS对应什么。
前面我们dev_pm_ops的代码里面写了注释，共分了3种类型，分别是：

- 1）类型1
```c
#define SET_SYSTEM_SLEEP_PM_OPS(suspend_fn, resume_fn) \
    .suspend = suspend_fn, \
    .resume = resume_fn, \
    .freeze = suspend_fn, \
    .thaw = resume_fn, \
    .poweroff = suspend_fn, \
    .restore = resume_fn,
```

即，suspend，freeze，poweroff共用一个函数；resume，thaw，restore共用一个函数。所以类型1本质是两个小类：挂起和恢复。

- 2）类型2
```c
#define SET_LATE_SYSTEM_SLEEP_PM_OPS(suspend_fn, resume_fn) \
    .suspend_late = suspend_fn, \
    .resume_early = resume_fn, \
    .freeze_late = suspend_fn, \
    .thaw_early = resume_fn, \
    .poweroff_late = suspend_fn, \
    .restore_early = resume_fn,
```

虽然多了late和early作为后缀，类型2的也是两个小类：挂起和恢复。类型2一般比较少用。

- 3）类型3
```c
#define SET_RUNTIME_PM_OPS(suspend_fn, resume_fn, idle_fn) \
    .runtime_suspend = suspend_fn, \
    .runtime_resume = resume_fn, \
    .runtime_idle = idle_fn,
```

类型3有3个小类：挂起、恢复和空闲。Runtime Power management为运行时电源管理（简称RPM），当系统正在运行，频繁将设备挂起和恢复是一件比较糟糕的事情；加入一个idle函数，作为两者之间的缓冲。即正常运行 ---> idle ---> suspend。
所以，template_pmops其实就是定义4个函数，用于suspend，resume，runtime_suspend和runtime_resume。
suspend：一般是关中断，停止时钟，降低频率；
runtime_suspend：一般只停掉时钟，降低频率；还是需要响应中断信号的。
好了，我们平时不可能会去用这样的写法：
```c
pdev->dev.driver->pm->runtime_suspend(&pdev->dev)
```

有一些API帮我们做好了封装。

##### 2.3.2. dev_pm_info
内核提供了一些枚举变量，用来标记当前电源的状态，或状态迁移的类型。以下列举几类标志。

- 1）设备状态
```c
enum rpm_status {
    /* 设备正常运行(类似于电脑的正常模式) */
    RPM_ACTIVE = 0,

    /* 设备正在进行恢复操作, 即正在由RPM_SUSPENDED ---> RPM_ACTIVE */
    RPM_RESUMING,

    /* 设备正在睡眠(类似于电脑的省电模式) */
    RPM_SUSPENDED,

    /* 设备正在进行挂起操作, 即正在由RPM_ACTIVE ---> RPM_SUSPENDED */
    RPM_SUSPENDING,
};
```

- 2）请求状态迁移

设备进行状态的转变，一般有异步和同步方式。异步表示延后执行，有一个工作队列，且需要发起请求；同步即立即执行，不等其他操作结束。
```c
enum rpm_request {
    /* 无 */
    RPM_REQ_NONE = 0,

    /* 请求进入idle, 执行runtime_idle(dev) */
    RPM_REQ_IDLE,

    /* 请求suspend, 执行runtime_resume(dev) */
    RPM_REQ_SUSPEND,
    /* 请求延后suspend, 一段时间后自动执行runtime_resume(dev) */
    RPM_REQ_AUTOSUSPEND,

    /* 请求resume, 执行runtime_resume(dev) */
    RPM_REQ_RESUME,
};
```

- 3）RPM标志
```c
#define RPM_ASYNC           0x01    /* 异步请求 */
#define RPM_NOWAIT          0x02    /* 无需等待当前状态改变完成 */
#define RPM_GET_PUT         0x04    /* usage_count增减计数 */
#define RPM_AUTO            0x08    /* Use autosuspend_delay */
```

device结构体下有个power成员，类型为struct dev_pm_info，用于表示当前设备的电源管理操作，如enable/dsiable电源管理的增减计数、设备休眠的时间定时器等。
定义如下：
```c
struct dev_pm_info {
    ...
    unsigned int can_wakeup:1;
    unsigned int async_suspend:1;

    bool     is_prepared:1;
    bool     is_suspended:1;
    bool     is_noirq_suspended:1;
    bool     is_late_suspended:1;
    bool     ignore_children:1;
    bool     early_init:1;
    bool     direct_complete:1;
    ...

    /* 休眠定时器 */
    struct timer_list suspend_timer;
    /* 定时器溢出值: jiffies */
    unsigned long timer_expires;
    struct work_struct work;
    wait_queue_head_t wait_queue;
    /* 引用计数, pm_runtime_get时加1, put时减1 */
    atomic_t     usage_count;
    /* 本设备"active"子设备的个数 */
    atomic_t     child_count;
    /* 初始化时置1; enable时减1; disable时加1 */
    unsigned int disable_depth:3;
    /* idle通知, 用于runtime_idle调用 */
    unsigned int idle_notification:1;
    unsigned int request_pending:1;
    /*!
     * 如正在执行suspend, 而resume又要立即运行, 此值用于标记: 
     * suspend完成后立即resume 
     */
    unsigned int deferred_resume:1;
    unsigned int run_wake:1;
    unsigned int runtime_auto:1;
    unsigned int no_callbacks:1;
    /* runtime_suspend和runtime_resume内部有调用spin_lock_irqsave() */
    unsigned int irq_safe:1;
    /* 支持自动挂起 */
    unsigned int use_autosuspend:1;
    /* 定时器溢出时自动挂起 */
    unsigned int timer_autosuspends:1;
    unsigned int memalloc_noio:1;
    /* 标志: 请求状态迁移 */
    enum rpm_request request;
    /* 标志: RPM */
    enum rpm_status runtime_status;
    int         runtime_error;
    /* 自动挂起的延时时间 */
    int         autosuspend_delay;
    unsigned long last_busy;
    unsigned long active_jiffies;
    unsigned long suspended_jiffies;
    unsigned long accounting_timestamp;
    ...
};
```

该结构体位于device结构体下，即dev->power。
常用的基本都是RPM，有如下函数可供调用：
```c
/* 通知总线, 设备是否可以挂起: __pm_runtime_idle(dev, 0) */
static inline int pm_runtime_idle(struct device *dev);

/* 挂起设备, __pm_runtime_suspend(dev, 0) */
static inline int pm_runtime_suspend(struct device *dev);

/* __pm_runtime_suspend(dev, RPM_AUTO) */
static inline int pm_runtime_autosuspend(struct device *dev);

/* __pm_runtime_resume(dev, 0); */
static inline int pm_runtime_resume(struct device *dev);

/* __pm_runtime_set_status(dev, RPM_ACTIVE), 不会引起恢复操作 */
static inline int pm_runtime_set_active(struct device *dev);

/* __pm_runtime_set_status(dev, RPM_SUSPENDED), 不会引起挂起操作 */
static inline void pm_runtime_set_suspended(struct device *dev);

/* __pm_runtime_disable(dev, true); */
static inline void pm_runtime_disable(struct device *dev);

/* __pm_runtime_use_autosuspend(dev, true); */
static inline void pm_runtime_use_autosuspend(struct device *dev);

/* __pm_runtime_use_autosuspend(dev, false); */
static inline void pm_runtime_dont_use_autosuspend(struct device *dev);

/* 仅修改dev->power->autosuspend_delay */
void pm_runtime_set_autosuspend_delay(struct device *dev, int delay);

/*!
 * 设置dev->power->timer_expires, 随后mod_timer(&dev->power->suspend_timer, 
 *                                               dev->power->timer_expires) 
 */
int pm_schedule_suspend(struct device *dev, unsigned int delay);

/* __pm_runtime_resume(dev, RPM_GET_PUT | RPM_ASYNC) */
static inline int pm_runtime_get(struct device *dev);

/* __pm_runtime_resume(dev, RPM_GET_PUT) */
static inline int pm_runtime_get_sync(struct device *dev);

/* __pm_runtime_idle(dev, RPM_GET_PUT | RPM_ASYNC) */
static inline int pm_runtime_put(struct device *dev);

/* __pm_runtime_idle(dev, RPM_GET_PUT); */
static inline int pm_runtime_put_sync(struct device *dev);

/* __pm_runtime_suspend(dev, RPM_GET_PUT | RPM_ASYNC | RPM_AUTO) */
static inline int pm_runtime_put_autosuspend(struct device *dev)
```

pm_runtime_enable/disable面向的是设备自身，总线上的设备必须同时开启pm，同时关闭pm，不然就无法真正将其关闭；故采用的是减计数（dev_pm_info->depth）。设备的pm每被关闭一次，depth++，如果有10个进程要求关闭pm，depth结果为10；如果其中一个进程反悔了，希望启用pm，depth--，但其他9个进程并没有启用pm的需求，depth只能维持在9，非0：pm最终仍被禁止启用。
pm_runtime_get/put针对的是用户，必须所有使用本设备的用户都放弃，才能使本设备suspend，不然就会影响其他用户；故采用增计数（dev_pm_info->usage_count）。设备的pm每被引用一次，usage_count++，如果被10个进程引用了，count最终结果为10；如果其中一个进程临时退场，释放了pm，usage_count--，但其他进程还在继续引用pm，不能因为其中一个进程退场而牵连大家，usage_count只能维持在9，非0：pm最终仍能被继续使用。

到这里，结合时钟clk、调节器regulator、电源管理pm，提供一个简单示例：
```c
enum {
    NR_CLK_IPG = 0,
    NR_CLK_PER,
    NR_CLK_AHB,
    
    NR_CLK_MAX,
};

struct template_dev {
    struct regulator *regulator;
    struct clk *clk[NR_CLK_MAX];
    int irq;
    struct device *dev;
    struct miscdevice *misc;
    
};

#define CONFIG_PM_AUTO              true
#define DRIVER_MINOR                1001
#define TEMPLATE_SIZE               ALIGN(sizeof(struct template_dev), 4)

static int template_open(struct inode *inode, struct file *filp)
{
    struct template_dev *priv;
    struct miscdevice *misc;
    
    misc = filp->private;
    priv = misc - TEMPLATE_SIZE;

#if CONFIG_PM_AUTO
    pm_runtime_mark_last_busy(priv->dev);
    pm_runtime_put_autosuspend(priv->dev);
#else    
    /* user_count++, 只要有一个用户打开本设备, 立即启动resume */
    pm_runtime_get_sync(priv->dev);
#endif
    
    return 0;
}

static int template_close(struct inode *inode, struct file *filp)
{
    struct template_dev *priv;
    struct miscdevice *misc;
    
    misc = filp->private;
    priv = misc - TEMPLATE_SIZE;
    
    /* 只有所有用户都关闭本设备的情况下, 才会启动suspend */
    pm_runtime_put_sync(priv->dev);
    
    return 0;
}

static const struct file_operations template_fops = {
    .owner = THIS_MODULE,
    .open = template_open,
    .release = template_close,
};

static int template_probe(struct platform_device *pdev)
{
    struct template_dev *priv;
    int ret;
    
    priv = devm_kzalloc(TEMPLATE_SIZE + sizeof(*priv->misc), GFP_KERNEL);
    if (IS_ERR(priv))
        return PTR_ERR(priv);
    
    priv->misc = priv + TEMPLATE_SIZE;
    priv->misc->fops = &template_fops;
    
    priv->irq = platform_get_irq(&pdev->dev, 0);
    if (priv->irq < 0)
        return priv->irq;
    
    priv->clk[NR_CLK_IPG] = clk_get(&pdev->dev, "ipg");
    if (IS_ERR(priv->clk[NR_CLK_IPG]))
        return -EINVAL;
    
    priv->clk[NR_CLK_PER] = clk_get(&pdev->dev, "per");
    if (IS_ERR(priv->clk[NR_CLK_PER])) {
        ret = PTR_ERR(priv->clk[NR_CLK_PER]);
        goto out1;
    }
    
    priv->clk[NR_CLK_AHB] = clk_get(&pdev->dev, "ahb");
    if (IS_ERR(priv->clk[NR_CLK_AHB])) {
        ret = PTR_ERR(priv->clk[NR_CLK_AHB]);
        goto out2;
    }
    
    /* "pwr-supply" */
    priv->regulator = regulator_get(&pdev->dev, "pwr");
    if (IS_ERR(priv->regulator)) {
        ret = PTR_ERR(priv->regulator);
        goto out3;
    }
    
    priv->dev = &pdev->dev; 
    ret = misc_register(priv->misc);
    if (ret < 0)
        goto out4;
    
    regulator_enable(priv->dev);
    
    pm_runtime_setactive(priv->dev);
#if CONFIG_PM_AUTO
    pm_runtime_set_autosuspend_delay(priv->dev, 500);
    pm_runtime_use_autosuspend(priv->dev);
#endif
    /* depth--; 为0时开启pm, 即: 只有总线上所有设备都需要pm时, 才能开启pm */
    pm_runtime_enable(priv->dev);
    
    platform_set_drvdata(&pdev->dev, priv);
    
    return 0;
    
out4:
    regulator_put(priv->regulator);
out3:
    clk_put(priv->clk[NR_CLK_AHB]);
    priv->clk[NR_CLK_AHB] = NULL;
out2:
    clk_put(priv->clk[NR_CLK_PER]);
    priv->clk[NR_CLK_PER] = NULL;
out1:
    clk_put(priv->clk[NR_CLK_IPG]);
    priv->clk[NR_CLK_IPG] = NULL;
    
    return ret;
}

static int template_remove(struct platform_device *pdev)
{
    struct template_dev *priv;
    int i;
    
    priv = platform_get_drvdata(&pdev->dev);
    
    for (i = 0; i < NR_CLK_MAX; i++) {
        if (priv->clk[i]) {
            clk_disable_unprepare(priv->clk[i]);
            clk_put(priv->clk[i]);  
        }
    }
    
    pm_runtime_get_sync(priv->dev);

    /* depth++; 大于0时禁止pm */
    /* 即: 只要有任何一个子设备不使用pm, 总线上的所有设备都不能使用 */
    pm_runtime_disable(priv->dev);
    pm_runtime_put_noidle(priv->dev);
    
    regulator_disable(priv->dev);
    regulator_put(priv->regulator);
    
    misc_unregister(priv->misc);
    
    kfree(priv);
    platform_set_drvdata(&pdev->dev, NULL);
    
    return 0;
}

int template_rpm_suspend(struct device *dev)
{
    struct template_dev *priv = platform_get_drvdata(dev);

    for (i = 0; i < NR_CLK_MAX; i++) {
        if (priv->clk[i])
            clk_disable_unprepare(priv->clk[i]);
    }
    
    regulator_set_voltage(priv->regulator, 180000, 180000);
    
    return 0;
}

int template_rpm_resume(struct device *dev)
{
    struct template_dev *priv = platform_get_drvdata(dev);

    for (i = 0; i < NR_CLK_MAX; i++) {
        if (priv->clk[i])
            clk_prepare_enable(priv->clk[i]);
    }
    
    regulator_set_voltage(priv->regulator, 330000, 330000);
    
    return 0;
}

static const struct dev_pm_ops template_pm_ops = {
    SET_RUNTIME_PM_OPS(template_rpm_suspend, template_rpm_resume, NULL);
};

static const struct of_device_id template_dt_ids[] = {
    { .compatible = "template" },
};

static struct platform_driver template_drv = {
    .probe = template_probe,
    .remove = template_remove,
    
    .driver = {
        .name = "template",
        .pm = &template_pm_ops,
        .of_match_table = template_dt_ids,
    },
};

module_platform_driver(template_drv);
```

-----------------------------------------------------------------------------
#### 2.4. gpio
##### 2.4.1. pinctrl
对于设备树，一个pinctrl节点表示该设备用到的引脚配置。如：
```c
led1 {
    compatible = "template, led1";
    pinctrl-names = "default";
    pinctrl-0 = <&pinctrl_led1>;
    led1-gpios = <&gpio1 3 GPIO_ACTIVE_LOW>;

    status = "okay";
};

pinctrl_led1: led1grp {
    fsl,pins = <
        MX6UL_PAD_GPIO1_IO03__GPIO1_IO03    0x10B0
    >;
};
```

pinctrl结构体定义如下：
```c
/* drivers/pinctrl/core.h */

struct pinctrl {
    struct list_head node;
    struct device *dev;
    /* 各个pinctrl_state::node的链表头 */
    struct list_head states;
    /* 当前使用的state, 比如"default" */
    struct pinctrl_state *state;
    struct list_head dt_maps;
    struct kref users;
};
```

其中：
```c
struct pinctrl_state {
    /* pinctrl_state链表, 用于挂接在pinctrl::states */
    struct list_head node;
    /* pinctrl-names */
    const char *name;
    /* 当前state的引脚配置集合, 详见struct pinctrl_setting */
    struct list_head settings;
};
```

state其实就是pinctrl-names，比如pinctrl_state::name成员可以等于“default”， 对应pinctrl-0节点。即：假设一个设备节点有pinctrl属性, 则将包含一个pinctrl结构体，pinctrl属性不止一个，有pinctrl-0、pinctrl-1、pinctrl-2，分别对应pinctrl-names三个名字“xx1”, "xx2"，"xx3"，并对应3个pinctrl_state。
pinctrl::state表示当前使用pinctrl-names为“xxx”的pinctrl_state，而pinctrl::states成员将3个pinctrl_state::node组成链表，自己作为链表头；每个pinctrl属性对应一个引脚配置，配置可能有多组，每个配置对应一个pinctrl_setting， 多个pinctrl_setting组成链表，并以pinctrl_state::settings作为链表头。

pinctrl可通过如下API进行查找和选择：
```c
/*!
 * pinctrl全局链表, 可以通过create_pinctrl创建; 
 * 设备树解析时即构建pinctrl链表各节点
 */
static LIST_HEAD(pinctrl_list);

/* 从pinctrl_list全局链表中找出(pinctrl->dev == dev)的节点 */
static struct pinctrl *find_pinctrl(struct device *dev);

/* 调用find_pinctrl, 找到则返回; 找不到则调用create_pinctrl创建个新的 */
struct pinctrl *pinctrl_get(struct device *dev);

/*!
 * 通过名字查找, 调用find_state, 找到则返回; 
 * 找不到则调用create_pinctrl创建个新的 
 */
struct pinctrl_state *pinctrl_lookup_state(struct pinctrl *p, const char *name);

/* 设置state为当前pinctrl配置, 即: p->state = state */
int pinctrl_select_state(struct pinctrl *p, struct pinctrl_state *state);
```

此前贴出的device结构体只取了部分定义，它其实还有一个十分重要的成员：
```c
struct device {
    struct device   *parent;
    struct device_private   *p;

    struct kobject  kobj;
    const char      *init_name;
    const struct device_type *type;

    struct mutex    mutex;

    struct bus_type *bus;
    struct device_driver *driver;
    void            *platform_data;
    void            *driver_data;
    struct dev_pm_info  power;
    struct dev_pm_domain *pm_domain;

/* pinctrl信息, 与当前设备关联 */
#ifdef CONFIG_PINCTRL
    struct dev_pin_info *pins;
#endif

    ...
}
```

这个重要的成员就是pins，这是一个dev_pin_info结构：
```c
struct dev_pin_info {
    struct pinctrl *p;
    struct pinctrl_state *default_state;

#ifdef CONFIG_PM
    struct pinctrl_state *sleep_state;
    struct pinctrl_state *idle_state;
#endif
};
```

platform_device创建时，会从设备节点中检索pinctrl属性，如有，则自动构建pinctrl结构体，存到device结构体中的pins成员中。故：通过device可以得到pinctrl，通过pinctrl-names可以找到pinctrl_state，并取出其中的pinctrl_setting。

内核中有一个函数专门用来建立device和pinctrl之间的联系：
```c
/* drivers/base/pinctrl.c */

int pinctrl_bind_pins(struct device *dev)
{
    int ret;

    /* 申请一个dev_pin_info */
    dev->pins = devm_kzalloc(dev, sizeof(*(dev->pins)), GFP_KERNEL);
    if (!dev->pins)
        return -ENOMEM;

    /* 通过比较dev和pinctrl_list全局链表上的pinctrl->dev, 找到匹配的pinctrl */
    dev->pins->p = devm_pinctrl_get(dev);
    if (IS_ERR(dev->pins->p)) {
        ret = PTR_ERR(dev->pins->p);
        goto cleanup_alloc;
    }

    /* 获取默认配置 */
    dev->pins->default_state = pinctrl_lookup_state(dev->pins->p, PINCTRL_STATE_DEFAULT);
    if (IS_ERR(dev->pins->default_state)) {
        ret = 0;
        goto cleanup_get;
    }

    /* 使能默认配置, 顺便初始化硬件 (引脚特性, 如mux, conf等, 上拉下拉, 推挽开漏) */
    ret = pinctrl_select_state(dev->pins->p, dev->pins->default_state);
    if (ret) {
        goto cleanup_get;
    }

    return 0;

cleanup_get:
    devm_pinctrl_put(dev->pins->p);
cleanup_alloc:
    devm_kfree(dev, dev->pins);
    dev->pins = NULL;

    if (ret != -EPROBE_DEFER)
        ret = 0;

    return ret;
}
```

该函数在我们的老朋友really_probe函数中调用，当platform总线匹配成功才会执行。

##### 2.4.2. gpio_chip
同样还是这个节点：
```c
led1 {
    compatible = "template, led1";
    pinctrl-names = "default";
    pinctrl-0 = <&pinctrl_led1>;
    led1-gpios = <&gpio1 3 GPIO_ACTIVE_LOW>;

    status = "okay";
};

pinctrl_led1: led1grp {
    fsl,pins = <
        MX6UL_PAD_GPIO1_IO03__GPIO1_IO03    0x10B0
    >;
};
```

它对应芯片的GPIO1_3引脚，如果假设该芯片有5个GPIO组，GPIO0 ~ GPIO4，每组有32个引脚，则GPIO1_3 = 32 * 1 + 3 = 35。如果以35作为该引脚的编号，又或者直接使用（GPIO1，3）表示不同的GPIO，则芯片每个引脚都将有一个不同的编号，用这些编号即可区分GPIO。
内核使用gpio_desc描述一个gpio引脚，使用gpio_chip描述一个GPIO组（GPIO控制器）。

gpio控制器是芯片的固有资源，一般定义在设备树的.dtsi文件中。比如imx6ul.dtsi就有相关节点：
```c
gpio1: gpio@0209c000 {
    compatible = "fsl,imx6ul-gpio", "fsl,imx35-gpio";
    reg = <0x0209c000 0x4000>;
    interrupts = <GIC_SPI 66 IRQ_TYPE_LEVEL_HIGH>,
                <GIC_SPI 67 IRQ_TYPE_LEVEL_HIGH>;
    gpio-controller;
    #gpio-cells = <2>;
    interrupt-controller;
    #interrupt-cells = <2>;
};
```

imx6ul支持5组GPIO，对应gpio1 ~ gpio5，共5个设备树节点，每个节点均是一个gpio控制器，具有空属性“gpio-controller”。那这里的gpio1将被解析为一个gpio_chip结构体：
```c
struct gpio_chip {
    const char      *label;
    struct device   *dev;
    struct module   *owner;

    /* chip链表, 挂接到全局链表gpio_chips上 */
    struct list_head    list;

    /* 不同的芯片, gpio寄存器不同, 故需芯片原厂自行定义如下函数 */
    int  (*request)(struct gpio_chip *chip, unsigned offset);
    void (*free)(struct gpio_chip *chip, unsigned offset);
    int  (*get_direction)(struct gpio_chip *chip, unsigned offset);
    int  (*direction_input)(struct gpio_chip *chip, unsigned offset);
    int  (*direction_output)(struct gpio_chip *chip, unsigned offset, int value);
    int  (*get)(struct gpio_chip *chip, unsigned offset);
    void (*set)(struct gpio_chip *chip, unsigned offset, int value);
    void (*set_multiple)(struct gpio_chip *chip,
                            unsigned long *mask, unsigned long *bits);
    int  (*set_debounce)(struct gpio_chip *chip,
                            unsigned offset, unsigned debounce);

    int  (*to_irq)(struct gpio_chip *chip, unsigned offset);

    void (*dbg_show)(struct seq_file *s, struct gpio_chip *chip);

    /* 起始的GPIO编号; 最后一个GPIO编号为: base + ngpio - 1 */
    int     base;
    /* GPIO引脚数量, 如32 */
    u16     ngpio;
    /* desc数组, 每个引脚对应一个gpio_desc, 故共有32个desc */
    struct gpio_desc *desc;
    const char *const *names;
    bool    can_sleep;
    bool    irq_not_threaded;
    bool    exported;

#ifdef CONFIG_GPIOLIB_IRQCHIP
    /*
     * With CONFIG_GPIOLIB_IRQCHIP we get an irqchip inside the gpiolib
     * to handle IRQs for most practical cases.
     */
    struct irq_chip *irqchip;
    struct irq_domain *irqdomain;
    unsigned int irq_base;
    irq_flow_handler_t irq_handler;
    unsigned int irq_default_type;
#endif

#if defined(CONFIG_OF_GPIO)
    /*
     * If CONFIG_OF is enabled, then all GPIO controllers described in the
     * device tree automatically may have an OF translation
     */
    struct device_node *of_node;
    int of_gpio_n_cells;
    int (*of_xlate)(struct gpio_chip *gc, 
                    const struct of_phandle_args *gpiospec, u32 *flags);
#endif

#ifdef CONFIG_PINCTRL
    /*
     * If CONFIG_PINCTRL is enabled, then gpio controllers can optionally
     * describe the actual pin range which they serve in an SoC. This
     * information would be used by pinctrl subsystem to configure
     * corresponding pins for gpio usage.
     */
    struct list_head pin_ranges;
#endif
};
```

可以看到，gpio_chip虽然有起始gpio编号，有数量，也有一堆操作gpio端口的函数集，但就是没有一个成员可以保存gpio寄存器的地址0x0209c000。就好像我们前一节所看到的时钟，虽然有一个clk和clk_core结构体，但它们并没有保存时钟硬件相关信息，真正的操作是在clk_gate、clk_mux这些，而clk_hw则是被嵌入到后者之内。回顾一下：
```c
struct clk_gate {
    struct clk_hw hw;
    void __iomem  *reg;
    u8          bit_idx;
    u8          flags;
    spinlock_t  *lock;
};
```

当我们获得clk结构体指针，就能通过clk->core->hw得到hw指针，反推出clk_gate的地址，通过clk_gate来控制时钟。简单地说，类似这种：
```c
struct clk_gate *gate;
gate = container_of(clk->core->hw, struct clk_gate, hw);
```

如果将gpio_chip类比为clk_hw，那么它可能也是嵌入到其他的结构体中，而涉及gpio寄存器地址等相关硬件信息，也一并存到其中，需要我们根据gpio_chip的地址反推出这个结构体。imx6ull的例子用多了，我们换一个am4372的，货比三家。先看设备树：
```c
gpio0: gpio@44e07000 {
    compatible = "ti,am4372-gpio","ti,omap4-gpio";
    reg = <0x44e07000 0x1000>;
    interrupts = <GIC_SPI 96 IRQ_TYPE_LEVEL_HIGH>;
    gpio-controller;
    #gpio-cells = <2>;
    interrupt-controller;
    #interrupt-cells = <2>;
    ti,hwmods = "gpio1";
    status = "disabled";
};
```

根据compatible属性找到驱动程序，见“drivers/gpio/gpio-omap.c”：
```c
struct gpio_bank {
    struct list_head node;
    void __iomem *base;
    u16 irq;
    ...
    struct gpio_regs context;
    ...
    spinlock_t lock;

    /* gpio_chip为其成员, 类似于clk_hw */
    struct gpio_chip chip;
    struct clk *dbck;
    ...
    bool dbck_enabled;
    struct device *dev;
    ...

    struct omap_gpio_reg_offs *regs;
};

static int omap_gpio_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    struct device_node *node = dev->of_node;
    const struct of_device_id *match;
    const struct omap_gpio_platform_data *pdata;
    struct resource *res;

    /* 私有结构, 内含gpio_chip成员 */
    struct gpio_bank *bank;
    int ret;

    /* 获取omap_gpio_match */
    match = of_match_device(of_match_ptr(omap_gpio_match), dev);

    /* 获取omap2_pdata */
    pdata = match ? match->data : dev_get_platdata(dev);
    if (!pdata)
        return -EINVAL;

    /* 申请一个gpio_bank */
    bank = devm_kzalloc(dev, sizeof(struct gpio_bank), GFP_KERNEL);
    if (!bank) {
        return -ENOMEM;
    }

    bank->dev = dev;
    bank->chip.dev = dev;
    bank->regs = pdata->regs;

#ifdef CONFIG_OF_GPIO
    bank->chip.of_node = of_node_get(node);
#endif

    /* Static mapping, never released */
    /* 获取gpio寄存器地址 */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    bank->base = devm_ioremap_resource(dev, res);
    if (IS_ERR(bank->base)) {
        return PTR_ERR(bank->base);
    }

    /* 初始化bank->chip, 填充函数接口, 并将bank->chip添加到全局chip链表 */
    ret = omap_gpio_chip_init(bank, irqc);
    if (ret)
        return ret;

    ...

    return 0;
}

static const struct of_device_id omap_gpio_match[] = {
    { .compatible = "ti,omap2-gpio", .data = &omap2_pdata },
    { },
};
MODULE_DEVICE_TABLE(of, omap_gpio_match);

static struct platform_driver omap_gpio_driver = {
    .probe  = omap_gpio_probe,
    .driver = {
        .name = "omap_gpio",
        .pm   = &gpio_pm_ops,
        .of_match_table = of_match_ptr(omap_gpio_match),
    },
};
```

比如想获得当前引脚的方向（输入/输出），需要调用gpio_chip->get_direction，也就是这个函数：
```c
static int omap_gpio_get_direction(struct gpio_chip *chip, unsigned offset)
{
    struct gpio_bank *bank;
    unsigned long flags;
    void __iomem *reg;
    int dir;

    /* 根据gpio_chip反推出gpio_bank的地址, 通过bank控制硬件 */
    bank = container_of(chip, struct gpio_bank, chip);
    reg = bank->base + bank->regs->direction;

    spin_lock_irqsave(&bank->lock, flags);
    dir = !!(readl_relaxed(reg) & BIT(offset));
    spin_unlock_irqrestore(&bank->lock, flags);

    return dir;
}
```

是的，的确是通过gpio_chip反推出gpio_bank，和clk_hw、clk_gate的关系类似。

##### 2.4.3. gpio_desc
gpio_chip可以表示一整个gpio控制器，但我们只需要用到控制器下的某几个引脚就好了。io引脚用一个gpio_desc结构体表示：
```c
/* <drivers/gpio/gpiolib.h> */

struct gpio_desc {
    /* 指向当前gpio-controller */
    struct gpio_chip    *chip;
    unsigned long       flags;

    /* gpiod_request时被赋值; gpiod_free时被置NULL */
    const char          *label;
};

/* flags有如下选择 */
#define FLAG_REQUESTED          0
#define FLAG_IS_OUT             1
#define FLAG_EXPORT             2  /* protected by sysfs_lock */                    
#define FLAG_SYSFS              3  /* exported via /sys/class/gpio/control */
#define FLAG_TRIG_FALL          4  /* trigger on falling edge */
#define FLAG_TRIG_RISE          5  /* trigger on rising edge */
#define FLAG_ACTIVE_LOW         6  /* value has active low */
#define FLAG_OPEN_DRAIN         7  /* Gpio is open drain type */
#define FLAG_OPEN_SOURCE        8  /* Gpio is open source type */
#define FLAG_USED_AS_IRQ        9  /* GPIO is connected to an IRQ */
#define FLAG_SYSFS_DIR          10 /* show sysfs direction attribute */
#define FLAG_IS_HOGGED          11 /* GPIO is hogged */
#define ID_SHIFT                16 /* add new flags before this one */

#define GPIO_FLAGS_MASK         ((1 << ID_SHIFT) - 1)
#define GPIO_TRIGGER_MASK       (BIT(FLAG_TRIG_FALL) | BIT(FLAG_TRIG_RISE))
```

gpio_chip结构体中有一个desc成员，本质是一个“struct gpio_desc”类型的数组，长度为32，表示一个gpio控制器下的32个gpio引脚。32个gpio_desc结构体在gpio_chip构建的时候被同时创建，我们可以通过gpio的编号来获得对应的gpio。比如已知gpio序号是33，故位于第2个gpio_chip结构中，偏移为1（33 - 32），故对应的gpio_desc = &gpio_chip->desc[1]。
同一组内的32个gpio共用一个gpio_chip。在“drivers/gpio/gpiolib.c”文件中有一系列用于操作gpio的接口：
```c
/* gpio_chips全局链表头 */
LIST_HEAD(gpio_chips);

/*!
 * 申请gpio. 
 * label: desc->label = label; 
 * 该函数将使desc->flags |= BIT(FLAG_REQUESTED), 避免多次被申请 
 */
int gpiod_request(struct gpio_desc *desc, const char *label);

/* 释放gpio. desc->flags &= ~BIT(FLAG_REQUESTED) */
void gpiod_free(struct gpio_desc *desc);

/* 从一个gpio控制器中获得desc. hwnum: 比如<&gpio1 3 GPIO_ACTIVE_LOW>, 填3就好了 */
struct gpio_desc *gpiochip_get_desc(struct gpio_chip *chip, u16 hwnum);

/*!
 * @param   np: 设备树节点
 * @param   propname: gpio属性名称, 如"led1-gpios"
 * @param   index: 第几个
 * @param   flags: gpio的标志(高/低电平有效); 
 *          即: xxx-gpios = <&gpio1 3 GPIO_ACTIVE_LOW>的第3项: OF_GPIO_ACTIVE_LOW; 
 *          不想获取填NULL即可
 * @note    这其实是下面of_get_named_gpio的下一层函数调用
 */
struct gpio_desc *of_get_named_gpiod_flags(struct device_node *np,
           const char *propname, int index, enum of_gpio_flags *flags);

/*!
 * 返回值: gpio_desc; 
 * varargs: gpio名称, 如设备树属性led1-gpios, 则传入"led1"即可; 
 * GPIOD_ASIS: 无需初始化电平
 * 函数内部自动调用gpiod_request, 故使用gpiod_get便不可再用gpiod_request
 * 如: struct gpio_desc *desc = gpiod_get(&pdev->dev, "led1") 
 */
#define gpiod_get(varargs...)       __gpiod_get(varargs, GPIOD_ASIS)

/* 本质是gpiod_free */
void gpiod_put(struct gpio_desc *desc)

/*!
 * 设置gpio电平, 该函数不会睡眠, 可在中断中调用; 本质是调用desc->chip->set(...)
 * value会与desc->flags配合, 如:
 *  test_bit(FLAG_ACTIVE_LOW, &desc->flags), 低电平有效(逻辑1) ===> value = !value
 *  如gpiod_set_value(desc, 1), 意思是要gpio输出逻辑1, 
 *      ===> 因为低电平有效, 将其反转为0, 以驱使外部电路输出逻辑1
 * 保证: 1一定是高电平, 0一定是低电平. 使用gpio_set_value则无法做到这点
 */
void gpiod_set_value(struct gpio_desc *desc, int value);

/* 获取gpio电平, 本质是调用desc->chip->get(...); 同样与desc->flags有关 */
int gpiod_get_value(const struct gpio_desc *desc);

/*!
 * 获取方向, 本质是调用desc->chip->get_direction(...); 
 * 返回值: GPIOF_DIR_IN/GPIOF_DIR_OUT 
 */
int gpiod_get_direction(struct gpio_desc *desc);

/* call desc->chip->direction_input(...) */
int gpiod_direction_input(struct gpio_desc *desc);

/*!
 * call desc->chip->direction_output(...)； 
 * value: GPIO初始值(高电平/低电平), 与desc->flags有关 
 */
int gpiod_direction_output(struct gpio_desc *desc, int value);

/* return desc->chip */
struct gpio_chip *gpiod_to_chip(const struct gpio_desc *desc);

/* 获取irq中断号, call desc->chip->to_irq(...) */
int gpiod_to_irq(const struct gpio_desc *desc);

/* gpio_desc ---> gpio编号 */
int desc_to_gpio(const struct gpio_desc *desc)
{
    return desc->chip->base + (desc - &desc->chip->desc[0]);
}
```

根据desc_to_gpio，结合上述，可知直接使用GPIO编号也可以表示不同的GPIO引脚, 就如（GPIO1，3）, 对应编号其实是35。内核定义了一组API用于相关操作，和gpiod系列半斤八两。
以下函数的本质大部分都是先将gpio编号转为gpio_desc，然后再调用前面的各种API。这里简单写几个常用的好了：
```c
/* gpio编号 ---> gpio_desc */
struct gpio_desc *gpio_to_desc(unsigned gpio)

/* <include/linux/of_gpio.h> */
/* 本质是调用: of_get_named_gpiod_flags(np, propname, index, NULL) */
static inline int of_get_named_gpio(struct device_node *np, 
                                    const char *propname, int index)

/* <drivers/gpio/gpiolib-legacy.c, inlcude/linux/gpio.h> */
int gpio_request(unsigned gpio, const char *label)
void gpio_free(unsigned gpio)

/* 和desc->flags无关, 这点与gpiod不一样, 需要注意实际电路逻辑电平到底是0还是1 */
static inline void gpio_set_value(unsigned int gpio, int value)
static inline int gpio_get_value(unsigned int gpio)
static inline int gpio_direction_input(unsigned gpio)
static inline int gpio_direction_output(unsigned gpio, int value)
static inline int gpio_to_irq(unsigned int gpio)

/* return (number >= 0) */
static inline bool gpio_is_valid(int number)
```

-----------------------------------------------------------------------------
#### 2.5. 中断
再来看一次设备树节点，还是原来的配方：
```c
gpio0: gpio@44e07000 {
    compatible = "ti,am4372-gpio","ti,omap4-gpio";
    reg = <0x44e07000 0x1000>;
    interrupts = <GIC_SPI 96 IRQ_TYPE_LEVEL_HIGH>;
    gpio-controller;
    #gpio-cells = <2>;
    interrupt-controller;
    #interrupt-cells = <2>;
    ti,hwmods = "gpio1";
    status = "disabled";
};
```

有一个interrupts属性，3个值：GIC_SPI，96，以及IRQ_TYPE_LEVEL_HIGH。第1个值在此前的篇章中已提过，它是GIC中断控制器的3种中断类型之一，与GIC_PPI（私有中断）、GIC_SGI（软中断）并列，属于外设相关的共享中断类型。对于我们armv7架构，中断资源一般按如下分布：
```
SGI: 0 ~ 15, 设备树不含GIC_SGI项;
PPI: 16 ~ 31, 设备树GIC_PPI项, 范围0 ~ 15, 故中断号映射时, 简单的方式就是 + 16;
SPI: 32 ~ 1019, 设备树GIC_SPI项, 范围0 ~ 987, 故中断号映射时, 简单的方式就是 + 32
```

设备树专门有一个文件定义这几个值，不过软中断SGI不包含在此，因为软中断由内核指派，已经确定，不能因为设备树去配置它。
```c
/* <include/dt-bindings/interrupt-controller/arm-gic.h> */
#define GIC_SPI         0
#define GIC_PPI         1
```

内核通过判断interrupts属性的第0个值是0还是1，就可以知道是哪一种中断类型了。第1个值96是中断号，在GIC_SPI里面，中断号范围是0 ~ 987，而gpio最常见的就是输入中断，96是gpio在GIC_SPI里面的硬件中断号，实际中断号应该是96 + 32 = 128。最后一个值，表示中断以什么方式触发；这个值其实没什么用，因为内核也可以自己定义触发方式，不一定需要依赖设备树的配置。
```c
/* <include/dt-bindings/interrupt-controller/irq.h> */
#define IRQ_TYPE_NONE           0
#define IRQ_TYPE_EDGE_RISING    1
#define IRQ_TYPE_EDGE_FALLING   2
#define IRQ_TYPE_EDGE_BOTH      (IRQ_TYPE_EDGE_FALLING | IRQ_TYPE_EDGE_RISING)
#define IRQ_TYPE_LEVEL_HIGH     4
#define IRQ_TYPE_LEVEL_LOW      8
```

##### 2.5.1. 虚拟中断号
设备树传入的是硬件中断号，也就是实实在在的，可直接写入寄存器的中断号；Linux内核不使用硬中断号，而是将其转化为虚拟中断号，通过虚拟中断号间接获得硬件中断号，再去操作中断控制器。
好，现在有两个问题：
- 1）虚拟中断号从哪来；
- 2）虚拟中断号如何对应硬件中断号。

我们知道，设备树节点可能会被转化为platform_device，这个操作在之前“platform总线”篇章中提过，是通过of_device_alloc函数完成的。可以截取函数部分内容，回忆一下：
```c
struct platform_device *of_device_alloc(struct device_node *np,
                            const char *bus_id, struct device *parent)
{
    struct platform_device *dev;
    int rc, i, num_reg = 0, num_irq;
    struct resource *res, temp_res;

    /* 创建一个platform_device */
    dev = platform_device_alloc("", -1);
    if (!dev)
        return NULL;

    /* 计算有多少组reg属性值, 一组reg属性(地址 + 长度)对应一个resources结构体 */
    while (of_address_to_resource(np, num_reg, &temp_res) == 0)
        num_reg++;
    /* 计算有多少个interrupts属性值, 一组irq属性也对应一个resources结构体 */
    num_irq = of_irq_count(np);

    /* Populate the resource table */
    if (num_irq || num_reg) {
        /* 为reg属性和interrupts属性申请分配resources数组 */
        res = kzalloc(sizeof(*res) * (num_irq + num_reg), GFP_KERNEL);
        if (!res) {
            platform_device_put(dev);
            return NULL;
        }

        /* 长度 */
        dev->num_resources = num_reg + num_irq;
        dev->resource = res;
        for (i = 0; i < num_reg; i++, res++) {
            /* reg属性逐组解析到resources */
            rc = of_address_to_resource(np, i, res);
            WARN_ON(rc);
        }

        /* 中断信息解析到resources */
        if (of_irq_to_resource_table(np, res, num_irq) != num_irq)
            pr_debug("not all legacy IRQ resources mapped for %s\n",
                 np->name);
    }

    return dev;
}
```

马上就可以看到有个of_irq_to_resource_table函数，就是它负责了IRQ到resources结构体的解析。
```c
/* drivers/of/irq.c */

/* 解析num_irq个irq */
of_irq_to_resource_table(np, res, num_irq)
         /* 解析单个irq */
    ---> of_irq_to_resource(dev, i, res);
```

其中：
```c
/* drivers/of/irq.c */

int of_irq_to_resource(struct device_node *dev, int index, struct resource *r)
{
    /* 硬中断号转化为虚拟中断号 */
    int irq = irq_of_parse_and_map(dev, index);

    if (r && irq) {
        const char *name = NULL;

        memset(r, 0, sizeof(*r));

        /* 获取name, 当做resource的name */
        of_property_read_string_index(dev, "interrupt-names", index, &name);

        /* resource结构体使用虚拟中断号 */
        r->start = r->end = irq;
        r->flags = IORESOURCE_IRQ | irqd_get_trigger_type(irq_get_irq_data(irq));
        r->name = name ? name : of_node_full_name(dev);
    }

    return irq;
}
```

现在便能回归本节的主题，虚拟中断号的映射方法。可以查看函数irq_of_parse_and_map：
```c
/*!
 * @brief   <drivers/of/irq.c>
 * @param   dev: 设备树节点
 * @param   index: 第几个中断资源
 */
unsigned int irq_of_parse_and_map(struct device_node *dev, int index)
{
    struct of_phandle_args oirq;

    /*! 
     * 解析当前设备树节点的第index个中断资源, 保存到out_irq->args[]中
     * irq资源即: interrupts = <GIC_SPI 96 IRQ_TYPE_LEVEL_LOW>
     *
     * out_irq->args[0] = GIC_SPI;
     * out_irq->args[1] = 96;
     * out_irq->args[2] = IRQ_TYPE_LEVEL_LOW;
     * out_irq->np = of_irq_find_parent(device);
     * out_irq->args_count = 3;
     */
    if (of_irq_parse_one(dev, index, &oirq))
        return 0;

    /* 传递oirq, 解析为虚拟中断号 */
    return irq_create_of_mapping(&oirq);
}
EXPORT_SYMBOL_GPL(irq_of_parse_and_map);
```

过程如下：
```c
irq_create_of_mapping(&old_irq)
    ---> domain = irq_find_host(irq_data->np);
    ---> domain->ops->xlate(domain, irq_data->np, irq_data->args, irq_data->args_count, &hwirq, &type);
    ---> virq = irq_domain_alloc_irqs(domain, 1, NUMA_NO_NODE, irq_data);
        ---> __irq_domain_alloc_irqs(domain, -1, nr_irqs, node, arg, false);
            ---> virq = irq_domain_alloc_descs(irq_base, nr_irqs, 0, node);
                ---> virq = irq_alloc_descs_from(hint, cnt, node);
```

内核中有一个全局数组allocated_irqs[]，是一个位图结构，用于管理所有的虚拟中断号。中断号的值与数组的偏移位一一对应。比如我们申请了一个虚拟中断号3，则数组allocated_irqs[0] & BIT(3)必然为true；又或者我们申请了一个虚拟中断号65，则数组allocated_irqs[2] & BIT(65 - 64)亦必然为true。申请一个新的虚拟中断号，就是从数组中找到第一个非1的位，将其置1占有后，返回其偏移值。

```c
#define DIV_ROUND_UP(n, d)      (((n) + (d) - 1) / (d))
#define BITS_PER_BYTE           8
#define BITS_TO_LONGS(nr)       DIV_ROUND_UP(nr, BITS_PER_BYTE * sizeof(long))

#define DECLARE_BITMAP(name,bits) \
            unsigned long name[BITS_TO_LONGS(bits)]

#define NR_IRQS                 16
#define IRQ_BITMAP_BITS         (NR_IRQS + 8196)

/* kernel/irq/irqdesc.c */
/* unsigned long allocated_irqs[257]; */
static DECLARE_BITMAP(allocated_irqs, IRQ_BITMAP_BITS);
```

继续我们的流程：
```c
virq = irq_alloc_descs_from(1, 1, -1);
    ---> irq_alloc_descs(-1, 1, 1, -1);
        ---> __irq_alloc_descs(-1, 1, 1, -1, THIS_MODULE);
            ---> start = bitmap_find_next_zero_area(allocated_irqs, IRQ_BITMAP_BITS, 1, 1, 0);
                ---> bitmap_find_next_zero_area_off(allocated_irqs, IRQ_BITMAP_BITS, 1, 1, 0, 0);
                         /* 从start开始, 找到第1个为0的bit */
                    ---> index = find_next_zero_bit(map, size, start);
                         /* 表示1组连续的bit */
                    ---> end = index + nr;
                         /* 从index开始, 找到第1个为1的bit */
                    ---> i = find_next_bit(map, end, index);

                 /* 回到__irq_alloc_descs; 置位操作 */
            ---> bitmap_set(allocated_irqs, start, cnt);
                 /*!
                  * start: 位图的索引, virq的起始;
                  * cnt: 从索引开始占有的bit数量, 即virq的个数
                  */
            ---> alloc_descs(start, cnt, node, owner);
```

以上函数便是通过查找全局数组allocated_irqs，将第1个为0的bit的偏移位置交给index， 即index表示这是数组的第几个bit；若找遍了数组也没找到，整个位图都是1 （allocated_irqs[0 ... (sizeof(allocated_irqs) / 32)] = 0xffffffff），则无法再分配，返回error；如果找到，取终点end = index + nr，调用find_next_bit，要求从该index开始找到第1个为1的bit，要是找到的bit的索引小于end，则说明无法分配一个长度为nr的连续空间，只有在index ~ （index + nr）这个范围的bit都还没有被别人使用的情况下，才能正确完成分配。
bitmap_set：将刚才找到的index ~ （index + nr）区间的所有bit全部置1，表示它们已经被我占领了。

展开看一下alloc_descs：
```c
/* kernel/irq/irqdesc.c */

static int alloc_descs(unsigned int start, unsigned int cnt, int node, struct module *owner)
{
    struct irq_desc *desc;
    int i;

    for (i = 0; i < cnt; i++) {
        /* 每个irq都是对应一个desc; node = -1 */
        desc = alloc_desc(start + i, node, owner);
        if (!desc)
            goto err;

        mutex_lock(&sparse_irq_lock);
        /* 插入基数树radix_tree, 以便管理和后期快速查找 */
        irq_insert_desc(start + i, desc);
        mutex_unlock(&sparse_irq_lock);
    }
    return start;

err:
    ...
    return -ENOMEM;
}

/* 其中： */
static struct irq_desc *alloc_desc(int irq, int node, struct module *owner)
{
    struct irq_desc *desc;
    ...

    /* 分配一个irq_desc */
    desc = kzalloc_node(sizeof(*desc), gfp, node);
    ...

    /* 初始化irq_desc */
    /* irq: 本中断资源对应的虚拟中断号 */
    desc_set_defaults(irq, desc, node, owner);
    return desc;

    ...
}
```

最终通过函数desc_set_defaults，将虚拟中断号保存到irq_desc结构体的irq_data成员中。
```c
static void desc_set_defaults(unsigned int irq, struct irq_desc *desc, 
                                int node, struct module *owner)
{
    int cpu;

    desc->irq_data.irq = irq;
    desc->irq_data.chip = &no_irq_chip;
    desc->irq_data.chip_data = NULL;
    desc->irq_data.handler_data = NULL;
    desc->irq_data.msi_desc = NULL;
    irq_settings_clr_and_set(desc, ~0, _IRQ_DEFAULT_INIT_FLAGS);
    irqd_set(&desc->irq_data, IRQD_IRQ_DISABLED);
    desc->handle_irq = handle_bad_irq;
    desc->depth = 1;
    desc->irq_count = 0;
    desc->irqs_unhandled = 0;
    desc->name = NULL;
    desc->owner = owner;

    for_each_possible_cpu(cpu) {
        *per_cpu_ptr(desc->kstat_irqs, cpu) = 0;
    }

    desc_smp_init(desc, node);
}
```

逐层返回后，回到一开始的irq_create_of_mapping函数，还有一个函数没有调用，要用它将硬件中断号和虚拟中断号绑定到一块。
```c
/* kernel/irq/irqdomain.c */

unsigned int irq_create_mapping(struct irq_domain *domain, irq_hw_number_t hwirq)
{
    struct device_node *of_node;
    int virq;

    /* 获取当前中断控制器 */
    if (domain == NULL)
        domain = irq_default_domain;
    if (domain == NULL) {
        return 0;
    }

    of_node = irq_domain_get_of_node(domain);

    /* 检查当前硬件中断号是否已经映射 */
    virq = irq_find_mapping(domain, hwirq);
    if (virq) {
        return virq;
    }

    /* 申请虚拟中断号, 构建irq_desc */
    virq = irq_domain_alloc_descs(-1, 1, hwirq, of_node_to_nid(of_node), NULL);
    if (virq <= 0) {
        return 0;
    }

    /* 绑定虚拟中断号和硬件中断号 */
    if (irq_domain_associate(domain, virq, hwirq)) {
        irq_free_desc(virq);
        return 0;
    }

    return virq;
}
EXPORT_SYMBOL_GPL(irq_create_mapping);
```

irq_domain_associate的核心代码就是这几句：
```c
    /* 从虚拟中断号构成的基数树中取出"&irq_desc->irq_data" */
    struct irq_data *irq_data = irq_get_irq_data(virq);
    ...

    /* 保存硬件中断号 */
    irq_data->hwirq = hwirq;
    irq_data->domain = domain;

    ...
    /* 作为线性数组保存, 或者以硬件中断号链接成基数树 */
    if (hwirq < domain->revmap_size) {
        domain->linear_revmap[hwirq] = virq;
    } else {
        mutex_lock(&revmap_trees_mutex);
        radix_tree_insert(&domain->revmap_tree, hwirq, irq_data);
        mutex_unlock(&revmap_trees_mutex);
    }
```

##### 2.5.2. request_irq
先来认识几个常见的定义：
```c
/* 中断服务程序的返回值 */
enum irqreturn {
    IRQ_NONE        = (0 << 0),
    IRQ_HANDLED     = (1 << 0),
    IRQ_WAKE_THREAD = (1 << 1),
};

typedef enum irqreturn          irqreturn_t;
#define IRQ_RETVAL(x)           ((x) ? IRQ_HANDLED : IRQ_NONE)

typedef irqreturn_t             (*irq_handler_t)(int, void *);

/* 无 */
#define IRQF_TRIGGER_NONE       0x00000000      
/* 上升沿触发 */
#define IRQF_TRIGGER_RISING     0x00000001      
/* 下降沿触发 */
#define IRQF_TRIGGER_FALLING    0x00000002      
/* 高电平触发 */
#define IRQF_TRIGGER_HIGH       0x00000004      
/* 低电平触发 */
#define IRQF_TRIGGER_LOW        0x00000008      

/* 各种触发方式的掩码 */
#define IRQF_TRIGGER_MASK       0x0000000f      

/* 多个设备共享一个中断线, 共享的所有中断都必须指定此标志; 最终通过dev参数区分 */
#define IRQF_SHARED             0x00000080      
/* 只触发一次, 不会有第二次 */
#define IRQF_ONESHOT            0x00002000      
```

内核使用虚拟中断号来申请中断：
```c
/*!
 * @brief   定义于<include/linux/interrupt.h>
 * @param   irq: 虚拟中断号
 * @param   handler: 中断服务程序, 回调函数指针
 * @param   flags: 触发标志, 如:
 *                      IRQF_TRIGGER_RISING, IRQF_TRIGGER_FALLING, 
 *                      IRQF_TRIGGER_HIGH, IRQF_TRIGGER_LOW等
 * @param   name: 名称, 设置后可在/proc/interrupts文件中看到它
 * @param   dev: 私有变量, 可传入自定义变量地址, 中断服务程序可以获取它
 * @retval  0: success; -EBUSY: have requested; other: fail
 */
static inline int __must_check request_irq(unsigned int irq, 
                                        irq_handler_t handler, unsigned long flags,
                                        const char *name, void *dev)
{
    /* 本质是一个线程化中断, 不设置下半部即可 */
    return request_threaded_irq(irq, handler, NULL, flags, name, dev);
}
```

request_threaded_irq是一个线程化中断申请函数，原型为：
```c
/*!
 * @brief   定义于<kernel/irq/manage.c>
 * @param   irq: 虚拟中断号
 * @param   handler: 中断服务程序, 回调函数指针
 * @param   thread_fn: 中断下半部, 建立一个线程处理
 * @param   irqflags, devname, dev_id: 同request_irq
 */
int request_threaded_irq(unsigned int irq, 
                irq_handler_t handler, irq_handler_t thread_fn, 
                unsigned long irqflags, const char *devname, void *dev_id);
```

handler是实际的中断回调函数，thread_fn则是为创建内核线程提供的回调函数。也就是为中断提供了两个回调函数，在handler执行完成后，再启动thread_fn去执行；不同的是，handler是中断触发后立即执行，而thread_fn需要等线程调度到达之后才能执行，存在一定的时间滞后。将立即执行的handler称为中断上半部，或称顶半部；将延后执行的thread_fn称为中断下半部，或称底半部。中断下半部不一定非得是thread_fn，任何可以在handler之后再执行的函数，都可以被称为下半部。比如我们上一章提过的“工作队列”，它自身是一个内核线程，我们完全可以在中断上半部即将执行完之前，启动工作队列，将后续工作交给队列执行。这里工作队列便成为了中断下半部。
request_threaded_irq使用时可能会引起睡眠，不能在中断中使用（不能再中断服务程序中申请中断！）。

既然有申请，就有释放：
```c
/*!
 * 若中断为共享(IRQF_SHARED), dev参数用于区分具体的中断; 
 * 共享中断只有在释放最后中断处理函数时才会被禁止掉
 * 若中断非共享, free_irq会删除中断处理函数并且禁止中断
 */
void free_irq(unsigned int irq, void *dev);
```

使能/关闭中断：
```c
/* 使能中断号为irq的中断(kernel/irq/manage.c) */
void enable_irq(unsigned int irq)

/*! 
 * 禁止中断号为irq的中断(kernel/irq/manage.c), 
 * 需等待当前正在执行的中断处理函数执行完才返回
 * (想要快点disable成功, 就得保佑不要再有中断函数触发) 
 */
void disable_irq(unsigned int irq)

/*!
 * 禁止中断号为irq的中断(kernel/irq/manage.c), 
 * 调用完立即返回, 不等待中断处理函数执行完 
 */
void disable_irq_nosync(unsigned int irq)

/* <include/linux/irqflags.h> */
local_irq_enable()              /* 使能全局中断 */
local_irq_disable()             /* 禁止全局中断 */
local_irq_save(flags)           /* 禁止全局中断, 并将当前中断状态保存到flags */
local_irq_restore(flags)        /* 恢复全局中断, 并将当前中断状态从flags恢复 */
```

##### 2.5.3. 软中断
内核定义了10个软中断：
```c
/* include/linux/interrupt.h */

enum
{
    HI_SOFTIRQ  = 0,            /* 高优先级中断 */
    TIMER_SOFTIRQ = 1,          /* 定时器软中断 */
    NET_TX_SOFTIRQ = 2,         /* 网络数据发送中断 */
    NET_RX_SOFTIRQ = 3,         /* 网络数据接收中断 */
    BLOCK_SOFTIRQ = 4,
    BLOCK_IOPOLL_SOFTIRQ = 5,
    TASKLET_SOFTIRQ = 6,        /* tasklet */
    SCHED_SOFTIRQ = 7,          /* 调度软中断 */
    HRTIMER_SOFTIRQ = 8,        /* 高精度定时器软中断 */
    RCU_SOFTIRQ = 9,            /* RCU软中断 */

    NR_SOFTIRQS = 10            /* 软中断总数 = 10 */
};
```

每个软中断对应一个中断服务程序，使用softirq_action来表示：
```c
/* include/linux/interrupt.h */
struct softirq_action
{
    void (*action)(struct softirq_action *);
};

/* kernel/softirq.c */
/* 每一个softirq_vec对应一个软中断服务函数action */
static struct softirq_action softirq_vec[NR_SOFTIRQS] __cacheline_aligned_in_smp;

const char * const softirq_to_name[NR_SOFTIRQS] = {
    "HI", "TIMER", "NET_TX", "NET_RX", "BLOCK", "BLOCK_IOPOLL",
    "TASKLET", "SCHED", "HRTIMER", "RCU"
};
```

注册一个软中断（将中断服务函数注册到全局数组）：
```c
void open_softirq(int nr, void (*action)(struct softirq_action *))
{
    /* nr: 软中断号 */
    softirq_vec[nr].action = action;
}
```

触发/启动软中断：
```c
/* nr: 软中断号 (HI_SOFTIRQ ~ (NR_SOFTIRQS - 1)) */
void raise_softirq(unsigned int nr);
```

##### 2.5.4. tasklet
tasklet是软中断（TASKLET_SOFTIRQ）的其中一个，使用结构体tasklet_struct描述：
```c
/* <include/linux/interrupt.h> */

struct tasklet_struct
{
    struct tasklet_struct *next;        /* tasklet链表 */
    unsigned long state;
    atomic_t count;                     /* 0: 激活状态; 其他: 非激活状态 */
    void (*func)(unsigned long);        /* 中断服务函数 */
    unsigned long data;                 /* 私有变量地址, func会获得它 */
};
```

每个tasklet对应一个func函数成员，各tasklet通过next成员连接成一个单向链表。注册新的tasklet，本质就是插入到现有的单向链表尾部；内核将在合适的时机调用某个tasklet的函数tasklet->func(tasklet->data)。
虽然是单向链表，但tasklet并不是轮询处理的方式，而是采用无差别的队列机制，有中断时才执行，不需要循环查表。tasklet具有如下特征：
- 1）不限制数量，不循环查表，支持SMP，效率高；
- 2）软中断在内核编译后被确定，内核运行过程中是不能新增软中断的（加载模块就是在运行时）； tasklet类似于链表，可在运行时增删；
- 3）多个不同类型的tasklet可以并行在多个CPU上；一种特定类型的tasklet只能运行在一个CPU上。

执行过程：
```
中断触发 ---> 中断上半部执行 ---> tasklet_schedule ---> 中断下半部执行
```

开发者可使用如下接口定义、启用一个tasklet：
```c
#define DECLARE_TASKLET(name, func, data) \
    struct tasklet_struct name = { NULL, 0, ATOMIC_INIT(0), func, data }
    
/* 初始化 */
void tasklet_init(struct tasklet_struct *t, 
                void (*func)(unsigned long), unsigned long data);

/* 判断state是否已置TASKLET_STATE_SCHED, 再调用__tasklet_schedule */
static inline void tasklet_schedule(struct tasklet_struct *t);

/* 杀死/移除tasklet, 在此之前会等待tasklet执行完毕; 该函数会引起休眠, 需慎用 */
void tasklet_kill(struct tasklet_struct *t);
```

示例：
```c
struct template_struct
{
    struct tasklet_struct tasklet;
    int irq;
    int gpio;
}

void tempalte_tasklet_func(unsigned long args)
{
    pr_debug("exec tasklet functions\n");
}

irqreturn_t template_irq_handler(int irq, void *dev)
{
    struct template_struct *template = (struct template_struct *)dev;

    ...
    
    tasklet_schedule(&template->tasklet);
}

static int template_open(struct inode *inode, struct file *filp)
{
    struct template_struct *template = (struct template_struct *)
                        kzalloc(sizeof(struct template_struct *), GFP_KERNEL);
    int ret;
    
    if (IS_ERR(template))
        return PTR_ERR(template);
        
    ret = request_irq(template->irq, template_irq_handler, 
                        IRQF_TRIGGER_FALLING, "template", template);
    if (ret)
        return -EAGAIN;
        
    tasklet_init(&template->tasklet, 
                        tempalte_tasklet_func, (unsigned long)template);
    filp->private = template;
}

static int template_close(struct inode *inode, struct file *filp)
{
    struct template_struct *template = (struct template_struct *)filp->private;
    
    if (IS_ERR(template))
        return -EINVAL;

    tasklet_kill(&template->tasklet);
    
    free_irq(template->irq, template);
    kfree(template);
}
```

-----------------------------------------------------------------------------
#### 2.6. pwm
内核应支持PWM：CONFIG_PWM=y；
```c
Device Drivers  --->
    [*] Pulse-Width Modulation (PWM) Support  --->
```

头文件：#include <linux/pwm.h>

##### 2.6.1. pwm_device
一个pwm设备用一个pwm_device结构体描述：
```c
struct pwm_device {
    const char      *label;
    unsigned long   flags;
    unsigned int    hwpwm;
    unsigned int    pwm;
    struct pwm_chip *chip;
    void            *chip_data;

    /* 单位: ns */
    unsigned int    period;
    /* 单位: ns */
    unsigned int    duty_cycle;
    enum pwm_polarity   polarity;
};
```

其中：
```c
struct pwm_chip {
    struct device *dev;
    struct list_head list;

    /* 操作函数集, 类似于file_operations */
    const struct pwm_ops *ops;
    int base;
    unsigned int npwm;

    struct pwm_device *pwms;

    struct pwm_device *(*of_xlate)(struct pwm_chip *pc, 
                            const struct of_phandle_args *args);
    unsigned int of_pwm_n_cells;
    bool can_sleep;
};

/* 操作函数集 */
struct pwm_ops {
    int (*request)(struct pwm_chip *chip, struct pwm_device *pwm);
    void (*free)(struct pwm_chip *chip, struct pwm_device *pwm);
    int (*config)(struct pwm_chip *chip, struct pwm_device *pwm, int duty_ns, int period_ns);

    int (*set_polarity)(struct pwm_chip *chip, struct pwm_device *pwm, enum pwm_polarity polarity);

    int (*enable)(struct pwm_chip *chip, struct pwm_device *pwm);
    void (*disable)(struct pwm_chip *chip, struct pwm_device *pwm);
    struct module *owner;
};
```

##### 2.6.2. pwm_chip
pwm_chip表示一个pwm接口，一块CPU可能存在多个接口，如pwm1、pwm2，...，在设备树中体现为多个pwm节点，如：
```c
/* <arch/arm/boot/dts/am4372.dtsi> */

epwmss0: epwmss@48300000 {
    compatible = "ti,am4372-pwmss","ti,am33xx-pwmss";
    reg = <0x48300000 0x10>;
    #address-cells = <1>;
    #size-cells = <1>;
    ranges;
    ti,hwmods = "epwmss0";
    status = "disabled";

    ehrpwm0: pwm@48300200 {
        compatible = "ti,am4372-ehrpwm",
                     "ti,am3352-ehrpwm",
                     "ti,am33xx-ehrpwm";
        #pwm-cells = <3>;
        reg = <0x48300200 0x80>;
        clocks = <&ehrpwm0_tbclk>, <&l4ls_gclk>;
        clock-names = "tbclk", "fck";
        status = "disabled";
    };
};
```

ehrpwm0就可以被描述为一个pwm_chip。你可以在platform_driver匹配的时候设置npwms成员的值为1，那么pwm_device也将只有一个。其实一般来说，一个pwm端口只能支持一个pwm设备（比如背光、蜂鸣器），当端口被“request”之后，其他设备便不能再使用了。

Linux提供了一套API用于操作pwm：
- 1）注册pwm_chip
```c
/* <drivers/pwm/core.c> */

/* 调用前需先初始化chip, 包括pwm_ops */
int pwmchip_add(struct pwm_chip *chip)
{
    struct pwm_device *pwm;
    unsigned int i;
    int ret;

    ...

    /* 查询全局数组allocated_pwms, 是否有空闲bit可申请 */
    ret = alloc_pwms(chip->base, chip->npwm);
    if (ret < 0)
        goto out;

    /* 分配pwm_device, 数量为npwm */
    chip->pwms = kzalloc(chip->npwm * sizeof(*pwm), GFP_KERNEL);
    if (!chip->pwms) {
        ret = -ENOMEM;
        goto out;
    }

    /* 起始pwm号: 在全局数组allocated_pwms[]的第几个bit */
    chip->base = ret;

    for (i = 0; i < chip->npwm; i++) {
        pwm = &chip->pwms[i];

        /* 初始化每一个pwm_device */
        pwm->chip = chip;
        pwm->pwm = chip->base + i;
        pwm->hwpwm = i;

        /* 根据pwm号插入到全局基数树pwm_tree */
        radix_tree_insert(&pwm_tree, pwm->pwm, pwm);
    }

    /* 将allocated_pwms[]查询的到的空闲bit占用掉 */
    bitmap_set(allocated_pwms, chip->base, chip->npwm);

    /* 将当前pwm_chip插入到全局chip链表 */
    INIT_LIST_HEAD(&chip->list);
    list_add(&chip->list, &pwm_chips);

    ...
}
EXPORT_SYMBOL_GPL(pwmchip_add);
```

- 2）移除pwm_chip
```c
/* <drivers/pwm/core.c> */

int pwmchip_remove(struct pwm_chip *chip)
{
    unsigned int i;
    int ret = 0;

    ...

    for (i = 0; i < chip->npwm; i++) {
        struct pwm_device *pwm = &chip->pwms[i];

        /* 若当前pwm_device已经被request且未释放, 不可以强制移除 */
        if (test_bit(PWMF_REQUESTED, &pwm->flags)) {
            ret = -EBUSY;
            goto out;
        }
    }

    /* 从全局chip链表中脱离 */
    list_del_init(&chip->list);

    if (IS_ENABLED(CONFIG_OF))
        of_pwmchip_remove(chip);

    /* 从基数树中脱离, 并释放pwm_device, 解除在全局数组allocated_pwms[]中的占位 */
    free_pwms(chip);

    ...
}
EXPORT_SYMBOL_GPL(pwmchip_remove);
```

- 3）申请pwm
```c
/*!
 * @param   pwm_id: 通道号, 第几个pwm
 * @param   label: pwm设备的名称
 * @note    本质是调用: pwm->chip->ops->request(pwm->chip, pwm)
 */
struct pwm_device *pwm_request(int pwm_id, const char *label);
```

- 4）配置pwm
```c
/*!
 * @param   pwm: 由pwm_request分配
 * @param   duty_ns: 占空比(高电平时间)
 * @param   period_ns: 周期
 * @note    本质是调用: pwm->chip->ops->config(pwm->chip, pwm, duty_ns, period_ns)
 */
int pwm_config(struct pwm_device *pwm, int duty_ns, int period_ns); 

/* 仅设置周期 */
static inline void pwm_set_period(struct pwm_device *pwm, unsigned int period);
/* 仅设置占空比 */
static inline void pwm_set_duty_cycle(struct pwm_device *pwm, unsigned int duty)
```

- 5）使能pwm
```c
/* 本质是调用: pwm->chip->ops->enable(pwm->chip, pwm) */
int pwm_enable(struct pwm_device *pwm);
```

- 6）禁止pwm
```c
/* 本质是调用: pwm->chip->ops->disable(pwm->chip, pwm) */
void pwm_disable(struct pwm_device *pwm);
```

- 7）释放pwm
```c
/* 本质是调用: pwm->chip->ops->disable(pwm->chip, free) */
void pwm_free(struct pwm_device *pwm);
```

修改占空比、周期可通过应用层调用ioctl实现。
一个简单的驱动程序写法如下：
```c
static struct pwm_device *mypwm;

static int __init template_init(void)
{
    /* pwm_id表示通道号: pwm1; label为自定义设备名称 */
    mypwm = pwm_request(1, "backlight");

    /* 高电平时间5000ns, 周期10000ns */
    pwm_config(mypwm, 5000, 10000);
    pwm_enable(mypwm);
}

static void __exit template_exit(void)
{
    pwm_disable(mypwm);
    pwm_free(mypwm);
}
```

-----------------------------------------------------------------------------
#### 2.7. 输入设备
##### 2.7.1. input_value
输入设备，包括鼠标、按键、键盘、触屏，...，都属于这一类。输入设备一般可以总结为3个内容：输入设备的类型、输入值的类型、输入值，我们可以简单做个表格：

| 设备类型 | 鼠标 | 键盘 | 触屏 |
| ------- | ---- | ---- | ---- |
| 输入值类型（代码）| 左键 | 空格键 | x方向的坐标 |
| 输入值（数据） | 按下/松开：1/0 | 按下/松开：1/0 | 坐标值 |

内核中有一个结构描述它们：
```c
struct input_value {
    __u16 type;         /* 类型 */
    __u16 code;         /* 代码 */
    __s32 value;        /* 数据 */
};
```

类型包括：
```c
/* <include/uapi/linux/input.h> */

#define EV_SYN          0x00
#define EV_KEY          0x01
#define EV_REL          0x02
#define EV_ABS          0x03
#define EV_MSC          0x04
#define EV_SW           0x05
#define EV_LED          0x11
#define EV_SND          0x12
#define EV_REP          0x14
#define EV_FF           0x15
#define EV_PWR          0x16
#define EV_FF_STATUS   0x17
#define EV_MAX          0x1f
#define EV_CNT          (EV_MAX + 1)
```

根据英文缩写便能知道它们的大致意思，比如EV_SYN是用于同步的，当一个输入事件上报完成后，通过再发送一个同步事件表示结束；EV_KEY、EV_REL、EV_ABS则分别表示按键（包括键盘）、相对坐标（鼠标）和绝对坐标（触屏）。简单展示一下这4种类型所对应的code（输入值类型）：

- 1）EV_SYN
```c
#define SYN_REPORT          0
#define SYN_CONFIG          1
#define SYN_MT_REPORT       2
#define SYN_DROPPED         3
#define SYN_MAX             0xf
#define SYN_CNT             (SYN_MAX+1)
```

- 2）EV_KEY
```c
#define KEY_ESC             1
#define KEY_1               2
#define KEY_0               11
#define BTN_0               0x100
#define KEY_MAX             0x2ff
#define KEY_CNT             (KEY_MAX+1)
```

- 3）EV_REL
```c
#define REL_X               0x00
#define REL_Y               0x01
#define REL_Z               0x02
#define REL_MISC            0x09
#define REL_MAX             0x0f
#define REL_CNT             (REL_MAX+1)
```

- 4）EV_ABS
```c
#define ABS_X               0x00
#define ABS_Y               0x01
#define ABS_Z               0x02
#define ABS_MT_SLOT         0x2f
#define ABS_MT_POSITION_X   0x35
#define ABS_MT_POSITION_Y   0x36
```

##### 2.7.2. input_dev
一个输入设备用一个input_dev结构体描述：
```c
struct input_dev {
    const char *name;
    const char *phys;
    const char *uniq;
    struct input_id id;

    unsigned long propbit[BITS_TO_LONGS(INPUT_PROP_CNT)];

    /* 事件位图, 每1个bit表示一个事件类型(type), 扩展为多个32位数组; 下同 */
    unsigned long evbit[BITS_TO_LONGS(EV_CNT)];
    /* 按键/按钮, 值只有0和1 */
    unsigned long keybit[BITS_TO_LONGS(KEY_CNT)];
    /* 相对坐标, 常见于鼠标 */
    unsigned long relbit[BITS_TO_LONGS(REL_CNT)];
    /* 绝对坐标, 常见于触屏 */
    unsigned long absbit[BITS_TO_LONGS(ABS_CNT)];
    ...

    unsigned int repeat_key;
    struct timer_list timer;

    int rep[REP_CNT];

    struct input_mt *mt;
    /* abs类型使用, 调用input_set_abs_params函数会对其分配地址 */
    struct input_absinfo *absinfo;
    ...

    unsigned long key[BITS_TO_LONGS(KEY_CNT)];
    ...

    int (*open)(struct input_dev *dev);
    void (*close)(struct input_dev *dev);
    int (*flush)(struct input_dev *dev, struct file *file);
    int (*event)(struct input_dev *dev, unsigned int type, unsigned int code, int value);    
    ...

    spinlock_t event_lock;
    ...

    struct device dev;

    struct list_head    h_list;
    struct list_head    node;

    unsigned int num_vals;
    unsigned int max_vals;
    struct input_value *vals;
    ...
};

#define to_input_dev(d)     container_of(d, struct input_dev, dev)
```

分配一个input_dev：
```c
struct input_dev __must_check *input_allocate_device(void);
struct input_dev __must_check *devm_input_allocate_device(struct device *);
```

销毁一个input_dev：
```c
void input_free_device(struct input_dev *dev);
```

注册input_dev：
```c
int __must_check input_register_device(struct input_dev *);
```

注销input_dev：
```c
void input_unregister_device(struct input_dev *);
```

也可以保存和取出私有变量，这在驱动程序函数调用时十分有用：
```c
static inline void *input_get_drvdata(struct input_dev *dev)
{
    return dev_get_drvdata(&dev->dev);
}

static inline void input_set_drvdata(struct input_dev *dev, void *data)
{
    dev_set_drvdata(&dev->dev, data);
}
```

和platform_xxx_drvdata原理相同，本质都是调用dev_get_drvdata(&dev->dev)或dev_set_drvdata(&dev->dev, data)。
input_dev除了open、close这些操作函数接口之外，还有几个比较重要的成员，分别是evbit、keybit，...，当输入设备为按键时，应设置keybit[]数组中对应的某一bit，以使能监视；当输入设备为鼠标或触屏时，则对应设置relbit[]和absbit[]。比如我们要配置触屏（单点电阻屏）作为输入设备，可以这么写：
```c
    struct input_dev *input;
    int ret;

    input = devm_input_allocate_device(void);
    if (IS_ERR(input))
        return -EINVAL;

    input->name = "template";
    input->phys = "template/input0";
    input->id.bustype = BUS_I2C;
    input->open = template_open;
    input->close = template_close;

    /* 输入1: 触屏, KEY类型, 触屏code */
    set_bit(EV_KEY, input->evbit);
    set_bit(BTN_TOUCH, input->keybit);

    /* 输入2: 绝对坐标, ABS类型, X/Y/压力code */
    set_bit(EV_ABS, input->evbit);
    input_set_abs_params(input, ABS_X, 0, 4095, 5, 0);
    input_set_abs_params(input, ABS_Y, 0, 4095, 5, 0);
    input_set_abs_params(input, ABS_PRESSURE, 0, 4095, 5, 0);

    ret = input_register_device(input);
    if (ret < 0)
        return -ENOMEM;
```

其中：
```c
/*!
 * @brief   设置abs类型的参数
 * @param   dev: 输入子系统设备地址
 * @param   axis: 事件代码, 如ABS_X
 * @param   min: 最小值, 如X坐标的最小值, 一般是0
 * @param   max: 最大值, 如X坐标的最大值; 若AD精度为12位, 这里一般是4095
 * @param   fuzz: 数据偏差范围, [-fuzz, fuzz]
 * @param   flat: 中心平滑位置, 一般是0
 */
void input_set_abs_params(struct input_dev *dev, 
                    unsigned int axis, int min, int max, int fuzz, int flat);
```

输入1（触屏按下/抬起）的两个set_bit调用也可以换成下面这个函数，它可以根据类型设置code（本质是switch ... case）：
```c
void input_set_capability(struct input_dev *dev, unsigned int type, unsigned int code);

/* 示例: */
input_set_capability(input, EV_KEY, BTN_TOUCH);
```

##### 2.7.3. 事件报告
每一个输入事件，都可以通过input_event函数完成上报：
```c
void input_event(struct input_dev *dev, 
                unsigned int type, unsigned int code, int value)
{
    unsigned long flags;

    /*!
     * 检查type是否支持, 即: type < EV_MAX; 
     * 并检查evbit位图的第type位是否为1, 以确定此事件类型是否已报备 
     */
    if (is_event_supported(type, dev->evbit, EV_MAX)) {
        spin_lock_irqsave(&dev->event_lock, flags);
        input_handle_event(dev, type, code, value);
        spin_unlock_irqrestore(&dev->event_lock, flags);
    }
}
EXPORT_SYMBOL(input_event);
```

比如上报按键：
```c
/* 事件: key */
static inline void input_report_key(struct input_dev *dev, 
                                    unsigned int code, int value)
{
    /* type: EV_KEY; code: KEY_0, ...; value: 0/1 */
    input_event(dev, EV_KEY, code, !!value);
}
```

上报同步事件：
```c
/* 事件: sync (一般在事件上报后调用, 以表明一个事件的结束; sync上报数据为: 0000) */
static inline void input_sync(struct input_dev *dev)
{
    /* type: EV_SYN; code: SYN_REPORT; value: 0 */
    input_event(dev, EV_SYN, SYN_REPORT, 0);
}
```

还有相对坐标和绝对坐标：
```c
/* 上报相对坐标 */
static inline void input_report_rel(struct input_dev *dev, 
                                    unsigned int code, int value);
/* 上报绝对坐标 */
static inline void input_report_abs(struct input_dev *dev, 
                                    unsigned int code, int value);
```

以后只需调用input_report_key、input_sync，...，就可以上报事件，不需要再单独使用input_event传入type和code。
值得一提的是，当输入设备是多点电容触摸屏时，内核有另一套接口上报事件：
```c
/* 多点同步 */
static inline void input_mt_sync(struct input_dev *dev);
/* 上报点数. slot: 表示多点数据的第几点  */
static inline void input_mt_slot(struct input_dev *dev, int slot);

/*！
 * 上报状态. 
 * tool_type: 触屏的工具, 如手指(MT_TOOL_FINGER), 画笔(MT_TOOL_PEN), ...; 
 * active: 连续触屏(true), 无触屏/触屏抬起(false) 
 */
void input_mt_report_slot_state(struct input_dev *dev, 
                                unsigned int tool_type, bool active);

/* 点数有效性. use_count: 点数有效(true), 点数无效/点数超出上限(false) */
void input_mt_report_pointer_emulation(struct input_dev *dev, bool use_count);

/*！
 * 初始化点数属性. 
 * num_slots: 点数上限, 比如5点(MAX_SUPPORT_POINTS); 
 * flags: 点数来源(触屏: INPUT_MT_DIRECT) 
 */
int input_mt_init_slots(struct input_dev *dev, 
                        unsigned int num_slots, unsigned int flags);

/* 与input_mt_init_slots对应 */
void input_mt_destroy_slots(struct input_dev *dev);
```

##### 2.7.4. input_handler
除input_dev之外，还有用于事件处理的struct input_handler，及与input_dev构建桥梁的struct input_handle；直接看内核初始化流程即可知道它们之间的关系。
1）先注册input_handler：input_register_handler。
```c
/* <drivers/input/evdev.c> */

static const struct input_device_id evdev_ids[] = {
    { .driver_info = 1 },   /* Matches all devices */
    { },                    /* Terminating zero entry */
};

/* evdev的事件处理函数集 */
static struct input_handler evdev_handler = {
    .event          = evdev_event,
    .events         = evdev_events,
    .connect        = evdev_connect,
    .disconnect     = evdev_disconnect,
    .legacy_minors  = true,
    .minor          = EVDEV_MINOR_BASE,
    .name           = "evdev",
    .id_table       = evdev_ids,
};

static int __init evdev_init(void)
{
    return input_register_handler(&evdev_handler);
}

static void __exit evdev_exit(void)
{
    input_unregister_handler(&evdev_handler);
}
```

其中input_register_handler原型如下：
```c
int input_register_handler(struct input_handler *handler)
{
    ...
    /* 插入到input_handler_list全局操作链表 */
    list_add_tail(&handler->node, &input_handler_list);
    
    ...
    /* 从input_dev_list全局设备链表中依次取出input_dev, 与handler进行匹配 */
    list_for_each_entry(dev, &input_dev_list, node) {
        input_attach_handler(dev, handler);
    }
    
    ...
}
```

暂时先不理会input_attach_handler；但input_dev_list是一个全局链表，前面的链表项其实就是我们在调用input_register_device的时候，将input_dev给挂接到了这前面。其实你从“input_register_device”这个函数名应该也能想到，这是一个注册输入“设备”的函数，但我们如果是在写输入设备的“驱动”，那对应的注册“驱动”的函数接口是什么呢？前面描述input_dev的时候根本也没有提到过！
其实evdev_handler就是我们的驱动程序，input_attach_handler函数就是内核用来注册字符设备驱动、创建cdev结构体的。即，input_dev的驱动程序已经由内核写好，开发者只要提供input_dev即可，任何的input_dev均共用同一个驱动程序，且input_dev注册时，本质就是与input_handler进行匹配，并执行input_attach_handler。

2）我们知道创建和注册input_dev需要如下两步：
```c
my_input = input_allocate_device();
...
input_register_device(my_input);
```

不妨看一看input_register_device的内容：
```c
int input_register_device(struct input_dev *dev)
{
    ...
    error = device_add(&dev->dev);

    ...
    /* 插入到input_dev_list全局设备链表 */
    list_add_tail(&dev->node, &input_dev_list);
    
    ...
    /* 从input_handler_list全局操作链表中依次取出handler, 与input_dev进行匹配 */
    list_for_each_entry(handler, &input_handler_list, node) {
        input_attach_handler(dev, handler);
    }
    
    ...
}
```

除了device_add这个设备注册的常规操作之外，其他内容和input_register_handler简直是一个模子刻出来的，只不过它这里是在取出全局链表input_handler_list中的每一项。即，如果input_dev先一步注册（比input_handler早），则由晚一点的input_register_handler来匹配input_dev；当然，由于驱动程序evdev是内核提供，很大概率会比input_dev早，故一般由input_register_device来找input_handler。

3）不管谁早谁晚，匹配的机制是一样的。input_handler和input_dev都将调用input_attach_handler，其实这就类似于platform_device和platform_driver。
```c
static int input_attach_handler(struct input_dev *dev, 
                                struct input_handler *handler)
{
    const struct input_device_id *id;
    ...
    
    /*!
     * 函数内部有一句: 
     *  if (!handler->match || handler->match(handler, dev)) { 
     *      return id; 
     *  }
     * 对于evdev_handler而言, 确实没有定义match函数 ===>
     *              故evdev_handler可以匹配所有input_dev
     * ===> id = &evdev_ids[0]
     */    
    id = input_match_device(handler, dev);
    ...
    
    /* 关键函数, 输入设备<字符设备>驱动的真正注册 */
    error = handler->connect(handler, dev, id);
    ...
}
```

关键在于handler->connect。

4）handler->connect其实就是evdev_handler.connect，也就是evdev_connect。看到它的函数内容，基本就能明白它的用途了：
```c
/*!
 * 应用层对输入设备进行的读写操作, 最终调用此处的read和write; 
 * 故input_dev设备注册时不需要自定义read/write函数;
 * input_dev设备可以自定义open和close ===>
 * evdev_fops.open会调用input_dev的open, evdev_fops.close会调用input_dev的close 
 */
static const struct file_operations evdev_fops = {
    .owner          = THIS_MODULE,
    .read           = evdev_read,
    .write          = evdev_write,
    .poll           = evdev_poll,
    .open           = evdev_open,
    .release        = evdev_release,
    .unlocked_ioctl = evdev_ioctl,
    .fasync         = evdev_fasync,
    .flush          = evdev_flush,
    .llseek         = no_llseek,
};

static int evdev_connect(struct input_handler *handler, 
                    struct input_dev *dev, const struct input_device_id *id)
{
    struct evdev *evdev;
    ...
    
    /* evdev其实就是当前驱动的私有变量结构 */
    evdev = kzalloc(sizeof(struct evdev), GFP_KERNEL);
    ...
    
    /* 次设备号就是在这里分配的 */
    minor = input_get_new_minor(EVDEV_MINOR_BASE, EVDEV_MINORS, true);
    ...
    
    /* 设备文件名称, 如: /dev/input/event0 */
    dev_set_name(&evdev->dev, "event%d", minor);
    
    evdev->handle.dev = input_get_device(dev);
    evdev->handle.name = dev_name(&evdev->dev);
    evdev->handle.handler = handler;
    evdev->handle.private = evdev;

    /* 设备号, class, device, 标准的字符设备驱动架构 */
    evdev->dev.devt = MKDEV(INPUT_MAJOR, minor);
    evdev->dev.class = &input_class;
    evdev->dev.parent = &dev->dev;
    evdev->dev.release = evdev_free;
    device_initialize(&evdev->dev);

    /* 注册handle, 不是handler */
    error = input_register_handle(&evdev->handle);
    ...

    /* 字符设备驱动标准方式 */
    cdev_init(&evdev->cdev, &evdev_fops);
    evdev->cdev.kobj.parent = &evdev->dev.kobj;
    error = cdev_add(&evdev->cdev, evdev->dev.devt, 1);
    ...

    /* 即device_create的真身, 每一个设备注册时都需调用device_add建立设备节点 */
    error = device_add(&evdev->dev);
    ...
}
```

每一个input_dev注册后，都会调用evdev_connect，都会分配一个次设备号，并创建和注册cdev。应用程序对输入设备所执行的open、close操作，在驱动层需先经evdev_fops.open，再往下调用到input_dev::open；close同理。而read/write等操作直接使用evdev_fops，故驱动开发者并不需要给input_dev额外定义read和write，甚至也可以不定义open和close，全都依靠evdev_fops也并非不可。
不过，evdev_connect只是给每个输入设备注册cdev，并没有看到register_chrdev；INPUT_MAJOR这个主设备号要在“drivers/input/input.c”中被申请：
```c
#define INPUT_MAJOR                 13
#define INPUT_MAX_CHAR_DEVICES     1024

static int __init input_init(void)
{
    int err;

    err = class_register(&input_class);
    if (err) {
        pr_err("unable to register input_dev class\n");
        return err;
    }

    err = input_proc_init();
    if (err)
        goto fail1;

    err = register_chrdev_region(MKDEV(INPUT_MAJOR, 0),
                     INPUT_MAX_CHAR_DEVICES, "input");
    if (err) {
        pr_err("unable to register char major %d", INPUT_MAJOR);
        goto fail2;
    }

    return 0;

fail2:
    input_proc_exit();
fail1:
    class_unregister(&input_class);
    return err;
}
```

这里一次性申请了1024个设备（次设备号），故evdev_connect最大可注册1024个输入设备，由input_get_new_minor函数分配它们。

##### 2.7.5. input_event
驱动层有input_value，有事件报告，而应用层则通过input_event来接收输入事件。
```c
struct input_event {
    struct timeval time;
    __u16 type;
    __u16 code;
    __s32 value;
};
```

由于evdev_connect函数已注册evdev_fops作为file_operations，直接使用read函数即可读取input_event：
```c
/* 假设已定义变量: */
struct input_event i_event;

/* ===> 则 */
ret = read(fd, &i_event, sizeof(i_event);
```

evdev_fops还定义了poll和fasync，使用poll机制和异步通知也可以读取input_event。

提供一个驱动层的代码示例（触屏：兼容电阻屏和多点电容屏）：
```c
#define SCR_TYPE_TSC    0
#define SCR_TYPE_MT     1

/* 屏幕指令(触屏芯片的寄存器地址), 随便定义 */
#define READ_ABS_X      0x1234
#define READ_ABS_Y      0x5678
#define READ_ID         0xabcd

struct template_device {
    struct input_dev *input;
    struct i2c_client *client;
    char name[32];
    int irq;
    int type;
    struct work_struct work;
    ...
}

/* 触屏中断 */
irqreturn_t template_touch_handler(void *dev)
{
    struct template_device *priv;

    priv = (struct template_device *)dev;
    if (IS_ERR_OR_NULL(priv))
        return IRQ_NONE;

    /* 有触屏事件发生 */
    schedule_work(&priv->work);
}

/* 工作队列: 触屏中断下半部 */
void template_half_handler(struct work_struct *r_work)
{
    struct template_device *priv;
    int x_plate, y_plate, id;
    int i;

    priv = container_of(r_work, typeof(*priv), work);
    if (IS_ERR_OR_NULL(priv))
        return;

    ...
    /* 依次读取数据 */
    x_plate = i2c_smbus_read_word_data(priv->client, READ_ABS_X);
    x_plate = swab16(x_plate) >> 4;
    ...

    if (priv->type == SCR_TYPE_MT) {
        for (i = 0; i < MAX_SUPPORT_POINTS; i++) {
            ...
            input_mt_slot(priv->input, id);
            input_mt_report_slot_state(priv->input, MT_TOOL_FINGER, true);
            input_report_abs(priv->input, ABS_MT_POSITION_X, x_plate);
            input_report_abs(priv->input, ABS_MT_POSITION_Y, y_plate);
        }
        input_mt_report_pointer_emulation(priv->input, true);
        input_sync(priv->input);
    } else {
        input_report_key(priv->input, BTN_TOUCH, 1);
        input_report_abs(priv->input, ABS_X, x_plate);
        input_report_abs(priv->input, ABS_Y, y_plate);
        ...
        input_sync(priv->input);
    }

    ...
}

static int template_open(struct input_dev *dev)
{
    struct template_device *priv;

    priv = (struct template_device *)input_get_drvdata(dev);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    enable_irq(priv->irq);

    return 0;
}

static void template_close(struct input_dev *dev)
{
    struct template_device *priv;

    priv = (struct template_device *)input_get_drvdata(dev);
    if (IS_ERR_OR_NULL(priv))
        return;

    disable_irq(priv->irq);
}

/* 屏幕为i2c接口, 使用i2c总线的probe函数 */
static int template_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
    struct template_device *priv;
    struct input_dev *input;
    struct device_node *np;
    int ret;

    np = client->dev.of_node;
    if (!np)
        return -EAGAIN;

    priv = devm_kzalloc(&client->dev, sizeof(struct template_device), GFP_KERNEL);
    if (IS_ERR(priv))
        return PTR_ERR(priv);

    ...
    priv->client = client;
    input = devm_input_allocate_device(void);
    if (IS_ERR(input))
        return -EINVAL;

    priv->irq = client->irq;
    priv->input = input;
    sprintf(priv->name, "template/input0");

    ret = devm_request_irq(priv->irq, template_touch_handler, 
                            IRQF_TRIGGER_FALLING, "template", priv);
    if (ret)
        return -EAGAIN;

    INIT_WORK(&priv->work, template_half_handler);
    disable_irq(priv->irq);

    input->name = "template";
    input->phys = priv->name;
    input->id.bustype = BUS_I2C;
    input->open = template_open;
    input->close = template_close;

    ret = of_property_read_u32(np, "screen-type", &priv->type);

    /* 电阻屏/多点电容屏 */
    if (!ret && (priv->type == SCR_TYPE_MT)) {
        set_bit(EV_KEY, input->evbit);
        set_bit(BTN_TOUCH, input->keybit);

        set_bit(EV_ABS, input->evbit);
        input_set_abs_params(input, ABS_X, 0, 1024, 5, 0);
        input_set_abs_params(input, ABS_Y, 0, 600, 5, 0);
        input_set_abs_params(input, ABS_MT_POSITION_X, 0, 1024, 5, 0);
        input_set_abs_params(input, ABS_MT_POSITION_Y, 0, 600, 5, 0);
        input_mt_init_slots(input, MAX_SUPPORT_POINTS, INPUT_MT_DIRECT);
    } else {
        set_bit(EV_KEY, input->evbit);
        set_bit(BTN_TOUCH, input->keybit);

        set_bit(EV_ABS, input->evbit);
        input_set_abs_params(input, ABS_X, 0, 4095, 5, 0);
        input_set_abs_params(input, ABS_Y, 0, 4095, 5, 0);
        input_set_abs_params(input, ABS_PRESSURE, 0, 4095, 5, 0);
    }

    ret = input_register_device(input);
    if (ret < 0)
        return -ENOMEM;

    input_set_drvdata(input, priv);
    i2c_set_clientdata(client, priv);

    ...
    return 0;
}
```

-----------------------------------------------------------------------------
#### 2.8. spi
spi是一种常见的串口方式，从硬件角度，使用spi需要具备：1）spi端口（CPU）；2）spi设备；3）通信数据。CPU与设备之间通过spi端口进行通信，于是，CPU被称为主机（master），设备被称为从机（slave）；一个CPU可能有多个spi端口，这些端口在Linux中被称为spi主机控制器，使用一个spi_master结构体进行描述；一个端口可以挂接多个spi设备，任何时刻，由片选CS选择其中一个设备进行数据传输，这些spi设备用一个spi_device结构体描述。而主机与设备之间传输的信息（设备信息、数据、协议等），需使用一个spi_message结构体进行封装，而数据则表示为spi_transfer结构体。一次通讯可能有多帧数据，故一个spi_message可能包含多个spi_transfer。在spi_message结构体中存在一个链表，专门用于连接各帧的spi_transfer，

##### 2.8.1. spi_master
一切的外围设备（spi_device）均受主机控制器spi_master控制，一个spi控制器4个引脚：CS、CLK、MOSI（发送）、 MISO（接收），因为收发分开两路，故为全双工通信。
spi_master定义如下：
```c
struct spi_master {
    struct device dev;
    struct list_head list;

    s16     bus_num;
    /* 片选个数, 即SPI设备的个数 */
    u16     num_chipselect;
    u16     dma_alignment;
    u16     mode_bits;
    u32     bits_per_word_mask;

    /* limits on transfer speed */
    u32     min_speed_hz;
    u32     max_speed_hz;

    /* other constraints relevant to this driver */
    u16     flags;
    /* lock and mutex for SPI bus locking */
    spinlock_t bus_lock_spinlock;
    struct mutex bus_lock_mutex;
    /* flag indicating that the SPI bus is locked for exclusive use */
    bool    bus_lock_flag;

    /* Setup mode and clock, etc (spi driver may call many times). */
    int     (*setup)(struct spi_device *spi);

    /*!
     * The transfer() method may not sleep;
     * its main role is just to add the message to the queue.
     */
    int     (*transfer)(struct spi_device *spi, struct spi_message *mesg);

    /* called on release() to free memory provided by spi_master */
    void    (*cleanup)(struct spi_device *spi);

    /* Used to enable core support for DMA handling */
    bool    (*can_dma)(struct spi_master *master, 
                    struct spi_device *spi, struct spi_transfer *xfer);

    bool     queued;
    /* SPI 传输过程将交由工作者线程处理 */
    struct kthread_worker kworker;
    struct task_struct *kworker_task;
    struct kthread_work pump_messages;
    spinlock_t     queue_lock;
    /* spi_message的链表头; 最终由工作者线程kworker处理 */
    struct list_head queue;
    struct spi_message *cur_msg;

    bool    idling;
    bool    busy;
    bool    running;
    bool    rt;
    bool    auto_runtime_pm;
    bool    cur_msg_prepared;
    bool    cur_msg_mapped;
    struct completion   xfer_completion;
    size_t max_dma_len;

    int (*prepare_transfer_hardware)(struct spi_master *master);
    int (*transfer_one_message)(struct spi_master *master, 
                                    struct spi_message *mesg);

    int (*unprepare_transfer_hardware)(struct spi_master *master);
    int (*prepare_message)(struct spi_master *master, struct spi_message *message);
    
    int (*unprepare_message)(struct spi_master *master, 
                                    struct spi_message *message);

    /*
     * These hooks are for drivers that use a generic implementation
     * of transfer_one_message() provied by the core.
     */
    void (*set_cs)(struct spi_device *spi, bool enable);
    int  (*transfer_one)(struct spi_master *master, 
                        struct spi_device *spi, struct spi_transfer *transfer);
    void (*handle_err)(struct spi_master *master, struct spi_message *message);

    /* gpio chip select */
    int     *cs_gpios;

    /* DMA channels for use with core dmaengine helpers */
    struct dma_chan *dma_tx;
    struct dma_chan *dma_rx;

    /* dummy data for full duplex devices */
    void *dummy_rx;
    void *dummy_tx;
};
```

申请spi_master：
```c
struct spi_master *spi_alloc_master(struct device *host, unsigned size);
```

注册spi_master：
```c
int spi_register_master(struct spi_master *master);
```

注销spi_master：
```c
void spi_unregister_master(struct spi_master *master);
```

##### 2.8.2. spi_message
注意到spi_master结构体中有一个spi_message结构的成员：cur_msg，而包括函数成员transfer在内，多个函数均以spi_message作为参数传入。它的结构定义为：
```c
struct spi_message {
    /* 链表头, 关联所有的spi_transfer */
    struct list_head    transfers;

    /* spi设备, 包括其spi_master */
    struct spi_device *spi;
    unsigned     is_dma_mapped:1;

    /* completion is reported through a callback */
    void        (*complete)(void *context);
    void        *context;
    unsigned    frame_length;
    unsigned    actual_length;
    int         status;

    /* 每个spi_message形成链表, 插入到spi_master的queue链表头中 */
    struct list_head queue;
    void     *state;
};
```

每一个spi_transfer都将挂接到spi_message的transfers成员链表中；
每一个spi_message都挂接到spi_master的queue成员链表中，由工作者线程统一处理；
每一个spi_transfer表示一个完整的数据包, 包括发送/接收缓冲区；
即：工作者线程worker ---> 处理spi_master中queue队列的每一个spi_message ---> 处理spi_message中transfers队列的每一个spi_transfer。

```c
struct spi_transfer {
    /*!
     * it's ok if tx_buf == rx_buf (right?) for MicroWire,
     * one buffer must be null
     * buffers must work with dma_*map_single() calls,
     * unless spi_message.is_dma_mapped reports a pre-existing mapping
     */
    const void     *tx_buf;
    void           *rx_buf;
    unsigned       len;

    dma_addr_t     tx_dma;
    dma_addr_t     rx_dma;
    struct sg_table tx_sg;
    struct sg_table rx_sg;

    unsigned     cs_change:1;
    /* 可选: SPI_NBITS_SINGLE, SPI_NBITS_DUAL, SPI_NBITS_QUAD */
    unsigned     tx_nbits:3;
    /* 可选: SPI_NBITS_SINGLE, SPI_NBITS_DUAL, SPI_NBITS_QUAD */
    unsigned     rx_nbits:3;

    u8          bits_per_word;
    u16         delay_usecs;
    u32         speed_hz;

    /* transfer_list将插入到spi_message的transfers链表中 */
    struct list_head transfer_list;
};

#define SPI_NBITS_SINGLE    0x01    /* 1bit transfer */
#define SPI_NBITS_DUAL      0x02    /* 2bits transfer */
#define SPI_NBITS_QUAD      0x04    /* 4bits transfer */
```

spi数据包应封装为spi_transfer格式，并添加到spi_message链表；spi使用spi_sync来注册和启动一次发送。

Linux提供了一些列API用于spi数据传输：
1）初始化spi_message（清0，并初始化链表头transfers)：
```c
static inline void spi_message_init(struct spi_message *m);
```

2）t->transfer_list插入到m->transfers链表尾部：
```c
static inline void spi_message_add_tail(struct spi_transfer *t, struct spi_message *m);
```

3）从m->transfers链表中删除t->transfer_list：
```c
static inline void spi_transfer_del(struct spi_transfer *t);
```

4）同时完成m的初始化，及链表的插入（num_xfers：要插入的xfers数量）：
```c
static inline void spi_message_init_with_transfers(struct spi_message *m, 
                        struct spi_transfer *xfers, unsigned int num_xfers);
```

5）同时申请spi_message和ntrans个spi_transfer，并完成链表插入：
```c
static inline struct spi_message *spi_message_alloc(unsigned ntrans, gfp_t flags);
```

6）释放一个spi_message：
```c
static inline void spi_message_free(struct spi_message *m);
```

7）配置spi（模式, 时钟频率）：
```c
int spi_setup(struct spi_device *spi);
```

8）启动同步发送：
```c
int spi_sync(struct spi_device *spi, struct spi_message *message);
```

9）发送buf数据包（自动构建spi_transfer和spi_message，并调用spi_sync）：
```c
static inline int spi_write(struct spi_device *spi, const void *buf, size_t len);
```

10）读取buf数据包（自动构建spi_transfer和spi_message，并调用spi_sync）：
```c
static inline int spi_read(struct spi_device *spi, void *buf, size_t len);
```

11）一步到位（spi_message_init_with_transfers + spi_sync）：
```c
static inline int spi_sync_transfer(struct spi_device *spi, 
                        struct spi_transfer *xfers, unsigned int num_xfers);
```

##### 2.8.3. spi_device
spi_device对标的是platform_device，用来表示一个具体的spi设备。
```c
struct spi_device {
    struct device      dev;
    struct spi_master *master;
    u32                 max_speed_hz;
    u8                  chip_select;
    u8                  bits_per_word;

    /* 详见宏: SPI_CPHA ~ SPI_RX_QUAD */
    u16                 mode;

    int                 irq;
    void                *controller_state;
    void                *controller_data;
    char                modalias[SPI_NAME_SIZE];

    /* chip select gpio */
    int                 cs_gpio;
};

/* mode */
/* clock phase, 相位, 即时间 */
#define SPI_CPHA        0x01
/* clock polarity, 极性, 即幅值 */
#define SPI_CPOL        0x02
/* 空闲电平为低, 第1个边沿触发: 即上升沿采样, 下降沿收发 */
#define SPI_MODE_0      (0 | 0)
/* 空闲电平为低, 第2个边沿触发: 即下降沿采样, 上升沿收发 */
#define SPI_MODE_1      (0 | SPI_CPHA)
/* 空闲电平为高, 第1个边沿触发: 即下降沿采样, 上升沿收发 */
#define SPI_MODE_2      (SPI_CPOL | 0)
/* 空闲电平为高, 第2个边沿触发: 即上升沿采样, 下降沿收发 */
#define SPI_MODE_3      (SPI_CPOL | SPI_CPHA)
/* chipselect active high? */
#define SPI_CS_HIGH     0x04
/* per-word bits-on-wire, LSB先行, 低位在前 */
#define SPI_LSB_FIRST   0x08
/* SI/SO signals shared */
#define SPI_3WIRE       0x10
/* loopback mode */
#define SPI_LOOP        0x20
/* 1 dev/bus, no chipselect */
#define SPI_NO_CS       0x40
/* slave pulls low to pause */
#define SPI_READY       0x80
/* transmit with 2 wires */
#define SPI_TX_DUAL     0x100
/* transmit with 4 wires */
#define SPI_TX_QUAD     0x200
/* receive with 2 wires */
#define SPI_RX_DUAL     0x400
/* receive with 4 wires */
#define SPI_RX_QUAD     0x800
```

申请分配spi_device：
```c
struct spi_device *spi_alloc_device(struct spi_master *master);
```

注册spi_device：
```c
int spi_add_device(struct spi_device *spi);
```

注销spi_device：
```c
static inline void spi_unregister_device(struct spi_device *spi);
```

可以通过设备树进一步观察理解spi_master和spi_device的关系：
```c
/* spi_master */
spi4 {
    compatible = "spi-gpio";
    pinctrl-names = "default";
    pinctrl-0 = <&pinctrl_spi4>;
    status = "okay";
    ...

    /* spi_device */
    gpio_spi: gpio_spi@0 {
        compatible = "fairchild,74hc595";
        gpio-controller;
        #gpio-cells = <2>;
        ...
    };
};
```

这里的spi4节点最终就会被解析为一个spi_master，挂在它下面的gpio_spi节点则是spi4的客户，它是来使用spi4的，是一个spi_device。
一般spi_device会跟随spi_master的注册过程一起注册。spi4对于系统而言只是一个带有compatible属性的节点，按照platform总线的原则，它会被转化为一个platform_device，当内核找到对应驱动程序（platform_driver），将调用probe函数。而spi4并没有“simple_bus”这一类属性，它的子节点gpio_spi是无法在系统初始化时转为platform_device的，如果我们希望它对应的驱动程序也能走patform总线匹配机制，就需要开发者自行转化。
注意到，gpio_spi是spi4的设备，如果我们创造一个和platform类似的总线，然后将gpio_spi设备和它对应的驱动程序都挂接在新总线上，然后新总线直接命名为“spi”，那么看起来不就是名副其实的spi总线了么？况且，使用新总线还能将spi一类的特定设备归到一处，不用再跟platform总线上的各种奇奇怪的设备混杂在一起。
不过还是先来看一看spi4和gpio_spi的注册过程吧：
- 1）节点spi4将以platform_device的形式注册进内核，并在probe函数中注册为一个spi_master;
- 2）节点gpio_spi将在spi_master注册时被以spi4子节点的身份同时注册，内核将分配一个spi_device来表示它；
- 3）spi_device中含有spi_master成员，即gpio_spi节点隶属于spi4，需要使用spi4的spi_master控制器。

所以调用流程为：
```c
/* spi4其实是一个io模拟spi的节点，可以参考<drivers/spi/spi-gpio.c> */
/* spi4驱动程序与spi4 platform_device匹配成功(根据compatible属性值"spi-gpio") */
---> spi_gpio_probe(struct platform_device *pdev)
    ---> master = spi_alloc_master(&pdev->dev, sizeof(*spi_gpio) + (sizeof(unsigned long) * num_devices));
         /* spi_bitbang, gpio软件模拟spi */
    ---> status = spi_bitbang_start(&spi_gpio->bitbang);
        ---> struct spi_master *master = bitbang->master;
             /* 注册spi_master */
        ---> ret = spi_register_master(spi_master_get(master));
                 /* 遍历spi的设备树子节点 */
            ---> of_register_spi_devices(master);
                     /* 取出每一个子节点 */
                ---> for_each_available_child_of_node(master->dev.of_node, nc) {
                        spi = of_register_spi_device(master, nc); 
                            /* 分配一个spi_device */
                            ---> spi = spi_alloc_device(master);
                            /* 注册spi_device */
                            ---> rc = spi_add_device(spi);
                                ---> device_add(&spi->dev);
                    }
```

##### 2.8.4. spi总线
内核定义了一个spi总线，它的结构与platform简直无比相像，你甚至可以认为它是platform总线二代。
```c
struct bus_type spi_bus_type = {
    .name       = "spi",
    .dev_groups = spi_dev_groups,
    .match      = spi_match_device,
    .uevent     = spi_uevent,
};
EXPORT_SYMBOL_GPL(spi_bus_type);
```

每个spi_device都将挂接在spi_bus_type上，即：spi->dev.bus = spi_bus_type。就好像platform_device与platform_driver的关系一样，spi总线上的驱动就由spi_driver来定义。并且当device和driver注册时，最终触发总线-设备-驱动匹配机制，调用spi_match_device函数。匹配原则与platform基本一样：
```
1) of_device_id
2) spi_device_id(id_table)
3) name
```

##### 2.8.5. spi_driver
和platform_driver没什么大区别：
```c
struct spi_driver {
    const struct spi_device_id *id_table;
    
    int     (*probe)(struct spi_device *spi);
    int     (*remove)(struct spi_device *spi);
    void    (*shutdown)(struct spi_device *spi);
    
    struct device_driver    driver;
};
```

注册spi_driver：
```c
int spi_register_driver(struct spi_driver *sdrv);
```

注销spi_driver：
```c
static inline void spi_unregister_driver(struct spi_driver *sdrv);
```

存储私有变量：
```c
static inline void spi_set_drvdata(struct spi_device *spi, void *data);
```

获取私有变量：
```c
static inline void *spi_get_drvdata(struct spi_device *spi);
```

spi_driver最终是与spi_device匹配，而非spi_master；填写id_table和of_device_id时，应注意设备节点的名称，是spi控制器节点的子节点。匹配成功后，流程与platform_driver没什么差别，匹配过程亦几乎一致。
spi设备本质也是字符设备驱动，在spi_driver_probe函数中按字符设备驱动方式注册即可。
提供个例程（更完整的流程可参考下一节的i2c例程，只需将i2c_client对标spi_device，i2c_msg对标spi_message即可）：
```c
/* 随便定义两个寄存器地址 */
#define SPI_DEVICE_RD_REG                   0x00
#define SPI_DEVICE_WR_REG                   0x01

struct template_dev {
    struct spi_device *spi;
    int cs_gpio;
}

static int template_write(struct file *filp, 
                    const char __user *buf, size_t size, loff_t offset)
{
    struct template_dev *priv = filp->private;
    struct spi_message m;
    struct spi_transfer t;
    char *buffer;
    unsigned char reg;

    buffer = (char *)kmalloc(size, GFP_KERNEL);
    copy_from_user(buffer, buf, size);

    /* 假设bit8为0表示写, 为1表示读 */
    reg = SPI_DEVICE_WR_REG & (~0x80);

    /* 片选拉低 */
    gpio_set_value(priv->cs_gpio, 0);

    /* 先发寄存器地址, 指定要写入的位置 */
    t.tx_buf = &reg;
    t.len = 1;
    spi_message_init(&m);
    spi_message_add_tail(&t, &m);
    spi_sync(priv->spi, &m);

    /* 发送数据 */
    t.tx_buf = buffer,
    t.len = size;
    spi_message_init(&m);
    spi_message_add_tail(&t, &m);
    spi_sync(priv->spi, &m);

    /* 片选拉高 */
    gpio_set_value(priv->cs_gpio, 1);

    return size;
}

static int template_read(struct file *filp, 
                    const char __user *buf, size_t size, loff_t offset)
{
    struct template_dev *priv = filp->private;
    struct spi_message m;
    struct spi_transfer t;
    char *buffer;
    unsigned char reg;

    buffer = (char *)kmalloc(size, GFP_KERNEL | __GFP_ZERO);

    /* 假设bit8为0表示写, 为1表示读 */
    reg = SPI_DEVICE_RD_REG | 0x80;

    /* 片选拉低 */
    gpio_set_value(priv->cs_gpio, 0);

    /* 先发寄存器地址, 指定要读取的位置 */
    t.tx_buf = &reg;
    t.len = 1;
    spi_message_init(&m);
    spi_message_add_tail(&t, &m);
    spi_sync(priv->spi, &m);

    /* 接收数据 */
    t.rx_buf = buffer,
    t.len = size;
    spi_message_init(&m);
    spi_message_add_tail(&t, &m);
    spi_sync(priv->spi, &m);

    /* 片选拉高 */
    gpio_set_value(priv->cs_gpio, 1);

    return copy_to_user(buf, buffer, size);
}

static int template_probe(struct spi_device *spi)
{
    struct device_node *np;
    int ret;
    ...

    np = spi->dev.of_node;
    priv->cs_gpio = of_get_named_gpio(np, "cs-gpio", 0);
    ret = gpio_request(priv->cs_gpio, "template");
    ...

    /* 最终调用spi->master->setup() */
    spi->mode = SPI_MODE_0;
    spi_setup(spi);

    ...
    gpio_direction_output(priv->cs_gpio, 1);
    spi_set_drvdata(spi, priv);

    return 0;
}

static int template_remove(struct spi_device *spi)
{
    ...

    priv = spi_get_drvdata(spi);
    ...

    gpio_free(priv->cs_gpio);
    spi_set_drvdata(spi, NULL);
    ...

    return 0;
}

const struct spi_device_id spi_id_table[] =
{
    { .name = "xxx", .driver_data = NULL },
};

static struct spi_driver template_driver =
{
    .probe = template_probe,
    .remove = template_remove,
    .driver = {
        .name = "template",
    },

    .id_table = spi_id_table,
}

static int __init template_init(void)
{
    return spi_register_driver(&template_driver);
}

static void __exit template_exit(void)
{
    spi_unregister_driver(&template_driver);
}

module_init(template_init);
module_exit(template_exit);
```

-----------------------------------------------------------------------------
#### 2.9. i2c
如果以spi为参照，i2c也有几个结构体与之相当：
```c
spi_master ---> i2c_adapter     /* 主控制器/主机 */
spi_device ---> i2c_client      /* 从设备/从机 */
spi_driver ---> i2c_driver      /* 驱动 */
spi_message ---> i2c_msg        /* 数据包 */
```

##### 2.9.1. i2c_adapter
```c
/* <inlcude/linux/i2c.h> */

struct i2c_adapter {
    struct module *owner;
    /* 支持的从设备类型 */
    unsigned int class;
    /* the algorithm to access the bus */
    const struct i2c_algorithm *algo;
    void *algo_data;

    /* data fields that are valid for all devices */
    struct rt_mutex bus_lock;

    /* in jiffies */
    int timeout;
    int retries;
    /* the adapter device */
    struct device dev;

    /* i2_adapter编号 */
    int nr;
    char name[48];
    struct completion dev_released;

    struct mutex userspace_clients_lock;
    /* client设备链表头 */
    struct list_head userspace_clients;

    struct i2c_bus_recovery_info *bus_recovery_info;
    const struct i2c_adapter_quirks *quirks;
};
```

其中结构体i2c_algorithm表示i2c的传输方法，比如我们熟知的SCL、SDA的电平变化、读写、响应，每个i2c端口需要操作的寄存器地址不同，但i2c的传输方法是一样的，多个端口完全可以共用一个i2c_algorithm。
```c
/* 相当于spi_master中的setup/transfer...各个函数成员的合并 */
struct i2c_algorithm {
    int (*master_xfer)(struct i2c_adapter *adap, 
                        struct i2c_msg *msgs, int num);
    int (*smbus_xfer) (struct i2c_adapter *adap, u16 addr, 
                        unsigned short flags, char read_write, 
                        u8 command, int size, union i2c_smbus_data *data);

    /*! 
     * To determine what the adapter supports
     * (返回值为支持的协议, 如I2C_FUNC_I2C, I2C_FUNC_PROTOCOL_MANGLING, ...) 
     */
    u32 (*functionality) (struct i2c_adapter *);

#if IS_ENABLED(CONFIG_I2C_SLAVE)
    int (*reg_slave)(struct i2c_client *client);
    int (*unreg_slave)(struct i2c_client *client);
#endif
};
```

注册主机控制器：
```c
/* adapter->nr == 1 */
int i2c_add_adapter(struct i2c_adapter *adapter);
```

注销主机控制器：
```c
void i2c_del_adapter(struct i2c_adapter *adapter);
```

注册多个控制器：
```c
/* adapter->nr >= 0 */
int i2c_add_numbered_adapter(struct i2c_adapter *adapter);
```

i2c_add_adapter本质上还是调用i2c_add_numbered_adapter；而i2c_add_numbered_adapter最终调用“static int i2c_register_adapter(struct i2c_adapter *adap)”完成注册，i2c_register_adapter又调用device_register添加到i2c总线设备链表中（i2c节点作为platform_device存在于platform总线，作为i2c_adapter存在于i2c总线；而spi_master只存在于spi_device中，与i2c不同）；i2c_register_adapter还会调用of_i2c_register_devices，将设备树i2c控制器下的子节点逐个注册为i2c_client，添加到i2c总线设备链表中，过程与spi类似，不再赘言。

##### 2.9.2. i2c_client
i2c_adapter表示一个i2c端口（主机），i2c_algorithm表示主机与从机之间的通信方法，而i2c_client表示一个i2c设备（从机）。
```c
/* 对应一个挂接在i2控制器上的设备 */
struct i2c_client {
    /* div., see below */
    unsigned short flags;
    
    /*! 
     * chip address - NOTE: 
     * 7bit; addresses are stored in the _LOWER_ 7 bits 
     */
    unsigned short addr;
    char name[I2C_NAME_SIZE];
    /* the adapter we sit on */
    struct i2c_adapter *adapter;
    /* the device structure */
    struct device dev;
    /* irq issued by device */
    int irq;
    struct list_head detected;

#if IS_ENABLED(CONFIG_I2C_SLAVE)
    /* callback for slave mode */
    i2c_slave_cb_t slave_cb;
#endif
};
```

一个十分重要的成员是addr，用于表示设备的器件地址。我们知道，常见的器件地址都是7位，一般将它们左移1位，空出来的最低位表示读或写。不过，Linux内核不需要我们去特意置读写位，有一个结构体专门用来表示传输的数据包，其中有个flags成员，可以设置传输方向：在调用传输相关的函数时，会自动将其与addr做位运算。这个结构体就是i2c_msg：
```c
/* <inlcude/uapi/linux/i2c.h> */

struct i2c_msg {
    /* slave address */
    __u16 addr;
    __u16 flags;

    /* msg length */
    __u16 len;
    /* pointer to msg data */
    __u8 *buf;
};

/* flags可选: */
/* 地址有10位 */
#define I2C_M_TEN                   0x0010
/* 从设备中读数据到主机; 该位用来决定i2c_transfer函数是用于发送还是接收 */
#define I2C_M_RD                    0x0001
/* if I2C_FUNC_PROTOCOL_MANGLING(由functionality函数返回支持的协议) */
#define I2C_M_STOP                  0x8000
/* if I2C_FUNC_NOSTART */
#define I2C_M_NOSTART               0x4000
/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_REV_DIR_ADDR          0x2000
/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_IGNORE_NAK            0x1000
/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_NO_RD_ACK             0x0800
/* length will be first received byte */
#define I2C_M_RECV_LEN              0x0400
```

和spi里面的spi_transfer十分相似，buf成员表示数据资源指针，len表示数据的长度（单位：字节）；这里的addr成员和i2c_client不是同一个，用于表示要读/写从机设备的哪个寄存器，addr即寄存器的地址，又或者是一个命令。我们在i2c通信时，应先指定寄存器或命令，再传输数据。flags成员可选上述各个宏，见注释说明即可。

传输（收/发）num个msg：
```c
/* 本质是调用adap->algo->master_xfer; num: msg的数量 */
int i2c_transfer(struct i2c_adapter *adap, struct i2c_msg *msgs, int num);
```

主机数据发送1个msg：
```c
/* count: msg->len; 本质是自动构建i2c_msg, 并调用: i2c_transfer(adap, msg, 1) */
int i2c_master_send(const struct i2c_client *client, const char *buf, int count);
```

主机数据接收1个msg：
```c
/* count: msg->len; 本质是自动构建i2c_msg, 并调用: i2c_transfer(adap, msg, 1) */
int i2c_master_recv(const struct i2c_client *client, char *buf, int count);
```

还有一种使用smbus的传输方式，它的数据包用的不是i2c_msg，而是新建了一个i2c_smbus_data：
```c
/*!
 * @brief   smbus协议, 传输数据(收/发)
 * @param   adapter: i2控制器, 含adapter->algo协议算法
 * @param   addr: 设备地址, 最后1位为读(1)/写(0)控制位
 * @param   flags: 数据的属性, 如I2C_M_TEN, I2C_CLIENT_PEC
 * @param   read_write: 读写方向, I2C_SMBUS_READ, I2C_SMBUS_WRITE
 * @param   command: 其实就是寄存器地址
 * @param   size: 数据大小(单位: 字节)
 *                  I2C_SMBUS_BYTE(命令也是数据, 都当成value处理), 
 *                  I2C_SMBUS_BYTE_DATA(命令 + 数据)
 * @param   data: 数据包
 * @note    本质是调用adapter->algo->smbus_xfer
 */
s32 i2c_smbus_xfer(struct i2c_adapter *adapter, u16 addr, 
                    unsigned short flags, char read_write, u8 command, 
                    int size, union i2c_smbus_data *data);

/* As specified in SMBus standard */
#define I2C_SMBUS_BLOCK_MAX         32
union i2c_smbus_data {
    __u8 byte;
    __u16 word;

    /* block[0] is used for length and one more for user-space compatibility */
    __u8 block[I2C_SMBUS_BLOCK_MAX + 2];
};
```

smbus和i2c的硬件区别：
|          | smbus       | i2c |
| -------- | ----------- | --- |
| VDD      | 1.8V ~ 5V   | 范围广 | 
| 时钟频率  | 最小10KHz   | 无限制 |
| 地址响应  | 设备必须响应 | 设备可以不响应 |

还有一些常见的API，本质都是调用i2c_smbus_xfer，看函数名字便可知其用途：
```c
s32 i2c_smbus_read_byte(const struct i2c_client *client);
s32 i2c_smbus_write_byte(const struct i2c_client *client, u8 value);

/* 命令 + 数据的组合版(即寄存器地址 + 数据): */
s32 i2c_smbus_read_byte_data(const struct i2c_client *client, u8 command);
s32 i2c_smbus_write_byte_data(const struct i2c_client *client, u8 command, u8 value);
s32 i2c_smbus_read_word_data(const struct i2c_client *client, u8 command);
s32 i2c_smbus_write_word_data(const struct i2c_client *client, u8 command, u16 value);

/* 数据读写时LSB先行, 导致16位返回值data.value高低位相反, 需配合swab16(x)交换 */
static inline s32 i2c_smbus_read_word_swapped(const struct i2c_client *client, u8 command);

static inline s32 i2c_smbus_write_word_swapped(const struct i2c_client *client, u8 command, u16 value);
```

以smbus为例，简单说明一下数据传输的各种情况（i2c协议与之类似）：
```
1) I2C_FUNC_SMBUS_QUICK:            
    start(1bit) + addr(7bit) + r/w(1bit) + ack(1bit) + stop(1bit)

2) I2C_FUNC_SMBUS_READ_BYTE:        
    start(1bit) + addr(7bit) + read(1bit) + ack(1bit) + data(8bit) + nack(1bit) + stop(1bit)

3) I2C_FUNC_SMBUS_WRITE_BYTE:       
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + data(8bit) + ack(1bit) + stop(1bit)

4) I2C_FUNC_SMBUS_READ_BYTE_DATA:   
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit)             /* 不需要停止信号 */
    start(1bit) + addr(7bit) + read(1bit)  + ack(1bit) + data(8bit) + nack(1bit) + stop(1bit)

5) I2C_FUNC_SMBUS_WRITE_BYTE_DATA:  
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit) + data(8bit) + ack(1bit) + stop(1bit)

6) I2C_FUNC_SMBUS_READ_WORD_DATA:   
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit)             /* 不需要停止信号 */
    start(1bit) + addr(7bit) + read(1bit)  + ack(1bit) + data-L(8bit)  + ack(1bit) + data-H(8bit) + nack(1bit) + stop(1bit)

7) I2C_FUNC_SMBUS_WRITE_WORD_DATA:  
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit) + data-L(8bit) + ack(1bit) + data-H(8bit) + ack(1bit) + stop(1bit)

6) I2C_FUNC_SMBUS_READ_WORD_DATA:   
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit)             /* 不需要停止信号 */
    start(1bit) + addr(7bit) + read(1bit)  + ack(1bit) + lenth = N(8bit) + ack(1bit) + data-0(8bit)  + ack(1bit) + ... + data-N(8bit) + nack(1bit) + stop(1bit)

7) I2C_FUNC_SMBUS_WRITE_WORD_DATA:  
    start(1bit) + addr(7bit) + write(1bit) + ack(1bit) + command(8bit) + ack(1bit) + lenth = N(8bit) + ack(1bit) + data-0(8bit) + ack(1bit) + ... + data-N(8bit) + ack(1bit)  + stop(1bit)
```

##### 2.9.3. i2c总线
i2c总线和spi总线是同一个原理，spi_master和i2c_adapter都是在platform总线的probe函数中注册的，所不同的是，spi_master注册后不挂在任何总线上，而是作为spi_device的成员，由spi_device去取用主机控制器的资源；i2c_adapter注册后也会作为i2c_client的成员，但它自身也会挂接在i2c总线上。

i2c总线也是一个bus_type类型：
```c
struct bus_type i2c_bus_type = {
    .name       = "i2c",
    .match      = i2c_device_match,
    .probe      = i2c_device_probe,
    .remove     = i2c_device_remove,
    .shutdown   = i2c_device_shutdown,
};
EXPORT_SYMBOL_GPL(i2c_bus_type);
```

每个i2_client都将挂接到i2c_bus_type上，即: client->dev.bus = i2c_bus_type；
每个i2c_adapter也会挂接到i2c_bus_type上，即：adapter->dev.bus = i2c_bus_type。故i2c_adapter也能与对应的驱动程序匹配，并最终调用i2c总线和驱动程序的probe函数。在“drivers/i2c/i2c-dev.c”中定义了该驱动程序，i2c_dev驱动可与i2c总线上的i2c_adapter匹配，生成设备节点/dev/i2c-0，/dev/i2c-1，……，应用层可直接open这些设备节点。即完全可通过应用程序直接控制i2c_adapter，不需要在设备树特意写明有哪些从机设备，应用层可自由添加从机。
i2c总线-设备-驱动匹配机制相比spi少了一个name的比较，从函数i2c_device_match中可知匹配规则为：
```
1) of_device_id
2) i2c_device_id
```

##### 2.9.4. i2c_driver
与platform_driver和spi_driver一样，直接看定义就好了：
```c
struct i2c_driver {
    unsigned int class;

    int (*attach_adapter)(struct i2c_adapter *) __deprecated;

    int (*probe)(struct i2c_client *, const struct i2c_device_id *);
    int (*remove)(struct i2c_client *);

    void (*shutdown)(struct i2c_client *);
    void (*alert)(struct i2c_client *, unsigned int data);

    int (*command)(struct i2c_client *client, unsigned int cmd, void *arg);

    struct device_driver driver;
    const struct i2c_device_id *id_table;

    int (*detect)(struct i2c_client *, struct i2c_board_info *);
    
    const unsigned short *address_list;
    struct list_head clients;
};
```

注册i2c驱动：
```c
int i2c_register_driver(struct module *, struct i2c_driver *);

#define i2c_add_driver(driver)      i2c_register_driver(THIS_MODULE, driver)
```

注销i2c驱动：
```c
void i2c_del_driver(struct i2c_driver *);
```

存储私有变量数据：
```c
static inline void i2c_set_clientdata(struct i2c_client *dev, void *data);
```

获取私有变量数据：
```c
static inline void *i2c_get_clientdata(const struct i2c_client *dev);
```

提供一个简单示例：
```c
/* 随便定义一个设备地址 */
#define I2C_DEVICE_TEMPLATE_ADDR            0x12

/* 随便定义两个寄存器地址 */
#define I2C_DEVICE_RD_REG                   0x00
#define I2C_DEVICE_WR_REG                   0x01

struct template_dev {
    struct i2c_client *client;
    int irq;
    dev_t devt;
    int minors;
    struct class *class;
    struct device *dev;
    struct cdev cdev;
    bool data_enable;
    struct wait_queue_head_t wq_h;
    char *buffer;
    size_t lenth;

    struct mutex lock;
    struct fasync_struct *fasync;
};

static char template_rx_buffer[32];

irqreturn_t template_rx_handler(int irq, void *dev)
{
    return IRQ_WAKE_THREAD;
}

irqreturn_t template_thread_handler(int irq, void *dev)
{
    struct template_dev *priv;
    struct i2c_client *client;
    struct i2c_msg msgs[2];
    unsigned char reg;
    int ret;

    priv = (struct template_dev *)dev;
    if (IS_ERR_OR_NULL(priv))
        goto out;

    client = priv->client;
    reg = I2C_DEVICE_RD_REG;
    memset(priv->buffer, 0, priv->lenth);

    msgs[0].addr = client->addr,
    msgs[0].flags = 0;
    msgs[0].len = 1;
    msgs[0].buf = &reg;

    msgs[1].addr = client->addr,
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = priv->lenth;
    msgs[1].buf = priv->buffer;

    ret = i2c_transfer(client->adapter, msgs, sizeof(msgs) / sizeof(msgs[0]));
    if (ret <= 0)
        goto out;

    priv->data_enable = true;
    kill_fasync(&priv->fasync, SIGIO, POLL_IN);
    wake_up_interruptible(&priv->wq_h);

out:
    return IRQ_HANDLED;
}

static ssize_t template_write(struct file *filp, 
                            const char __user *buf, size_t size, loff_t offset)
{
    struct template_dev *priv;
    struct i2c_client *client;
    struct i2c_msg msgs;
    char *buffer;
    long ret;

    priv = (struct template_dev *)file->private;
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    mutex_lock(&priv->lock);

    client = priv->client;
    buffer = (char *)kmalloc(size + 1, GFP_KERNEL);
    if (IS_ERR(buffer))
        return PTR_ERR(buffer);

    *buffer = I2C_DEVICE_WR_REG;
    ret = copy_from_user(buffer + 1, buf, size);
    if (!ret)
        goto out;

    msgs.addr = client->addr,
    msgs.flags = 0;
    msgs.len = size + 1;
    msgs.buf = buffer;
    ret = i2c_transfer(client->adapter, msgs, 1);
    if (ret)
        ret *= (size + 1);

    mutex_unlock(&priv->lock);

out:
    kfree(buffer);
    return ret ? ret : -1;
}

static ssize_t template_read(struct file *filp, 
                            char __user *buf, size_t size, loff_t offset)
{
    struct template_dev *priv;
    long ret;

    priv = (struct template_dev *)file->private;
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    if (!(filp->flag & O_NONBLOCK)) {
        wait_event_interruptible(&priv->wq_h, priv->data_enable);
        priv->data_enable = false;
    }

    ret = copy_to_user(buf, priv->buffer, size < priv->lenth ? size : priv->lenth);
    return ret ? ret : -1;
}

static unsigned int template_poll(struct file *filp, struct poll_table_struct *wait)
{
    struct template_dev *priv;

    priv = (struct template_dev *)file->private;
    if (IS_ERR_OR_NULL(priv))
        return 0;

    poll_wait(filp, &priv->wq_h, wait);

    if (priv->data_enable)
        return POLLIN | POLLRDNORM;

    return 0;
}

static int template_open(struct inode *inode, struct file *filp)
{
    struct template_dev *priv;

    priv = container_of(inode->i_cdev, typeof(*priv), cdev);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    filp->private = priv;

    return 0;
}

static int template_close(struct inode *inode, struct file *filp)
{
    struct template_dev *priv;

    priv = (struct template_dev *)file->private;
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    fasync_helper(-1, filp, 0, &priv->fasync);

    return 0;
}

static int template_fasync(int fd, struct file *filp, int on)
{
    struct template_dev *priv;

    priv = (struct template_dev *)file->private;
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    return fasync_helper(fd, filp, on, &priv->fasync);
}

static const struct file_operations template_fops = {
    .open = template_open,
    .write = template_write,
    .read = template_read,
    .poll = template_poll,
    .release = template_close,
    .fasync = template_fasync,
};

static int template_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
    struct template_dev *priv;
    int ret;
    ...
    
    priv = (struct template_dev *)
                devm_kzalloc(sizeof(struct template_dev), GFP_KERNEL);
    if (IS_ERR(priv))
        return PTR_ERR(priv);

    priv->minors = 1;
    priv->client = client;
    priv->irq = client->irq;
    priv->buffer = template_rx_buffer;
    priv->len = sizeof(template_rx_buffer);
    init_waitqueue_head(&priv->wq_h);
    mutex_init(&priv->lock);
    client->addr = I2C_DEVICE_TEMPLATE_ADDR;

    ret = devm_request_threaded_irq(&client->dev, priv->irq, template_rx_handler, 
                        template_thread_handler, IRQF_ONESHOT, "template", priv);
    if (ret)
        return -EAGAIN;
    
    ...
    ret = alloc_chrdev_region(&priv->devt, 0, priv->minors, "template");
    if (ret < 0)
        return -EAGAIN;

    priv->class = class_create(THIS_MODULE, "template");
    if (IS_ERR(priv->class)) {
        ret = PTR_ERR(priv->class);
        goto out1;
    }

    cdev_init(&priv->cdev, &template_fops);
    ret = cdev_add(&priv->cdev, priv->devt, priv->minors);
    if (ret < 0)
        goto out2;

    priv->dev = device_create(priv->class, 
                                client->dev, priv->devt, NULL, "template");
    if (IS_ERR(priv->dev)) {
        ret = PTR_ERR(priv->dev);
        goto out3;
    }

    i2c_set_clientdata(client, priv);

    return 0;

out3:
    cdev_del(&priv->cdev);
out2:
    class_destroy(priv->class);
out1:
    unregister_chrdev_region(&priv->devt, 1);

    return ret;
}

static int template_remove(struct i2c_client *client)
{
    struct template_dev *priv;

    priv = (struct template_dev *)i2c_get_clientdata(client);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    ...
    free_irq(priv->irq, priv);

    cdev_del(&priv->cdev);
    device_destroy(priv->class, priv->devt);
    class_destroy(priv->class);
    unregister_chrdev_region(&priv->devt, 1);

    kfree(priv);
    i2c_set_clientdata(client, NULL);

    return 0;
}

static struct of_device_id of_template_ids[] = {
    { .compatible = "xx, i2c, template", .data = NULL, },
};

static struct i2_device_id i2c_template_ids[] = {
    { .name = "i2c, template", .driver_data = 0, },
};

static struct i2c_driver template_driver = {
    .probe = template_probe,
    .remove = template_remove,
    
    .driver = {
        .name = "i2c, template",
        .of_match_table = of_template_ids,
    },
    
    .id_table = i2c_template_ids,
};

static int __init template_init(void)
{
    return i2c_add_driver(&template_driver);
}

static void __exit template_exit(void)
{
    i2c_del_driver(&template_driver);
}

module_init(template_init);
module_exit(template_exit);
MODULE_AUTHOR("me");
MODULE_DESCRIPTION("i2c driver for template");
```

-----------------------------------------------------------------------------
#### 2.10. uart
以往我们和蓝牙模块通信：初始化CPU的uart外设配置，开始收发数据；似乎并没有考虑到蓝牙模块愿不愿意通信，更遑论蓝牙有没有初始化了。诸多的通信模块，wifi，zigbee，gps，好像它们也都只管收发数据，自己内部的启动流程，收发数据的原理，cpu都没有关心。
事实上，这些模块不仅有自己的通信芯片，还搭载一个微小的mcu，比如常见的stm32f103c8t6，它完成了对通信芯片的初始化，并对外提供串口，将通信芯片的数据解码后由串口传递。所以，我们的主控cpu只是在和另一个小cpu点对点串口收发，并不是和真正的蓝牙，zigbee芯片通讯。

观察我们的设备树，uart节点下也竟然没有挂接任何子设备，这表示它和spi，i2c存在很大的不同，大多数场景下，它只要初始化好自己，就可以对接子设备...不，应该是其他cpu的uart。
这样就简单了，省去了不相干的设备节点，只留下cpu的板载uart，换言之，芯片原厂bsp工程师可以完全实现uart的驱动代码，而驱动工程师根本不需要管这一块的开发内容。

##### 2.10.1. tty_driver
Linux下，串口被命名为tty，这曾经是一种打印机的名字，对于imx6ull，uart0对应设备节点/dev/ttymxc0，uart1则对应/dev/ttymxc1。
uart驱动在注册时会封装一个tty相关的结构体，当应用层使用：
```c
fd = open("/dev/ttymxc0", O_RDWR | O_NONBLOCK | O_NOCTTY);
```

将产生如下流程:
```
open ---> sys_open ---> do_sys_open ---> tty_open ---> uart_startup
```

tty不单包括串口，USB也在它的管辖范围内，所以，uart在注册时，实际就是注册tty，应用层要使用uart，就得先经过tty，从tty诸多类型中找到uart。
打开“drivers/tty/serial/serial_core.c”，就从uart驱动注册开始：
```c
int uart_register_driver(struct uart_driver *drv)
{
    struct tty_driver *normal;
    ...

    normal = alloc_tty_driver(drv->nr);
    drv->tty_driver = normal;
    ...

    /* 初始化tty */
    normal->driver_name     = drv->driver_name;
    normal->name            = drv->dev_name;
    normal->major           = drv->major;
    normal->minor_start     = drv->minor;
    normal->type            = TTY_DRIVER_TYPE_SERIAL;
    normal->subtype         = SERIAL_TYPE_NORMAL;
    normal->init_termios    = tty_std_termios;
    normal->init_termios.c_cflag = B9600 | CS8 | CREAD | HUPCL | CLOCAL;
    normal->init_termios.c_ispeed = normal->init_termios.c_ospeed = 9600;
    normal->flags           = TTY_DRIVER_REAL_RAW | TTY_DRIVER_DYNAMIC_DEV;

    /* normal->ops = uart_ops */
    tty_set_operations(normal, &uart_ops);
    ...

    /* 注册tty */
    retval = tty_register_driver(normal);
    ...
}
```

别看uart_ops这个函数集带着“uart”这个字眼，它其实是一个tty_operations类型，并非字符设备的file_operations。截取部分内容：
```c
/* drivers/tty/serial/serial_core.c */

static const struct tty_operations uart_ops = {
    .open           = uart_open,
    .close          = uart_close,
    .write          = uart_write,
    .put_char       = uart_put_char,
    .flush_chars    = uart_flush_chars,
    .write_room     = uart_write_room,
    .chars_in_buffer= uart_chars_in_buffer,
    .flush_buffer   = uart_flush_buffer,
    .ioctl          = uart_ioctl,
    .throttle       = uart_throttle,
    .unthrottle     = uart_unthrottle,
    .send_xchar     = uart_send_xchar,
    .set_termios    = uart_set_termios,
    .set_ldisc      = uart_set_ldisc,
    .stop           = uart_stop,
    .start          = uart_start,

    ...
};
```

uart_register_driver保存了uart_ops到normal这个tty_driver类型的结构体中，然后调用tty_register_driver：
```c
int tty_register_driver(struct tty_driver *driver)
{
    ...

    dev = MKDEV(driver->major, driver->minor_start);
    error = register_chrdev_region(dev, driver->num, driver->name);
    ...

    /* 通过uart_register_driver注册的tty, flags无此标志 */
    if (driver->flags & TTY_DRIVER_DYNAMIC_ALLOC) {
        error = tty_cdev_add(driver, dev, 0, driver->num);
        ...
    }

    ...
    /* 所有的tty插入到全局链表tty_drivers */
    list_add(&driver->tty_drivers, &tty_drivers);
    ...

    /* 通过uart_register_driver注册的tty, flags有此标志 */
    if (!(driver->flags & TTY_DRIVER_DYNAMIC_DEV)) {
        for (i = 0; i < driver->num; i++) {
            d = tty_register_device(driver, i, NULL);
            ...
        }
    }
    ...
}
```

通过uart_register_driver注册时，normal->flags = TTY_DRIVER_REAL_RAW | TTY_DRIVER_DYNAMIC_DEV，故tty_register_driver只能注册设备号，无法进行tty_cdev_add，也无法执行上述代码中的tty_register_device。
注册cdev的工作其实是由uart_probe函数完成的：
```c
/* drivers/tty/serial/serial_core.c */

int uart_add_one_port(struct uart_driver *drv, struct uart_port *uport)     
    ---> uart_configure_port(drv, state, uport);
    ---> tty_dev = tty_port_register_device_attr(port, drv->tty_driver, uport->line, uport->dev, port, uport->tty_groups);
        ---> tty_register_device(driver, index, device);
            ---> tty_register_device_attr(driver, index, device, NULL, NULL);
```

核心便在tty_register_device_attr：
```c
/* drivers/tty/tty_io.c */

/*!
 * @param   driver = drv->tty_driver, 由uart_register_driver ---> 
 *                                              tty_register_driver得到
 */
struct device *tty_register_device_attr(struct tty_driver *driver, unsigned index, 
                                    struct device *device, void *drvdata, 
                                    const struct attribute_group **attr_grp)
{
    dev_t devt = MKDEV(driver->major, driver->minor_start) + index;
    ...

    /* 未设置, 正常执行 */
    if (!(driver->flags & TTY_DRIVER_DYNAMIC_ALLOC)) {
        retval = tty_cdev_add(driver, devt, index, 1);
        if (retval)
            goto error;
        cdev = true;
    }
    ...

    dev->devt = devt;
    ...

    retval = device_register(dev);
    ...
}

static int tty_cdev_add(struct tty_driver *driver, dev_t dev, 
                            unsigned int index, unsigned int count)
{
    /* init here, since reused cdevs cause crashes */
    cdev_init(&driver->cdevs[index], &tty_fops);
    driver->cdevs[index].owner = driver->owner;

    return cdev_add(&driver->cdevs[index], dev, count);
}
```

总结一下整个流程：
```c
module_init: 
    ---> uart_register_driver
    ---> platform_driver_register

uart_register_driver
    ---> tty_register_driver
        ---> register_chrdev_region

xxx_probe:
    ---> uart_add_one_port
        ---> tty_port_register_device_attr
            ---> tty_register_device
                ---> tty_register_device_attr
                    ---> tty_cdev_add
                        ---> cdev_init, cdev_add
```

tty_cdev_add函数中出现了tty_fops，它是传递给cdev_init的。没错，它就是我们心心念念的file_operations：
```c
static const struct file_operations tty_fops = {
    .llseek         = no_llseek,
    .read           = tty_read,
    .write          = tty_write,
    .poll           = tty_poll,
    .unlocked_ioctl = tty_ioctl,
    .compat_ioctl   = tty_compat_ioctl,
    .open           = tty_open,
    .release        = tty_release,
    .fasync         = tty_fasync,
};
```

tty_fops用于tty注册时赋值给cdev->ops，当应用层调用open时：
```
sys_open ---> do_sys_open ---> cdev->ops->open (tty_open)
```

且看tty_open：
```c
struct tty_struct {
    int magic;
    struct kref kref;
    struct device *dev;
    struct tty_driver *driver;
    const struct tty_operations *ops;
    int index;

    ...
    struct tty_port *port;
};

static int tty_open(struct inode *inode, struct file *filp)
{
    struct tty_struct *tty;
    struct tty_driver *driver = NULL;
    int noctty, retval;
    ...

    noctty = filp->f_flags & O_NOCTTY;
    ...

    tty = tty_open_current_tty(device, filp);
    if (!tty) {
        driver = tty_lookup_driver(device, filp, &noctty, &index);
        ...

        tty = tty_driver_lookup_tty(driver, inode, index);
        ...

        if (!tty) {
            /*!
             * 调用: tty_struct *tty = alloc_tty_struct ---> 
             *                      tty->ops = driver->ops; 
             */
            tty = tty_init_dev(driver, index);
        }
    }

    tty_add_file(tty, filp);

    /* 执行tty->ops->open, 即driver->ops->open, 即uart_ops.open */
    if (tty->ops->open)
        retval = tty->ops->open(tty, filp);

    if (retval) {
        ...
        if (signal_pending(current))
            return retval;

        schedule();

        if (tty_hung_up_p(filp))
            filp->f_op = &tty_fops;
    }

    ...
}
```

driver->ops就是之前看过的tty_operations类型的uart_ops，它在这里被传递给tty_struct类型的结构体tty，并调用：
```c
if (tty->ops->open)
    retval = tty->ops->open(tty, filp);
        ---> uart_ops.open(tty, filp);
```

于是：
```c
===> uart_ops.open(tty, filp) 
    ---> uart_open(tty, filp)
        ---> retval = uart_startup(tty, state, 0);
            ---> retval = uart_port_startup(tty, state, init_hw);
                ---> retval = uport->ops->startup(uport);
```

所以：
```c
open 
    ---> sys_open 
        ---> do_sys_open 
            ---> cdev->ops->open 
                ---> tty->ops->open 
                    ---> uport->ops->startup

/* 即: */
open 
    ---> sys_open 
        ---> do_sys_open 
            ---> file_operations::open 
                ---> tty_operations::open 
                    ---> uart_ops::startup

/* 即: */
open 
    ---> sys_open 
        ---> do_sys_open 
            ---> tty_open 
                ---> uart_open 
                         /* 某xxx芯片的驱动，uport为uart_port结构 */
                    ---> xxx_startup
```

##### 2.10.2. uart_port
一个uart_port表示一个uart端口，使用uart_add_one_port函数可注册。
定义如下：
```c
struct uart_port {
    /* in/out[bwl] */
    unsigned long iobase;

    /* read/write[bwl] */
    unsigned char __iomem *membase; 
    
    unsigned int (*serial_in)(struct uart_port *, int);
    void (*serial_out)(struct uart_port *, int, int);
    void (*set_termios)(struct uart_port *, 
                        struct ktermios *new, struct ktermios *old);
    void (*set_mctrl)(struct uart_port *, unsigned int);
    int  (*startup)(struct uart_port *port);
    void (*shutdown)(struct uart_port *port);
    void (*throttle)(struct uart_port *port);
    void (*unthrottle)(struct uart_port *port);
    int  (*handle_irq)(struct uart_port *);
    void (*pm)(struct uart_port *, unsigned int state, unsigned int old);
    void (*handle_break)(struct uart_port *);
    int  (*rs485_config)(struct uart_port *, struct serial_rs485 *rs485);
    ...

    const struct uart_ops *ops;
    ...
};
```

其中：
```c
struct uart_ops {
    unsigned int (*tx_empty)(struct uart_port *);
    void (*set_mctrl)(struct uart_port *, unsigned int mctrl);
    unsigned int (*get_mctrl)(struct uart_port *);
    void (*stop_tx)(struct uart_port *);
    void (*start_tx)(struct uart_port *);
    void (*throttle)(struct uart_port *);
    void (*unthrottle)(struct uart_port *);
    void (*send_xchar)(struct uart_port *, char ch);
    void (*stop_rx)(struct uart_port *);
    void (*enable_ms)(struct uart_port *);
    void (*break_ctl)(struct uart_port *, int ctl);
    int  (*startup)(struct uart_port *);
    void (*shutdown)(struct uart_port *);
    void (*flush_buffer)(struct uart_port *);
    void (*set_termios)(struct uart_port *, 
                        struct ktermios *new, struct ktermios *old);
    void (*set_ldisc)(struct uart_port *, struct ktermios *);
    void (*pm)(struct uart_port *, unsigned int state, unsigned int oldstate);

    const char *(*type)(struct uart_port *);
    void (*release_port)(struct uart_port *);
    int  (*request_port)(struct uart_port *);
    void (*config_port)(struct uart_port *, int);
    int  (*verify_port)(struct uart_port *, struct serial_struct *);
    int  (*ioctl)(struct uart_port *, unsigned int, unsigned long);
    ...
};
```

一般由芯片制造单位定义和填充uart_ops函数集，分配uart_port结构体，并完成初始化，最终调用uart_add_one_port注册uart_port。
可参考内核源码：drivers/tty/serial/imx.c。

-----------------------------------------------------------------------------
#### 2.11. dma
    （敬请期待）

-----------------------------------------------------------------------------
#### 2.12. framebuffer
Linux使用帧缓冲framebuffer（简称为“fb”）来表示显示设备，因为显示设备依赖于显存（显示图像帧缓冲区），为了实现图像的连贯和清晰，必须保证显示数据的快速读取，防止掉帧。故而显存便具一席之地。
首先回顾一下，在“输入设备”的那一章，input的主设备号是在input_init函数被申请和注册的，它一次性申请了1024个次设备号，由evdev_connect调用input_get_new_minor来逐个分配；这1024个输入设备共用一个evdev_fops，也支持开发者自己定义inputdev.open和inputdev.close，由evdev_fops.open调用inputdev.open，close同理。
framebuffer也是这么一个情况。它首先拥有一个主设备号，然后支持各种显示设备作为次设备注册，并给它们分配次设备号。所有的显示设备都共用一个file_operations接口，并允许它们定义自己的open、read、write、ioctl和close函数，由这个共用的file_operations对下调用，即层层嵌套。

且看：
```c
/* <linux/major.h> */
#define FB_MAJOR        29  /* /dev/fb* framebuffers */

/* drivers/video/fbdev/core/fbmem.c */

static const struct file_operations fb_fops = {
    .owner      = THIS_MODULE,
    .read       = fb_read,
    .write      = fb_write,
    .unlocked_ioctl = fb_ioctl,
    
#ifdef CONFIG_COMPAT
    .compat_ioctl = fb_compat_ioctl,
#endif
    .mmap       = fb_mmap,
    .open       = fb_open,
    .release    = fb_release,

    .llseek     = default_llseek,
};

static int __init fbmem_init(void)
{
    proc_create("fb", 0, NULL, &fb_proc_fops);

    /* 主设备号29用于frambuffer, 后续显示设备均基于此分配次设备号 */
    if (register_chrdev(FB_MAJOR, "fb", &fb_fops))
        printk("unable to get major %d for fb devs\n", FB_MAJOR);

    fb_class = class_create(THIS_MODULE, "graphics");
    if (IS_ERR(fb_class)) {
        printk(KERN_WARNING 
            "Unable to create fb class; errno = %ld\n", PTR_ERR(fb_class));
        fb_class = NULL;
    }
    return 0;
}
```

##### 2.12.1. 屏幕参数
先看两个比较重要的结构体（“include/uapi/linux/fb.h”）。
1）LCD固定参数：
```c
struct fb_fix_screeninfo {
    /* identification string eg "TT Builtin" */
    char id[16];
    /* 显存物理地址 */
    unsigned long smem_start;
    /* 显存的大小 */
    __u32 smem_len;
    /* 类型 */
    __u32 type;
    /* 子类型 */
    __u32 type_aux;
    /* 屏幕颜色模式, 如白, 黑, 真彩, ... */
    __u32 visual;

    /* zero if no hardware panning */
    __u16 xpanstep;
    /* zero if no hardware panning */
    __u16 ypanstep;
    /* zero if no hardware ywrap */
    __u16 ywrapstep;
    /* length of a line in bytes */
    __u32 line_length;
    /* Start of Memory Mapped I/O (physical address) */
    unsigned long mmio_start;
    /* Length of Memory Mapped I/O */
    __u32 mmio_len;
    /* Indicate to driver which specific chip/card we have */
    __u32 accel;
    /* see FB_CAP_* */
    __u16 capabilities;
    /* Reserved for future compatibility */
    __u16 reserved[2];
};
```

2）LCD可变参数
```c
struct fb_var_screeninfo {
    /* 可视屏幕的x方向宽度, 也就是可以看到的图像宽度 */
    __u32 xres;
    /* 可视屏幕的y方向宽度, 也就是可以看到的图像高度 */
    __u32 yres;
    /* 虚拟屏幕的x方向宽度, 也就是整个屏幕的宽度, 边沿不一定看得到图像 */
    __u32 xres_virtual;
    /* 虚拟屏幕的y方向宽度, 也就是整个屏幕的高度, 边沿不一定看得到图像 */
    __u32 yres_virtual;
    /* x方向上, 虚拟屏幕边界到可视屏幕边界的距离 */
    __u32 xoffset;
    /* y方向上, 虚拟屏幕边界到可视屏幕边界的距离 */
    __u32 yoffset;

    /* bpp, 每个像素点占几个bit; 比如RGB888, 每个像素占8 * 3 = 24bits */
    __u32 bits_per_pixel;
    /* 0 = color, 1 = grayscale, >1 = FOURCC */
    __u32 grayscale;
    /* 真彩, RGB颜色位域, 下同 */
    struct fb_bitfield red;
    struct fb_bitfield green;
    struct fb_bitfield blue;
    /* transparency */
    struct fb_bitfield transp;

    /* != 0 Non standard pixel format */
    __u32 nonstd;
    /* see FB_ACTIVATE_* */
    __u32 activate;

    /* 图像的高度 */
    __u32 height;
    /* 图像的宽度 */
    __u32 width;

    /* (OBSOLETE) see fb_info.flags */
    __u32 accel_flags;

    /* Timing: All values in pixclocks, except pixclock (of course) */
    /* 像素时钟(单位: 皮秒), 即每个像素点占用的时间周期 */
    __u32 pixclock;
    /* 水平同步后沿, 每行图像左边沿, HBP; 单位: pixclock */
    __u32 left_margin;
    /* 水平同步前沿, 每行图像右边沿, HFP; 单位: pixclock */
    __u32 right_margin;
    /* 垂直同步后沿, 每帧图像上边沿, VBP; 单位: hsync */
    __u32 upper_margin;
    /* 垂直同步前沿, 每帧图像下边沿, VFP; 单位: hsync */
    __u32 lower_margin;
    /* 水平同步信号脉宽, 每个hsync的下降沿表示一行图像的开始; 单位: pixclock */
    __u32 hsync_len;
    /* 垂直同步信号脉宽, 每个vsync的下降沿表示一帧图像的开始; 单位: hsync */
    __u32 vsync_len;

    /* see FB_SYNC_* */
    __u32 sync;
    /* see FB_VMODE_* */
    __u32 vmode;
    /* angle we rotate counter clockwise */
    __u32 rotate;
    /* colorspace for FOURCC-based modes */
    __u32 colorspace;
    /* Reserved for future compatibility */
    __u32 reserved[4];
};

/* 颜色用位域表示偏移和大小 */
struct fb_bitfield {
    /* 颜色偏移, 比如RGB565: R, 偏移11bit; G: 偏移5bit; B: 偏移0bit */
    __u32 offset;
    /* 位域的大小, 比如RGB565: R, 占5bit; G: 占6bit; B: 占5bit */
    __u32 length;
    /* != 0 : Most significant bit is right */
    __u32 msb_right;
};
```

显示屏的各个属性在前面《片上外设与SDK应用》这一章已经描述过，可变参数结构体包含了这些属性，如水平前沿、垂直前沿等，从注释可以看到各个成员的含义；固定参数主要是显存相关，如显存基址、大小等。一般设备树的“display”节点的各个属性值会被解析到fb_var_screeninfo结构体，比如设备树可能这样写：
```c
lcd0: display {
    compatible = "osddisplays,osd057T0559-34ts", "panel-dpi";
    label = "lcd";

    panel-timing {
        clock-frequency = <50000000>;  /* pixclock */
        hactive = <1024>;               /* width */
        vactive = <600>;                /* height */
        hfront-porch = <160>;           /* HFP: right_margin */
        hback-porch = <140>;            /* HBP: left_margin */
        hsync-len = <20>;               /* hsync_len */
        vback-porch = <20>;             /* VBP: upper_margin */
        vfront-porch = <12>;            /* VFP: lower_margin */
        vsync-len = <3>;                /* vsync_len */
        hsync-active = <0>;             /* hsync_enable level */
        vsync-active = <0>;             /* vsync_enable level */
        de-active = <1>;                /* enable level */
        pixelclk-active = <0>;
    };

    port {
        lcd_in: endpoint {
            remote-endpoint = <&dpi_out>;
        };
    };
};
```

##### 2.12.2. fb_info
framebuffer使用fb_info表示一个帧缓冲，而结构体fb_fix_screeninfo和fb_var_screeninfo最终都嵌入到fb_info结构体中。
```c
/* include/linux/fb.h */

struct fb_info {
    atomic_t count;
    int node;
    int flags;
    /* Lock for open/release/ioctl funcs */
    struct mutex lock;
    /* Lock for fb_mmap and smem_* fields */
    struct mutex mm_lock;
    /* Current var */
    struct fb_var_screeninfo var;
    /* Current fix */
    struct fb_fix_screeninfo fix;
    /* Current Monitor specs */
    struct fb_monspecs monspecs;
    /* Framebuffer event queue */
    struct work_struct queue;
    /* Image hardware mapper */
    struct fb_pixmap pixmap;
    /* Cursor hardware mapper */
    struct fb_pixmap sprite;
    /* Current cmap */
    struct fb_cmap cmap;
    /* mode list */
    struct list_head modelist;
    /* current mode */
    struct fb_videomode *mode;

#ifdef CONFIG_FB_BACKLIGHT
    /* assigned backlight device */
    /* set before framebuffer registration,
       remove after unregister */
    struct backlight_device *bl_dev;

    /* Backlight level curve */
    struct mutex bl_curve_mutex;
    u8 bl_curve[FB_BACKLIGHT_LEVELS];
#endif

    struct fb_ops *fbops;
    /* This is the parent */
    struct device *device;
    /* This is this fb device */
    struct device *dev;
    /* private sysfs flags */
    int class_flag;

    /* Virtual address */
    char __iomem *screen_base;
    /* Amount of ioremapped VRAM or 0 */
    unsigned long screen_size;
    /* Fake palette of 16 colors */
    void *pseudo_palette;

    /* Hardware state i.e suspend */
    u32 state;
    /* fbcon use-only private area */
    void *fbcon_par;
    /* 私有变量暂存指针 */
    void *par;

    ...
};

/* state成员有两种取值 */
#define FBINFO_STATE_RUNNING            0
#define FBINFO_STATE_SUSPENDED          1
```

虽然fbmem_init函数已经注册了主设备号，但并没有建立设备节点（device_create）, 而是交由开发者自己添加；开发者使用以下接口来注册framebuffer。

申请fb：
```c
struct fb_info *framebuffer_alloc(size_t size, struct device *dev);
```

释放fb：
```c
void framebuffer_release(struct fb_info *info);
```

注册fb：
```c
int register_framebuffer(struct fb_info *fb_info);
```

注销fb：
```c
int unregister_framebuffer(struct fb_info *fb_info);
```

注册fb其实就是分配一个次设备号，然后将fb_info保存到全局数据中去；这样的用法已经屡见不鲜，不仅有应用程序的file结构体（返回fd），还有我们的主设备号的分配和注册方式，都是利用了一个全局数组，通过检索空闲位置返回数组下标，作为文件描述符，或主设备号，或fb的次设备号，再将结构体的地址（指针）存进该数据位置，比如struct file *，struct char_device_struct *，struct fb_info *，……。
framebuffer所用的是registered_fb数组：
```c
struct fb_info *registered_fb[32] __read_mostly;
int num_registered_fb __read_mostly;
```

每注册一个新的fb，全局变量num_registered_fb++。
注意到fb_info中有一个fbops成员，这其实是提供给驱动开发者自定义的函数接口，当应用程序打开fb设备文件时，最终调用fb_fops.open；fb_fops.open再去检查是否有定义fb_info.fbops->open，若有，再往下继续调用。fbops是一个fb_ops结构，是file_operations龙生九子的一种表现：
```c
struct fb_ops {
    /* open/release and usage marking */
    struct module *owner;
    int (*fb_open)(struct fb_info *info, int user);
    int (*fb_release)(struct fb_info *info, int user);

    /* For framebuffers with strange non linear layouts or that do not
     * work with normal memory mapped access
     */
    ssize_t (*fb_read)(struct fb_info *info, 
                    char __user *buf, size_t count, loff_t *ppos);
    ssize_t (*fb_write)(struct fb_info *info, 
                    const char __user *buf, size_t count, loff_t *ppos);

    /* checks var and eventually tweaks it to something supported,
     * DO NOT MODIFY PAR */
    int (*fb_check_var)(struct fb_var_screeninfo *var, struct fb_info *info);

    /* set the video mode according to info->var */
    int (*fb_set_par)(struct fb_info *info);
    ...

    /* wait for blit idle, optional */
    int (*fb_sync)(struct fb_info *info);

    /* perform fb specific ioctl (optional) */
    int (*fb_ioctl)(struct fb_info *info, unsigned int cmd, unsigned long arg);

    /* Handle 32bit compat ioctl (optional) */
    int (*fb_compat_ioctl)(struct fb_info *info, unsigned cmd, unsigned long arg);

    /* perform fb specific mmap */
    int (*fb_mmap)(struct fb_info *info, struct vm_area_struct *vma);
    ...

    /* teardown any resources to do with this framebuffer */
    void (*fb_destroy)(struct fb_info *info);
    ...
};
```

各个函数成员和file_operations基本是对应的关系，是file_operations的下一层。

其实直接看示例便能大致了解了：
```c
struct template_fb {
    struct fb_info *fb_info;

};

static int template_mmap(struct fb_info *info, struct vm_area_struct *vma)
{
    struct template_fb *priv;

    priv = (struct template_fb *)fb_info->par;
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;
}

static int template_set_par(struct fb_info *info)
{
    /* LCD Configure */
}

static int template_ioctl(struct fb_info *info, unsigned int cmd, unsigned long arg)
{
    return 0;
}

static const struct fb_ops template_fbops = {
    .fb_set_par = template_set_par,
    .fb_ioctl = template_ioctl,
    .fb_mmap = template_mmap,
};

static int template_display_init(struct platform_device *pdev)
{
    struct template_fb *priv;
    int ret;

    priv = (struct template_fb *)platform_get_drvdata(pdev);
    ...
}

static int template_probe_dt(struct platform_device *pdev)
{
    struct template_fb *priv;
    int ret;

    priv = (struct template_fb *)platform_get_drvdata(pdev);
    ...
}

static int template_probe(struct platform_device *pdev)
{
    struct template_fb *priv;
    struct fb_info *fb_info;
    int ret;

    fb_info = framebuffer_alloc(sizeof(struct template_fb), &pdev->dev);
    if (IS_ERR(fb_info))
        return -EINVAL;

    priv = (struct template_fb *)fb_info->par;
    if (IS_ERR_OR_NULL(priv)) {
        ret = -ENOMEM;
        goto out1;
    }

    priv->fb_info = fb_info;
    fb_info->fbops = &template_fbops;
    platform_set_drvdata(pdev, priv);

    /* 从设备树获取信息 */
    ret = template_probe_dt(pdev);
    if (ret)
        goto out2;

    /* 初始化硬件, 写显示屏寄存器 */
    ret = template_display_init(pdev);
    if (ret)
        goto out2;

    /* 注册framebuffer */
    ret = register_framebuffer(fb_info);
    if (ret < 0)
        goto out2;

    return 0;

out2:
    platform_set_drvdata(pdev, NULL);
out1:
    framebuffer_release(fb_info);

    return ret;
}

static int template_remove(struct platform_device *pdev)
{
    struct template_fb *priv;

    priv = (struct template_fb *)platform_get_drvdata(pdev);
    if (IS_ERR_OR_NULL(priv))
        return -ENOMEM;

    unregister_framebuffer(priv->fb_info);
    framebuffer_release(priv->fb_info);
    platform_set_drvdata(pdev, NULL);

    return 0;
}
```

-----------------------------------------------------------------------------
#### 2.13. 混杂设备
混杂设备，其实就是“其他”设备。细心的小朋友就会发现，之前我们在注册字符设备的时候，全局chrdevs的大小是255，这意味着我们的主设备号是有限的，如果每注册一个设备就占据一个主设备号，很快就会满员，新的设备就要被拒之门外。不过，次设备号理论上却是无限的，因为它本身是一个散列表，并没有数组大小的约束。当然也仅是理论上，它其实还受到了设备号这个词的约束；我们知道，设备号是主设备号和次设备号的合体，在32位处理器中它只是一个32位整型，而宏MKDEV只允许次设备号使用低22位，故次设备号其实也有上限，不过“2 ^ 22”可以算是半个天文数字，开发者并不需要担心罢了。
既然次设备号上限很高，而主设备号有限，不如干脆只使用其中某个主设备号，然后所有的新设备都安排在这个主设备号里面，只给它们分配次设备号，这样便能缓解设备数量过多，而chrdevs全局数组过小的问题了。
在“include/uapi/linux/major.h”中有一堆宏，表示每个主设备号对应的意义：
```c
#define MISC_MAJOR          10  /* misc_device */
#define INPUT_MAJOR         13  /* inputdev */
#define FB_MAJOR            29  /* fb */
```

在上一章framebuffer和inputdev中，已看过它们的主设备号，不过它们是特定设备，属于输入或显示功能相关的一类，占据某一个主设备号，无可厚非。主设备号10被专门用于misc混杂设备，即本章的主角了。
一个misc设备使用结构体miscdevice描述（注意，misc和device之间并没有下划线）：
```c
/* <include/linux/miscdevice.h> */

struct miscdevice  {
    int minor;
    const char *name;
    const struct file_operations *fops;
    struct list_head list;
    struct device *parent;
    struct device *this_device;
    const struct attribute_group **groups;
    const char *nodename;
    umode_t mode;
};
```

一眼便能看到file_operations结构体，故miscdevice仅适用于字符设备驱动。

注册miscdevice：
```c
int misc_register(struct miscdevice *misc);
```

注销miscdevice：
```c
int misc_deregister(struct miscdevice *misc);
```

miscdevice与fb_info十分相似，这里的注册混杂设备，本质是在分配次设备号，因为主设备号已经被内核固定了，并不需要开发者再去操心。内核中规定了许多misc次设备号，比如：
```c
/* <include/linux/miscdevice.h> */
#define WATCHDOG_MINOR      130 /* Watchdog timer */
#define TEMP_MINOR          131 /* Temperature Sensor */
#define EFI_RTC_MINOR       136 /* EFI Time services */
```

主设备号是在系统初始化的时候注册的：
```c
/* <drivers/char/misc.c> */

/* misc_init已事先完成class和chardev的创建, 并占据了主设备号MISC_MAJOR */
static int __init misc_init(void)
{
    ...
    misc_class = class_create(THIS_MODULE, "misc");
    ...
    if (register_chrdev(MISC_MAJOR, "misc", &misc_fops))
        goto fail_printk;
    ...
}
subsys_initcall(misc_init);
```

misc_fops就是miscdevice的file_operations，可见，真正与应用层file结构体接口的是misc_init函数定义的misc_fops，并非我们前面看到的miscdevice结构体下的成员fops；事实上，后者是被misc_fops所调用，即，miscdevice::fops本质是misc_fops的下一层。当设备注册后, 应用程序open该设备文件 ---> sys_open ---> do_sys_open ---> ... ---> misc_fops.open，在misc_fops.open中会调用次设备的fops::open，然后用次设备的fops替换掉自己。以下代码中的misc_open，即结构体misc_fops的open成员：
```c
static int misc_open(struct inode * inode, struct file * file)
{
    /* 从inode结构体的设备号成员中偏移得到次设备号 */
    int minor = iminor(inode);
    struct miscdevice *c;
    int err = -ENODEV;
    const struct file_operations *new_fops = NULL;
    
    ...
    /* 
     * 遍历, 获取符合次设备号的fops;
     * misc_init调用register_chrdev霸占了该主设备号下所有次设备号, 
     *      即所有次设备共用一个cdev, 共用一个misc_open
     */
    list_for_each_entry(c, &misc_list, list) {
        if (c->minor == minor) {
            new_fops = fops_get(c->fops);
            break;
        }
    }
    
    ...
    file->private_data = c;

    err = 0;
    
    /* 用new_fops替换掉file->f_op, 后续read/write等操作都将直接使用new_fops */
    replace_fops(file, new_fops);
    
    /* new_fops即具体次设备的fops */
    if (file->f_op->open)
        err = file->f_op->open(inode,file);
        
    ...
    return err;
}
```

一些不想占用主设备号，又不归属于任何一种特定设备（如输入设备、显示设备）的驱动便可以用misc_register注册为混杂设备，但需要自行定义和填充miscdevice结构体，包括自己的fops成员，以便misc_fops调用。
比如可以这样写：
```c
static const struct file_operations template_fops = {
    .open       = template_open,
    .release    = template_release,
    .write      = template_write,
    .read       = template_read,
    
    .unlocked_ioctl = template_ioctl,
};

/* 指定次设备号为1024 */
struct miscdevice template_device = {
    .minor = 1024,
    .name = "template",
    .fops = &template_fops,
}

static int __init template_driver_init(void)
{
    ...
    ret = misc_register(&template_device);
    ...
}
```

其中misc_register的原型如下，主要是合并主次设备号，注册device，并插入到misc链表中：
```c
int misc_register(struct miscdevice * misc)
{
    ...
    INIT_LIST_HEAD(&misc->list);
    dev = MKDEV(MISC_MAJOR, misc->minor);
    ...
    
    /* 注册device */
    misc->this_device = device_create_with_groups(misc_class, 
                misc->parent, dev, misc, misc->groups, "%s", misc->name);
    ...
    
    /* 插入到misc_list链表中, 后续查找次设备将使用此链表 */
    list_add(&misc->list, &misc_list);
}
```
