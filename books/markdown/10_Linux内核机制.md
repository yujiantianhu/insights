<h1 align="center">第10章 Linux内核机制</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 通用方法](#1-通用方法)
  - [1.1. printk](#11-printk)
  - [1.2. container\_of](#12-container_of)
  - [1.3. IS\_ERR](#13-is_err)
  - [1.4. BUG\_ON](#14-bug_on)
- [2. 链表与数据结构](#2-链表与数据结构)
  - [2.1. 位图](#21-位图)
  - [2.2. 单向链表](#22-单向链表)
  - [2.3. 双向链表](#23-双向链表)
  - [2.4. 基数树](#24-基数树)
  - [2.5. 二叉树](#25-二叉树)
  - [2.6. 红黑树](#26-红黑树)
- [3. 内核定时器](#3-内核定时器)
  - [3.1. jiffies](#31-jiffies)
  - [3.2. timer\_list](#32-timer_list)
- [4. 进程管理](#4-进程管理)
  - [4.1. 父进程与子进程](#41-父进程与子进程)
  - [4.2. 进程调度](#42-进程调度)
  - [4.3. 进程间通信](#43-进程间通信)
  - [4.4. 线程](#44-线程)
  - [4.5. POSIX API](#45-posix-api)
- [5. 内存管理](#5-内存管理)
  - [5.1. 进程地址空间](#51-进程地址空间)
  - [5.2. 内存分配](#52-内存分配)
  - [5.3. 单级页表与二级页表](#53-单级页表与二级页表)
    - [5.3.1. 单级页表](#531-单级页表)
    - [5.3.2. 二级页表](#532-二级页表)
  - [5.4. 内存管理单元（mmu）](#54-内存管理单元mmu)
- [6. 同步与互斥](#6-同步与互斥)
  - [6.1. 临界资源](#61-临界资源)
  - [6.2. 原子变量](#62-原子变量)
  - [6.3. 自旋锁](#63-自旋锁)
  - [6.4. 信号量](#64-信号量)
  - [6.5. 互斥锁](#65-互斥锁)
- [7. 阻塞、休眠与唤醒](#7-阻塞休眠与唤醒)
  - [7.1. 等待队列](#71-等待队列)
  - [7.2. select、poll与epoll](#72-selectpoll与epoll)
    - [7.2.1. 驱动层](#721-驱动层)
    - [7.2.2. select](#722-select)
    - [7.2.3. poll](#723-poll)
    - [7.2.4. epoll](#724-epoll)
  - [7.3. 异步通知](#73-异步通知)
- [8. IO与内存访问](#8-io与内存访问)
  - [8.1. ioremap](#81-ioremap)
  - [8.2. writel/readl](#82-writelreadl)
- [9. 隐式调用](#9-隐式调用)

-----------------------------------------------------------------------------
#### 1. 通用方法
##### 1.1. printk
功能同printf，主要用于内核空间，可将信息记录到log，并调用控制台驱动（如串口驱动/dev/tty*）来输出信息。
在“include/linux/kern_levels.h”中定义了printk的8个级别：
```c
/* ASCII Start Of Header */
#define KERN_SOH        "\001"
#define KERN_SOH_ASCII  '\001'

/* 紧急事件, system is unusable */
#define KERN_EMERG      KERN_SOH "0"

/* action must be taken immediately */
#define KERN_ALERT      KERN_SOH "1"

/* 临界条件(critical conditions), 比如严重的软件或硬件错误 */
#define KERN_CRIT       KERN_SOH "2"

/* error conditions, 驱动程序常用此表示硬件错误 */
#define KERN_ERR        KERN_SOH "3"

/* warning conditions, 不会对系统造成影响 */
#define KERN_WARNING    KERN_SOH "4"

/* normal but significant condition, 有必要进行一些提示信息 */
#define KERN_NOTICE     KERN_SOH "5"

/* informational, 提示性的信息 */
#define KERN_INFO       KERN_SOH "6"

/* debug-level messages */
#define KERN_DEBUG      KERN_SOH "7"
```

数字越小，级别越高；默认打印等级为4（KERN_WARNING），低于此等级（5 ~ 7）不会被打印；可通过“cat /proc/sys/kernel/printk”查看。
有几个比较有意思的写法，可变参数宏：
```c
#define debug(fmt, ...)         { printf(fmt, ##__VA_ARGS__); }
#define LOG(fmt, ...)           do { printf(fmt, ##__VA_ARGS__); } while(0)
#define output(fmt, args...)    do { printf(fmt, args); } while(0)
#define show(...)               do { printf(__VA_ARGS__); } while(0)
```

##### 1.2. container_of
有时候我们希望通过某一个结构体成员，反推出该结构体的首地址，可以使用内核的container_of宏定义。
```c
/* <linux/kernel.h> */

#define container_of(ptr, type, member) (   \
    const typeof( ((type *)0)->member ) *__mptr = (ptr);    \
    (type *)( (char *)__mptr - offsetof(type,member) );})
```

typeof是GNU C支持的一个关键字，可以获取某一个变量的类型，比如：
```c
unsigned char a;
typeof(a) b;
```

这里的变量b也将是一个unsigned char类型。
offsetof可以获取一个成员在结构体中的偏移量，内核使用GCC内建函数来实现。
```c
#define __compiler_offsetof(a, b)   __builtin_offsetof(a, b)

#undef offsetof
#ifdef __compiler_offsetof
#define offsetof(TYPE, MEMBER)      __compiler_offsetof(TYPE, MEMBER)
#else
#define offsetof(TYPE, MEMBER)      ((size_t)&((TYPE *)0)->MEMBER)
#endif
```

比如这里有个结构体：
```c
struct template {
    unsigned int a;
    unsigned int b;
};

struct template stu;
```

显然，对于一个4字节对齐的结构体而言，变量a作为第一个成员，在结构体中的偏移量为0，而变量b的偏移量 = sizeof(a)，即offsetof(struct template, b) = 4。
如果已经知道b的地址p = &stu.b，那么结构体实例对象stu的地址为：
```c
struct template *ptr = (char *)p - offsetof(struct template, b);
```

则ptr的值与stu的地址相等。
container_of封装了上述操作，以便我们快速获取结构体的地址。

##### 1.3. IS_ERR
一般我们判断一个内存地址是否合法，让它与NULL比较即可，因为非法内存指针往往都是赋值为0。但，当我们处理一些错误信息的时候，如果都是返回NULL，则不易定位错误发生的原因。比如：

```c
#define NULL       ((void *)0)

int *template_func1(int val)
{
    int *p;

    if (val == 1)
        return NULL;
    
    if (val < 0)
        return NULL;

    p = malloc(20);
    if (p == NULL)
        return NULL;

    *p = val;
    return p;
}
```

当template_func1返回NULL时，你无法知道具体的原因，到底是因为val等于1，还是小于0导致的，甚至是malloc分配内存异常引起的；通常我们喜欢区分错误码，用错误码的值来判断原因。比如另一个函数：
```c
#define NULL       ((void *)0)

int template_fun2(int **ptr, int val)
{
    int *p;

    if (val == 1)
        return -1;
    
    if (val < 0)
        return -2;

    p = malloc(20);
    if (p == NULL)
        return -3;

    *ptr = p;
    **ptr = val;
    
    return 0;
}
```

根据具体情况可分别返回-1、-2、-3和0，我们可以根据tmeplate_func2函数的返回值，迅速定位出问题的位置。
能否将这两个函数结合起来呢？也就是说，不返回NULL，而是返回指针错误码。注意到，-1对应16进制为0xffffffff，-2对应16进制为0xfffffffe，而如果将这两个数当成内存地址，你会发现这是内存的高地址区域。Linux在配置虚拟地址与物理地址映射关系时，会留出高地址4KB的区域，用于错误码的表示。比如：
```c
#define NULL       ((void *)0)

int *template_func3(int val)
{
    int *p;

    if (val == 1)
        return (int *)(-1);
    
    if (val < 0)
        return (int *)(-2);

    p = malloc(20);
    if (p == NULL)
        return (int *)(-3);

    *p = val;
    return p;
}
```

返回值不再是NULL，而是改成判断指针错误码。如：
```c
void template_func4(void)
{
    int *p = template_func3(0);

    if ((unsigned int)p >= 0xfffff001) {
        printf("Error! Code is %ld\n", (int)p);
        return;
    }

    ...
}
```

内核提供了一套接口来实现该功能：
```c
/* <linux/err.h> */

#define MAX_ERRNO           4095

/* 判断x是否大于-4095 (0xfffff001) */
#define IS_ERR_VALUE(x)     unlikely((unsigned long)(void *)(x) >= (unsigned long)-MAX_ERRNO)

/* 错误码转指针 */
static inline void * __must_check ERR_PTR(long error)
{
    return (void *) error;
}

/* 指针转错误码 */
static inline long __must_check PTR_ERR(__force const void *ptr)
{
    return (long) ptr;
}

/* 判断指针错误码是否是负值 (负值表示错误) */
static inline bool __must_check IS_ERR(__force const void *ptr)
{
    return IS_ERR_VALUE((unsigned long)ptr);
}

/* 顺便判断是否为NULL */
static inline bool __must_check IS_ERR_OR_NULL(__force const void *ptr)
{
    return unlikely(!ptr) || IS_ERR_VALUE((unsigned long)ptr);
}
```

在“uapi/asm-generic/errno.h”、“uapi/asm-generic/errno-base.h”中定义了大量错误码，如：
```c
#define EPERM           1       /* Operation not permitted */
#define ENOENT          2       /* No such file or directory */
#define ESRCH           3       /* No such process */
#define EINTR           4       /* Interrupted system call */
#define EIO             5       /* I/O error */
#define ENXIO           6       /* No such device or address */
#define E2BIG           7       /* Argument list too long */
#define ENOEXEC         8       /* Exec format error */
#define EBADF           9       /* Bad file number */
#define ECHILD          10      /* No child processes */
#define EAGAIN          11      /* Try again */
#define ENOMEM          12      /* Out of memory */
#define EACCES          13      /* Permission denied */
#define EFAULT          14      /* Bad address */
#define ENOTBLK         15      /* Block device required */
#define EBUSY           16      /* Device or resource busy */

#define ENODEV          19      /* No such device */
#define ENOTDIR         20      /* Not a directory */
#define EISDIR          21      /* Is a directory */
#define EINVAL          22      /* Invalid argument */

#define ETXTBSY         26      /* Text file busy */
#define EFBIG           27      /* File too large */
```

使用宏的名字来代替错误值即可。如：
```c
#define NULL       ((void *)0)

int *template_func5(int val)
{
    int *p;

    if (!val)
        return ERR_PTR(-EINVAL);

    p = malloc(20);
    if (p == NULL)
        return ERR_PTR(-ENOMEM);

    *p = val;
    return p;
}

void template_func6(void)
{
    int *p = template_func5(0);

    if (IS_ERR(p)) {
        printf("Error! Code is %ld\n", PTR_ERR(p));
        return;
    }

    ...
}
```

##### 1.4. BUG_ON
    （敬请期待）

#### 2. 链表与数据结构
##### 2.1. 位图
    （敬请期待）

##### 2.2. 单向链表
如果说指针是C语言的精髓，那链表在Linux中也当得起这个地位。内核大量的数据结构都是链表， 最常见的就是堆区的内存分配，在函数中用局部变量接取堆区分配的内存地址后，再插入到全局链表中，保存为全局变量，等下次再从链表中遍历拿到。

##### 2.3. 双向链表
单向链表只能向后搜索，不易于分析前后关系，故双向链表更受欢迎。内核专门为双向链表构建了一个结构体：
```c
struct list_head {
    struct list_head *next, *prev;
};
```

next和prev分别指向下一个和上一个list_head结构体地址，各个list_head连成一串。整个结构体会被嵌入到需要做链表的其他结构中，如：
```c
struct template {
    char *name;
    struct list_head list;
};

struct template student1;
struct template student2;

...
```

我希望所有的template结构都能组成链表，比如name成员就用来存放教室里每个学生的名字，所有学生构成链表，点名的时候就从第一个学生开始。注意到，template结构体并不包含next、prev成员，无法直接被用于链表；需要调取list成员的next、prev，间接插入到链表中。
假设有一个全局链表global_list，为了next和prev能插进来，它必然也得是list_head结构：
```c
struct list_head global_list;
```

我们可以将student插入全局链表的尾部，只需：
```c
student1.list.next = &global_list;
student1.list.prev = global_list.prev;
global_list.prev = &student1.list;
```

要将student从链表中删除，只需：
```c
student1.list.prev->next = student1.list.next;
student1.list.next->prev = student1.list.prev;
student1.list.next = student1.list.prev = &student1.list;
```

不过，list成员被链进去了，与student有什么关系呢？我们可以使用上一章出现过的container_of来反推出template结构体的地址，从而得到student实例。即：通过template结构体可以得到list成员，获取到next和prev所指向的前后链表项；通过全局链表global_list可以获得每个链表项，通过链表项得到list_head结构体地址（对应template结构体的list成员），再借助container_of反推出template结构体地址（list成员的地址 ---> template结构体地址）。
内核有一个宏帮我们封装了这个操作：
```c
/* <linux/list.h> */

/* ptr: 链表项的地址; type: 父结构体类型; member: 链表项在父结构体中对应的成员名称 */
#define list_entry(ptr, type, member)       container_of(ptr, type, member)
```

以下就是内核对list_head的各种操作接口了，包括插入链表、删除、查询等。
```c
#define LIST_HEAD_INIT(name) { &(name), &(name) }

#define LIST_HEAD(name) \
    struct list_head name = LIST_HEAD_INIT(name)

static inline void INIT_LIST_HEAD(struct list_head *list);
static inline void list_add(struct list_head *new, struct list_head *head);
static inline void list_add_tail(struct list_head *new, struct list_head *head);
static inline void list_del(struct list_head *entry);
static inline int list_empty(const struct list_head *head);

#define list_first_entry(ptr, type, member) \
    list_entry((ptr)->next, type, member)

#define list_last_entry(ptr, type, member) \
    list_entry((ptr)->prev, type, member)

#define list_next_entry(pos, member) \
    list_entry((pos)->member.next, typeof(*(pos)), member)

#define list_for_each(pos, head) \
    for (pos = (head)->next; pos != (head); pos = pos->next)

#define list_for_each_prev(pos, head) \
    for (pos = (head)->prev; pos != (head); pos = pos->prev)

#define list_for_each_entry(pos, head, member)      \
    for (pos = list_first_entry(head, typeof(*pos), member);    \
         &pos->member != (head);                    \
         pos = list_next_entry(pos, member))

#define list_for_each_entry_from(pos, head, member)     \
    for (; &pos->member != (head);                    \
         pos = list_next_entry(pos, member))

#define list_for_each_safe(pos, n, head) \
    for (pos = (head)->next, n = pos->next; pos != (head); \
        pos = n, n = pos->next)

#define list_for_each_prev_safe(pos, n, head) \
    for (pos = (head)->prev, n = pos->prev; \
         pos != (head); \
         pos = n, n = pos->prev)

#define list_for_each_entry_safe(pos, n, head, member)      \
    for (pos = list_first_entry(head, typeof(*pos), member),    \
         n = list_next_entry(pos, member);            \
         &pos->member != (head);                     \
         pos = n, n = list_next_entry(n, member))
```

##### 2.4. 基数树
    （敬请期待）

##### 2.5. 二叉树
    （敬请期待）

##### 2.6. 红黑树
    （敬请期待）

#### 3. 内核定时器
##### 3.1. jiffies
硬件为内核提供了一个系统定时器用以计算流逝的时间，系统定时器以某种频率自行触发时钟中断，该频率可以通过编程预定，称为节拍率。
节拍在内核中定义如下：
```c
#define CONFIG_HZ           100
#define HZ                  CONFIG_HZ
#define USER_HZ             100
#define CLOCK_PER_SEC       (USER_HZ)
```

即默认1秒钟100个节拍，每个节拍10ms，这也是内核定时器的周期。当然，也可以设置CONFIG_HZ为1000，这样1个节拍就是1ms，代价是内核定时器对应的超时中断服务程序就会频繁触发，影响整体运行效率。
内核使用全局变量jiffies来记录系统启动以来产生的节拍总数，每过一个节拍就会自动加1（即内核定时器超时中断每触发一次，变量jiffies++）。如CONFIG_HZ为100，则1s内jiffies将自动加100（jiffies += 100）。也可以根据jiffies得到系统已运行的时间，即系统运行时间 = 节拍总数 / 每秒产生的节拍数 = jiffies / HZ。当然，变量必然具有类型，当jiffies为32位整型变量时，最大可记录的节拍数为4294967296，即最大可记录的系统运行时间为 = 4294967296 / 100 = 42949673s = 715828min = 11930h = 497天 = 1.38年。当节拍数计满4294967296后，jiffies将重新由0开始；显然32位的jiffies无法长时间维持两年乃至数年时间。在64位机器上，采用jiffies_64作为节拍记录变量，这是一个64位的整型变量，可支持的运行时长达58亿年，根本不需要考虑会溢出归0的问题。
jiffies在“include/linux/jiffies.h”中被定义：
```c
unsigned long volatile __attribute__((section(".data"))) jiffies;
```

内核中还提供了一套节拍-时间转化的API，内容如下：
```c
/* 节拍数转时间(ms, us, ns) */
unsigned int jiffies_to_msecs(const unsigned long j);
unsigned int jiffies_to_usecs(const unsigned long j);
static inline u64 jiffies_to_nsecs(const unsigned long j);

/* 时间转节拍数 */
unsigned long msecs_to_jiffies(const unsigned int m);
unsigned long usecs_to_jiffies(const unsigned int u);
unsigned long nsecs_to_jiffies(u64 n);
```

以及用于时间比较的几个宏：
```c
#define typecheck(type,x) \
({  type __dummy; \
    typeof(x) __dummy2; \
    (void)(&__dummy == &__dummy2); \
    1; \
})

/* 这几个接口可用来判断是否超时 */
/* b - a < 0 ? ===> a > b ? 1 : 0 */
#define time_after(a,b)     \
    (typecheck(unsigned long, a) && \
     typecheck(unsigned long, b) && \
     ((long)((b) - (a)) < 0))
     
/* a < b ? 1 : 0 */
#define time_before(a,b)    time_after(b,a)

/* a >= b ? 1 : 0 */
#define time_after_eq(a,b)  \
    (typecheck(unsigned long, a) && \
     typecheck(unsigned long, b) && \
     ((long)((a) - (b)) >= 0)) 
     
/* a <= b ? 1 : 0 */
#define time_before_eq(a,b) time_after_eq(b,a)
```

比如在某个进程的主循环中判断时间有没有过去100ms，可以这么写：
```c
void template_timer(void)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(100);      /* 100ms */
    
    for (;;) {
        /* 若jiffies > timeout */
        if (time_after(jiffies, timeout) {
            ...

            /* 更新时间, 等待下一次 */
            timeout = jiffies + msecs_to_jiffies(100);
        }
    }
}
```

##### 3.2. timer_list
虽然有time_after等接口可用于判断时间是否满足，但目前的做法也只是在主循环中一次又一次判断if条件，当代码前后都比较复杂时，时间便失去了准确度。所以我们期望能在jiffies刚刚到达预期值的时候，就能及时处理我们想做的事情，也就是把我们的任务与内核定时器中断服务程序关联到一处。
内核定时器中断函数本质上讲属于内核的一部分，而我们的超时任务属于用户需求，往往需求不止一个，可能100ms的时候要点个灯，200ms的时候要发个警报，如果每接到一个任务就修改定时器中断函数的内容，那内核就会变得臃肿，且具有极高的耦合性。
timer_list翻译过来就是定时器链表，它本质是一个结构体，用于设置超时时间、超时后要执行的回调函数（即用户需求）、传给回调函数的变量，然后将我们定义的这个结构体变量作为链表插入到全局链表头（也就是内核定时器的中断全局链表），这样中断服务程序只需要几句固定的代码：循环判断全局链表的各个子项，当时间有溢出时调用对应的回调函数。这样不管全局链表有几个子项，甚至为空，都不需要再关心内核定时器中断处理程序，只需要维护各个子项（定时器链表）即可。

timer_list的内容如下：
```c
struct timer_list {
    /* 链表, 用于管理定时器全局链表 */
    struct list_head entry;
    /* 预期的节拍数 (节拍间隔 = expires - jiffies) */
    unsigned long expires;
    struct tvec_base *base;

    /* 回调函数, 参数为data */
    void (*function)(unsigned long);
    unsigned long data;

    int slack;
};
```

配合如下宏可创建并初始化一个timer_list：
```c
/*!
 * @param   _name: 结构体变量名
 * @param   _function: 超时处理函数
 * @param   _expires: 超时时间节拍
 * @param   _data: 参数, 一般为私有变量地址
 */
#define DEFINE_TIMER(_name, _function, _expires, _data) \
    struct timer_list _name = TIMER_INITIALIZER(_function, _expires, _data)
        
#define init_timer(timer)                       __init_timer((timer), 0)
#define setup_timer(_timer, fn, data)    \
    do {    \
        init_timer(_timer);  \
        (_timer)->function = (_fn); \
        (_timer)->data = (_data);   \
    } while (0)
```

使用如下API便可将创建好的timer_list插入到定时器全局链表中，以等待内核定时器中断服务程序的处理；或从全局链表中移除：
```c
/* 向内核注册/注销定时器, 之后定时器开始运行/停止 */
void add_timer(struct timer_list *timer)
int del_timer(struct timer_list * timer)

/* 对于SMP多核对称结构, 需等待其他CPU使用完定时器后才能删除; 单核无所谓 */
#ifdef CONFIG_SMP
  extern int del_timer_sync(struct timer_list *timer);
#else
#define del_timer_sync(t)      del_timer(t)
#endif
```

当超时触发并处理完回调函数后，应及时更新expires成员的值，此时的expires已经小于当前jiffies，无法再满足下一次超时判断（jiffies > expires）。可以手动修改，比如周期值是1000个节拍：
```c
timer->expires = jiffies + 1000;
```

更建议使用内核提供的mod_timer（该函数同时含有add_timer的功能）：
```c
/* 修改超时节拍, 一般在超时处理函数中调用, 表示已超时, 需重新装载超时节拍 */
int mod_timer(struct timer_list *timer, unsigned long expires);
```

用法示例（局部代码）：
```c
/* 在进程初始化时被调用 */
static int template_timer_open(struct inode *inode, struct file *filp)
{
    /* 申请一块内存, 存放timer_list结构体数据; 申请过程可阻塞 */
    struct timer_list *timer = (struct timer_list *)kzalloc(sizeof(struct timer_list), GFP_KERNEL);
    
    /* 若timer是一个非法的指针(地址不在内存范围内) */
    if (IS_ERR(timer))
        return PTR_ERR(timer);
        
    /* 初始化定时器, 赋值回调函数和参数 */
    setup_timer(timer, template_timer_handler, (unsigned long)timer);
    /* 等同于add_timer和expires成员修改二合一, 插入到全局链表并启动定时器 */
    mod_timer(timer, jiffies + msecs_to_jiffies(100));
    
    /* 保存以便close函数使用 */
    filp->private = timer;
}

/* 在进程退出时被调用 */
static int template_timer_close(struct inode *inode, struct file *filp)
{
    /* 取出保存的timer地址 */
    struct timer_list *timer = (struct timer_list *)filp->private;
    
    /* 若timer是一个非法的指针(地址不在内存范围内), 返回一个负值(错误码) */
    if (IS_ERR(timer))
        return -EINVAL;

    /* 从全局链表中移除该链表项 */
    del_timer_sync(timer);
    /* 释放, 返回内存池 */
    kfree(timer);
}

/* 回调函数, 在内核定时器中断处理函数中被调用 */
void template_timer_handler(unsigned long args)
{
    /* 回调函数的参数args, 其实就是timer_list的data成员 */
    struct timer_list *timer = (struct timer_list *)args;
    
    /* 若timer是一个非法的指针(地址不在内存范围内) */
    if (IS_ERR(timer))
        return;
        
    printk("template timer timeout!\n");
    
    /* 更新expires成员的值, 周期为100个节拍 */
    mod_timer(timer, jiffies + msecs_to_jiffies(100));
}
```

#### 4. 进程管理
Linux是一个多进程系统，无需多说；它使用一个task_struct来管理一个进程。在“include/linux/sched.h”有如下定义：
```c
struct task_struct {
    /* -1 unrunnable, 0 runnable, >0 stopped */
    volatile long state;
    void *stack;
    atomic_t usage;
    /* per process flags, defined below */
    unsigned int flags;
    unsigned int ptrace;
    ...

    int on_rq;
    /* 保存动态优先级 */
    int prio;
    /* 保存静态优先级, 取值范围一般为100 ~ 139(值越大, 优先级越低) */
    int static_prio;
    /* 由静态优先级和调度策略决定 */
    int normal_prio;
    /* 保存实时优先级, 取值范围0 ~ 99(值越大, 优先级越低) */
    unsigned int rt_priority;
    const struct sched_class *sched_class;
    ...

    unsigned int policy;
    int nr_cpus_allowed;
    cpumask_t cpus_allowed;
    ...

    /* 内存空间描述符; 内核线程: mm = NULL */
    struct mm_struct *mm;
    /* 进程运行时所使用的进程描述符 */
    struct mm_struct *active_mm;
    ...

    /* per-thread vma caching */
    u32 vmacache_seqnum;
    struct vm_area_struct *vmacache[VMACACHE_SIZE];
    ...
    /* 进程退出状态 */
    int exit_state;
    ...
    /* process id, 进程标识符 */
    pid_t pid;
    /* thread group id, 线程组标识符 */
    pid_t tgid;
    ...

    /* 当前运行进程的父进程; 若父进程不存在, 指向init进程 */
    struct task_struct __rcu *real_parent;
    /* 当前进程的父进程; 作为父进程的子进程, 终止时要向父进程发送wait4() */
    struct task_struct __rcu *parent;
    /* 当前进程的子进程链表, 自己作为链表头; 链表项为各个子进程的slibling */
    struct list_head children;
    /* 当前进程的兄弟进程链表; 链表头为父进程parent->children */
    struct list_head sibling;
    ...

    /* PID/PID hash table linkage. */
    struct pid_link pids[PIDTYPE_MAX];
    ...
    /* context switch counts */
    unsigned long nvcsw, nivcsw;
    /* monotonic time in nsec */
    u64 start_time;
    /* boot based time in nsec */
    u64 real_start_time;
    
    /* 
     * mm fault and swap info: 
     * this can arguably be seen as either mm-specific or thread-specific 
     */
    unsigned long min_flt, maj_flt;
    struct task_cputime cputime_expires;
    struct list_head cpu_timers[3];
    ...

    /* CPU-specific state of this task */
    struct thread_struct thread;
    /* filesystem information */
    struct fs_struct *fs;
    /* open file information */
    struct files_struct *files;
    /* namespaces */
    struct nsproxy *nsproxy;
    /* signal handlers */
    struct signal_struct *signal;
    struct sighand_struct *sighand;
    ...

    /* stacked block device info */
    struct bio_list *bio_list;
    ...

    struct rcu_head rcu;
    /* cache last used pipe for splice */
    struct pipe_inode_info *splice_pipe;
    struct page_frag task_frag;
    ...
};
```

其中state成员表示进程的运行状态（运行/不运行/停止），exit_state成员表示进程的退出状态。它们可以取下面某一个值：
```c
/* 正在运行, 或将要执行 */
#define TASK_RUNNING            0
/* 挂起, 当条件满足后转为就绪态; 可被信号打断而唤醒 */
#define TASK_INTERRUPTIBLE      1
/* 挂起, 但无法被信号唤醒, 只有资源可用时才能被唤醒 */
#define TASK_UNINTERRUPTIBLE    2
/* 进程停止运行, 但进程还存在, 只是不执行 */
#define __TASK_STOPPED          4
/* 进程被debugger等进程监视 */
#define __TASK_TRACED           8
    
/* in tsk->exit_state */
/* 进程被杀死, 完全终结 */
#define EXIT_DEAD               16
/* 进程被终止, 成为僵尸进程 */
#define EXIT_ZOMBIE             32
#define EXIT_TRACE              (EXIT_ZOMBIE | EXIT_DEAD)
    
/* in tsk->state again */
#define TASK_DEAD               64
#define TASK_WAKEKILL           128
#define TASK_WAKING             256
#define TASK_PARKED             512
#define TASK_STATE_MAX          1024
#define TASK_KILLABLE           (TASK_WAKEKILL | TASK_UNINTERRUPTIBLE)
#define TASK_STOPPED            (TASK_WAKEKILL | __TASK_STOPPED)
#define TASK_TRACED             (TASK_WAKEKILL | __TASK_TRACED)
/* Convenience macros for the sake of wake_up */
#define TASK_NORMAL             (TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)
#define TASK_ALL                (TASK_NORMAL | __TASK_STOPPED | __TASK_TRACED)
                            
/* get_task_state() */
#define TASK_REPORT \
            (TASK_RUNNING | TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE | \
            __TASK_STOPPED | __TASK_TRACED | EXIT_ZOMBIE | EXIT_DEAD)
```

flags成员反应进程的状态信息：
```c
/* 进程开始关闭 */
#define PF_EXITING              0x00000004
/* 进程已被创建, 但未执行 */
#define PF_FORKNOEXEC           0x00000040
/* 进程具有超级用户权限 */
#define PF_SUPERPRIV            0x00000100
/* 进程被某个信号杀死 */
#define PF_SIGNALED             0x00000400
/* 这是个内核线程 */
#define PF_KTHREAD              0x00200000
```

创建进程（拷贝当前进程作为子进程，并受RCU机制影响：只读访问，写时复制）：
```c
pid_t fork(void);
```

进程创建完成后，将经历各种状态的转化切换，即前面所说的state成员的各种形态。流程大致为：
```
fork() ---> TASK_RUNNING(就绪);
TASK_RUNNING(就绪) ---> schedule() ---> context_switch() ---> TASK_RUNNING(运行);
TASK_RUNNING(运行) ---> 高优先级抢占 ---> TASK_RUNNING(就绪);
TASK_RUNNING(运行) ---> 等待事件导致阻塞 ---> TASK_INTERRUPTIBLE/TASK_UNINTERRUPTIBLE ---> 等待唤醒 ---> TASK_RUNNING(就绪);
TASK_RUNNING(运行) ---> do_exit() ---> __TASK_STOPPED
```

##### 4.1. 父进程与子进程
当子进程退出时，PID并不会释放，而是保留在内存中；子进程task->exit_state被置为EXIT_ZOMBIE，进程终止，并向其父进程发送（-SIGCHLD）信号；父进程将响应此信号，调用wait()或waitpid()来回收子进程的资源，之后子进程彻底消失。那么：
1）孤儿进程：若父进程比子进程结束的快，子进程将失去父亲，成为孤儿。当子进程终止时，资源无法被已终止的父进程回收。此时init进程将对这些孤儿进程进行领养，由init进程来回收它们；
2）僵尸进程：在子进程结束，到父进程回收资源的这一段时间内，子进程成为僵尸，既无法被执行，又保留在内存中。父进程如果正在忙，或正在阻塞引起睡眠，都无法及时回收子进程。
a）大量的僵尸进程会占用pid号，对新进程的创建不利。
    b）僵尸进程已经是“尸体”，无法响应异步信号，若要手动杀死它们，只能杀死它们的父进程；当失去父进程后，僵尸进程就是孤儿进程，将由init进程来负责回收。
    c）注意，不可以杀死init进程，一旦祖师爷进程被杀死，系统将关机。
3）守护进程：在用户退出登录后，仍在后台运行的进程。

在shell输入：pstree，可查看父进程和子进程的关系树。

##### 4.2. 进程调度
关于进程和线程：进程是一个程序的运行形式，如./app.exe，./app.out；线程是进程中每一个子任务，所有线程共享该进程的资源，每个线程之间可以直接访问，如同共享内存；
- 1）进程是拥有资源的基本单位，进程的创建需要分配资源，线程的创建则共享进程的资源；线程是调度的基本单位。
- 2）一个线程只属于一个进程，一个进程可以有多个线程。

进程和线程都有优先级的设定，优先级高的进程优先获得CPU的控制权，优先级低的进程要等高优先级进程放弃CPU后才能执行。
进程优先级由静态优先级和动态优先级决定，静态优先级由nice值（范围：-20 ~ 19）决定，nice值越小，优先级越高，时间片越大。可通过shell输入如下命令修改某个进程的nice值：renice [val] [PID]；比如修改PID号为999的进程，nice值改成-10：renice -10 999。

先看一个比较有趣的设定：
```c
/* 进程内核栈 */
union thread_union {                                   
    struct thread_info thread_info;                
    unsigned long stack[THREAD_SIZE/sizeof(long)];
};

register unsigned long current_stack_pointer asm ("sp");

static inline struct thread_info *current_thread_info(void)
{
    return (struct thread_info *)(current_stack_pointer & ~(THREAD_SIZE - 1));
}
```

在一个进程中，栈的大小为8K（THREAD_SIZE）：0 ~ （THREAD_SIZE - 1），sp自然指向栈顶，即8K - 1；THREAD_SIZE = 8192 ===> ~（8192 - 1）= 0xffffe000；
sp & 0xffffe000 ===> 假设栈顶是0x1fffffff，那么不管sp现在是指向哪个栈地址，是0x1fffffff还是0x1fffe123，按往下8K对齐后都是0x1fffe000。根据thread_union，该位置也同时是thread_info的起始地址。
常用API：
```c
#define get_current()                       (current_thread_info()->task)
#define current                             get_current()

/* 设置某个进程状态 */  
#define set_task_state(tsk, state_value)    set_mb((tsk)->state, (state_value))
/* 设置当前进程状态 */  
#define set_current_state(state_value)      set_mb(current->state, (state_value))
```

schedule函数是用于进程调度的API，但它最终是通过调用汇编入口__switch_to实现的进程上下文切换。
```c
/*!
 * 发起一次进程调度
 * prev: 当前进程, 同时也是要被调度的"上一个"进程; next: 下一个进程, 将被调度运行
 */
asmlinkage __visible void __sched schedule(void)
    /* <kernel/sched/core.c> */
    ---> __schedule();
        ---> next = pick_next_task(rq, prev);
        ---> context_switch(rq, prev, next);
            ---> switch_to(prev, next, prev);
                /* <arch/arm/kernel/entry_armv.S> */
                ---> _switch_to(prev,task_thread_info(prev),sk_thread_info(next))
```

##### 4.3. 进程间通信
IPC（进程间通信）的六种方式：共享内存，管道，FIFO（有名管道），信号，消息队列，socket。

##### 4.4. 线程
    （敬请期待）

##### 4.5. POSIX API
    （敬请期待）

#### 5. 内存管理
##### 5.1. 进程地址空间
对于32位处理器，一个进程的地址空间为4GB （2 ^ 32），如果这是一个物理地址，相当于我们一整个4GB的DDR被某一个进程独享，而其他进程将失去可利用的资源，也就是说，Linux将变成一个单任务的裸核程序。而这也意味着，要想实现多任务，便要购买几百个G容量的DDR，想想都不可思议。事实上，这里的进程地址空间，指的是虚拟地址，它让每个进程都认为自己在独享一整个4GB的DDR，且另一个事实是，进程不会用掉整个DDR，当运行时需要用到某一块虚拟地址空间时，再去请求MMU返回物理地址的映射，动态分配物理内存空间。这样一来，虚拟地址层面，进程认为自己独占了所有的内存空间；物理地址层面，动态映射物理地址为虚拟地址，但一般不会分配完所有的物理地址空间，给一个进程映射所需的物理地址后，剩下的物理空间再用于其他进程的映射。虚拟地址和物理地址之间并非线性关系，一般而言，进程的虚拟地址连续，而物理地址碎片化。
跟一个完整的裸核程序一样，一个进程相当于一个裸核程序，有自己的代码段、数据段、堆区和栈区，分布如下：

```
    --------------- |------------------|        ---> 0xFFFFFFFF
          ^              临时映射区     
          |         --------------------        ---> FIXADDR_TOP 0xFFFFF000
          |              固定映射区     
          |         --------------------        ---> FIXADDR_START
          |              永久映射区     
  内核虚拟内存空间   --------------------        ---> VMALLOC_END
        (1GB)         vmalloc动态映射区 
          |         --------------------        ---> VMALLOC_START
          |               8M 保留区      
          |         --------------------        ---> (ZONE_HIGHMEM) 高端内存区起始地址 3G + 896M
          |             NORMAL映射区    
          |         --------------------        ---> (ZONE_NORMAL) 内存区起始地址 3G + 16M
          v              DMA映射区
    --------------- |------------------|        ---> (ZONE_DMA) 内存起始地址 3G: 0xC0000000; 用户空间大小TASK_SIZE = 3G
          ^                 栈
          |         --------------------
          |              待分配区域
          |         --------------------
          |          文件映射与匿名映射区
          |         --------------------
          |              待分配区域
          |         --------------------
   进程虚拟内存空间           堆
        (3GB)       --------------------
          |                bss段
          |         --------------------
          |                data段
          |         --------------------
          |                text段
          |         --------------------        ---> 0x08048000
          v                保留区
    --------------- |------------------|        ---> 0x00000000
```

注意到，高地址的1GB是内核空间，这是为了让进程能够访问内核层的资源，共享给所有进程的内存区域，虽然不同进程的内核空间在进程中的地址不同，但本质都是同一份。低地址的3GB为用户空间，是各个进程的私有资源。多个进程可以“同时”访问同一个内核层的资源，这就是并发与竞争；而各个进程的用户空间互不干扰，一个进程无法直接访问其他进程的用户空间，要想传递其他进程的数据，就需要建立消息机制，这就是进程间通信（IPC）。
总结：
- 1）每个进程拥有4GB地址空间，0（0x00000000）~ （3G - 1）（0xBFFFFFFF）为用户空间，3G（0xC0000000）~ （4G - 1）（0xFFFFFFFF）为内核空间，而内核空间的资源为各进程共享，即：虽然地址不同，但指向的都是同一份内核资源。
内核空间为所有进程共享，每个进程均可通过系统调用进入内核（所谓系统调用，即应用层 ---> 汇编代码（切换工作模式，跳转到内核）---> 内核空间）；
- 2）用户空间的3GB内存仅对当前进程有效，其他进程不可见；
- 3）进程地址空间最顶部为栈区，若超出栈的容量，将触发一个页故障（page fault），linux的expand_stack()会处理这个异常，比如再次调用acct_stack_growth()来检查是否还有合适的地方用于栈的增长；
- 4）如果栈的大小低于RLIMIT_STACK（通常为8MB），那么栈的大小可以被增加；但如果达到了最大可增加的大小，将导致栈溢出（stack overflow），触发段错误（segmentation fault）。

##### 5.2. 内存分配
对于用户空间，内存分配可使用C标准库的malloc函数，或C++的new等，从堆区中分配内存；对于内核空间，ZONE_DMA（<= 16MB）、ZONE_NORMAL（<= 896MB）和ZONE_HIGHMEM（高端内存）为三个可分配的内存区，当内核需要申请内存时，将根据用途和存储大小从这三个区中取出一个内存块，以供内核使用。
页是内存分配的基本单位，每一页通过一个结构体struct page来表示。内核中提供了分配物理页的函数，可在“include/linux/gfp.h”和“mm/page_alloc.c”中查看。

```c
/* 返回物理页的页帧, 即page结构体; order: 需分配的页数 = (1 << order) */
static inline struct page *alloc_pages(gfp_t gfp_mask, unsigned int order);
/* order固定为0, 分配一页; 返回值: 物理页的页帧 */
#define alloc_page(gfp_mask)            alloc_pages(gfp_mask, 0)
/* 释放已分配的页 */
void __free_pages(struct page *page, unsigned int order);
#define __free_page(page)               __free_pages((page), 0)

/*!
 * @brief   分配物理页
 * @param   gfp_mask: 由于函数调用page_address, 不可配置__GFP_HIGHMEM
 * @param   order: 需分配的页数 = (1 << order)
 * @retval  物理页对应的虚拟地址
 */
unsigned long __get_free_pages(gfp_t gfp_mask, unsigned int order)
{
    struct page *page;

    /* gfp_mask不可配置__GFP_HIGHMEM */
    VM_BUG_ON((gfp_mask & __GFP_HIGHMEM) != 0);

    page = alloc_pages(gfp_mask, order);
    if (!page)
        return 0;
    
    /* 
     * gfp_mask不可配置__GFP_HIGHMEM:
     * 本函数会返回虚拟地址, 但--->
     * 高端内存对应的物理 <---> 虚拟地址映射关系不会一直存在, 可能会引发错误
     */
    return (unsigned long) page_address(page);    
}

/* order固定为0, 分配一页; 返回值: 物理页对应的虚拟地址 */
#define __get_free_page(gfp_mask)       __get_free_pages((gfp_mask), 0)
/* 分配一个物理页, 并清0 */
unsigned long get_zeroed_page(gfp_t gfp_mask);
/* 释放已分配的页 */
void free_pages(unsigned long addr, unsigned int order);
#define free_page(addr)                 free_pages((addr), 0)

/* (include/linux/slab.h) */
/* 分配一块以字节为单位的连续内存 */
static __always_inline void *kmalloc(size_t size, gfp_t flags);
/* kmalloc + 清0操作 */
static inline void *kzalloc(size_t size, gfp_t flags);
/* 申请一块数组: 大小为n * size; n: 数组的长度; size: 每个元素的大小 */
static inline void *kcalloc(size_t n, size_t size, gfp_t flags);
/* 释放一块内存 */
void kfree(const void *objp);
```

以上函数需要传入一个gfp_t类型的参数，这其实是一个枚举变量类型，主要是告诉内核：应该从3个内存区的哪一个分配内存，是否可以睡眠等等。一般用于DMA存储的内存，应指定从ZONE_DMA分配，否则从ZONE_NORMAL分配；如无必要，不会用到高端内存。一般而言，中断不允许睡眠，因为中断的优先级至高无上，且内核一般不允许中断嵌套，当一个中断服务程序睡眠后，不但进程打断不了它，其他中断也因为已经被禁止而无法抢占，于是内核就陷入了死机，故当运行在中断时，应使用不允许睡眠的内存分配方式。
内核中的gfp_t分为3种类型：
- （1）行为修饰符
```c
#define __GFP_WAIT                      /* 分配器可以睡眠 */
#define __GFP_HIGH                      /* 分配器可以访问紧急事件缓冲池 */
#define __GFP_IO                        /* 分配器可以启动磁盘I/O */
#define __GFP_FS                        /* 分配器可以启动文件系统I/O */
#define __GFP_COLD                      /* 分配器应该使用高速缓存中快要淘汰出去的页 */
#define __GFP_NOWARN                    /* 分配器将不打印失败警告 */
#define __GFP_NORETRY                   /* 分配器在分配失败时绝不会重新分配 */
#define __GFP_MEMALLOC                  /* Allow access to emergency reserves */
#define __GFP_COMP                      /* Add compound page metadata */
#define __GFP_ZERO                      /* Return zeroed page on success */
```

- （2）区修饰符
```c
#define __GFP_DMA                       /* 从ZONE_DMA分配 */
#define __GFP_HIGHMEM                   /* 从ZONE_HIGHMEM或ZONE_NORMAL分配 */
#define __GFP_DMA32	       
```

- （3）类型标志

其实就是行为修饰符和区修饰符的合体。
```c
/* 不会睡眠, 可用于中断 */
#define GFP_ATOMIC  (__GFP_HIGH)

/* 不会睡眠, 若内存分配失败, 也不会紧急事件缓冲池来分配 */
#define GFP_NOWAIT  (GFP_ATOMIC & ~__GFP_HIGH)
#define GFP_NOIO    (__GFP_WAIT)
#define GFP_NOFS    (__GFP_WAIT | __GFP_IO)

/* 会睡眠, 中断程序不可使用 */
#define GFP_KERNEL  (__GFP_WAIT | __GFP_IO | __GFP_FS)

/* 用户空间分配 */
#define GFP_USER    (__GFP_WAIT | __GFP_IO | __GFP_FS | __GFP_HARDWALL)
#define GFP_DMA     __GFP_DMA
```

根据具体用途，配置不同的类型标志，比如：
```
进程上下文, 可以睡眠: 使用带__GFP_WAIT的标志(GFP_KERNEL, GFP_USER, ...);
进程上下文, 不能睡眠: GFP_ATOMIC;
中断, 软中断, tasklet: GFP_ATOMIC;
使用ZONE_DMA, 可以睡眠: GFP_DMA | GFP_KERNEL;
使用ZONE_DMA, 不可以睡眠: GFP_DMA | GFP_ATOMIC;
未指定GFP_DMA时, 默认从ZONE_NORMAL中分配内存.
```

一般内核使用kmalloc和kfree来分配和释放内存，使用kmalloc分配的内存，页在物理地址上连续，在虚拟地址上也一定连续；与之类似的还有一个vmalloc和vfree函数，使用vmalloc分配的内存，页在虚拟地址上连续，在物理地址上不一定连续（需要建立专门的页表项，为虚拟地址和各个不连续的物理地址确定映射关系）。
```c
/* 分配一个虚拟地址连续的内存 */
void *vmalloc(unsigned long size);
/* 释放内存 */
void vfree(const void *addr);
```

##### 5.3. 单级页表与二级页表
上一章提到vmalloc需要建立专门的页表项，那这里便有了一个页表的词汇。早在Linux内核启动过程的相关章节中，提到过一个“__create_page_tables”函数，该函数主要用于建立一级页表。
段和区在上一个章节已描述，且内存分配的几个函数中，就有以页为单位的内存分配函数（一页或者多页）。页是内存管理的基本单位，1页 = 4KB = 4096字节，对于4GB的物理内存（即4 * 1024 * 1024 KB），则一共有1024 * 1024 = 1048576个物理页面；内核采用虚拟地址空间管理每个进程的资源，当访问虚拟地址时，将通过相关的映射关系找到对应的物理页面，最终读写物理内存资源。内核采用页表来保存这种映射关系。
所谓页表，其实就是页 + 表，每个表中存储物理页的地址，命中情况，以及权限（读写、 执行）。

| 英文术语   | 含义  |
| --------- | ----- |
| PGD       | 页全局目录, 即一级页表 |
| PDT       | 页目录表, 同PGD |
| PDE       | 一级页表的内容（页表项）, 指向二级页表的地址 |
| PUD       | 页上级目录, 对于三级页表来说, 它的PUD就是二级页表(64位系统才会有三级页表) |
| PMD       | 页中间目录, 在一级页表和三级页表之间的就是二级页表(64位系统才会有三级页表) |
| PTT       | 最下层页表, 它的每一项称为PTE |
| PTE       | 最下层页表项入口, 页表条目, 指向物理页的地址 |

32位系统中，每4K（4096字节）表示一页，页表本质就是内存中的一张页面，每张页面都有自己的内存地址；而我们一个内存地址要占用4个字节，故一张页表便可以存储1024个地址变量（x86的一个PTT可以存放1024个PTE，如果是arm32，则一个PTT只能存放256个PTE，即256张物理页的基址）。
想象一下，如果将一张页面所能存储的最大1024个4字节变量排成1024列，就如同一个只有1行，而列数为1024的表格，页表因而得名。

页表每一列都存储着一个内存地址，其实就是它下级页表的起始地址。比如PDT是页目录项，按4字节对齐划分为1024列，每一列对应的内存地址称为PDE，地址内存储的即为各个二级页表的起始地址；每个二级页表也有1024列，每一列对应的内存地址称为PTT，地址内存储的其实就是各个一级页表的起始地址；每个一级页表也有1024列，每一列对应的内存地址称为PTE，地址内存储的其实就是各个物理页的起始地址。即，1个PTE存储1张物理页的起始地址，而1张物理页的大小是4K，故1个PTT可以表示1024 * 4K = 4M物理页大小，故1个PDT可以表示1024 * 4M = 4G，刚好可以表示一整个物理内存。
页表是为了存储虚拟地址和物理地址的映射关系而存在的，Linux系统采用虚拟地址空间，当我们访问一个虚拟地址时，虚拟地址会逐个剖析各级页表，最终找到PDE，知道是哪张物理页的第几个偏移，从而访问到物理地址。换言之，虚拟地址其实就是各级页表的页帧号+物理页的偏移量。

###### 5.3.1. 单级页表
所谓单级，即整个页表只有1级，简单粗暴。和前面二级页表的介绍类似，但我们可以反过来分析。
已知，1张物理页的大小是4K，对于32位系统，最大可支持内存为4G，故系统中一共1048576张物理页。若在内存中单独取出一张页面用于构建页表，页表的每一项表示1张物理页的起始地址。已知1个地址需要使用4个字节的整型变量表示，故1张页表最大可表示4K / 4 = 1024张物理页，那么要想表示1048576张物理页，需要构建1024张页表，每张页表相当于1个PTE数组，数组大小为1024，数组的每个成员即物理页的起始地址。
1张页面内的内存地址必然是连续的，作为4字节对齐的PTE数组地址必然是连续的。
那如何通过虚拟地址找到单级页表，从而找到物理地址呢？

- a） 假设有一个变量虚拟地址为0x12345678，要找到它对应的物理页，需要先知道它对应于哪个页表（页表序号0 ~ 1023 ）；
- b） 一张页表可表示4M大小的物理页，页号 = 0x12345678 / 4M = 0x12345678 >> 22 = 0x48，即位于第72张页表（其实因为每4M为一组物理页表，相当于0x12345678按4M字节对齐，页号 = 高10bit ===> 0x48 = 72。在下面的二级页表中将再次应用此方法）；又或者，如果将所有页表的PTE视为整体，一个PTE表示4K大小的物理页，则0x12345678对应PTE序号为：0x12345678 >> 12 = 0x12345，即第74565个PTE；
- c）页表的索引称为页表内偏移，即index = 74565；由于进程使用虚拟地址，页表自然也是虚拟地址，那么：PTE的虚拟地址 = 第0个页表的起始虚拟地址 + index * sizeof(PTE)。前提是，所有的PTE地址应是连续的。

系统中每个进程对应一个task_struct结构体, 结构体内有一个mm成员, 表示当前进程的虚拟内存地址空间：
```c
struct mm_struct {
    /* 虚拟地址空间各段内存构成链表, 如: 栈, 文件映射区, 堆, bss段等 */
    struct vm_area_struct *mmap;
    struct rb_root mm_rb;
    /* per-thread vmacache */
    u32 vmacache_seqnum;

    /* base of mmap area */
    unsigned long mmap_base;
    /* base of mmap area in bottom-up allocations */
    unsigned long mmap_legacy_base;
    /* size of task vm space */
    unsigned long task_size;
    /* highest vma end address */
    unsigned long highest_vm_end;
    /* 虚拟页表的起始地址: 即第0个页表的起始虚拟地址 */
    pgd_t * pgd;
    /* How many users with user space? */
    atomic_t mm_users;
    /* How many references to "struct mm_struct" (users count as 1) */
    atomic_t mm_count;
    /* PTE page table pages */
    atomic_long_t nr_ptes;

    /* number of VMAs */
    int map_count;
    ...

    /* Total pages mapped */
    unsigned long total_vm;
    /* Pages that have PG_mlocked set */
    unsigned long locked_vm;
    /* Refcount permanently increased */
    unsigned long pinned_vm;
    /* Shared pages (files) */
    unsigned long shared_vm;
    /* VM_EXEC & ~VM_WRITE */
    unsigned long exec_vm;
    /* VM_GROWSUP/DOWN */
    unsigned long stack_vm;
    unsigned long def_flags;
    unsigned long start_code, end_code, start_data, end_data;
    unsigned long start_brk, brk, start_stack;
    unsigned long arg_start, arg_end, env_start, env_end;
    ...

    /* Architecture-specific MM context */
    mm_context_t context;
    ...

    /* store ref to file /proc/<pid>/exe symlink points to */
    struct file __rcu *exe_file;
    ...
};
```

根据前面的术语，pgd表示页全局目录，即顶层页表；pgd成员保存第0个页表的起始地址。故：根据虚拟地址，得到页表内偏移index，即PTE数组的索引下标； sizeof(PTE) = 4K，故所找到的PTE虚拟地址pte_addr = mm->pgd + index * 4 * 1024；取出PTE中指向的物理页起始地址：phy_base = *pte_addr；则变量对应的物理地址： phy_addr = phy_base + offset = phy_base + (virt_addr & (0x00000fff))。
每个进程的虚拟地址空间是独立的，页表存储于内存中，则每个进程的页表也是独立的。当一个进程创建后，要想访问物理内存，便需一次性建立1024张页表，总大小=4M；当系统中存在较多进程时，光是页表的大小便占用较大份额，属于是对内存的浪费。为解决这个问题，引入了二级页表。

###### 5.3.2. 二级页表
其实前面已经描述过二级页表，它更多是在单级页表的基础上再增加一张页面，作为一级页表，用来保存所有二级页表的页面起始地址。已知共有1024张二级页表，则只需一张一级页表，即可记录所有二级页表。
一级页表的存在将使得二级页表变得灵活，二级页表不再变成必须创建，而是根据运行情况动态生成，当二级页表不存在时，一级页表对应项（PDE）可直接留空，在访问虚拟地址时，若在一级页表找不到对应的二级页表，将触发缺页异常，系统这时才去构建该二级页面，将物理地址映射为虚拟地址。相比于单级页表，好处是不再需要一次性构建1024张，系统的内存得以节省。

同样引入一个例子：
- a）假设有一个变量虚拟地址为0x12345678，要找到它对应的物理页，需要先从一级页表（PGD）中找到对应的PDE；
- b）根据之前查找单级页表的方法，一级页表按地址的高10bit来排序， 即索引index = 0 ~ （2 ^ 10 - 1），即一共1024个index，刚好对应1024个PDE；根据0x12345678的高10bit ===> 0x48， 即一级页表中的第72个PDE；
- c）取出PDE地址中的值，得到二级页表的页地址，即PTT；
- d）取中间的10bit作为二级页表的index，即一共1024个PTE索引；根据0x12345678的中间10bit ===> 0x345，即该二级页表中的第837个PTE；
- e）取出PTE地址中的值，得到物理页的地址，以及权限位；
- f）这样子虽然得到了物理页起始地址，但一页有4K，0x12345678肯定只对应这4K物理页面中的某一个物理地址。取出它剩余的低12bit ===> 0x678，即相对于该物理页起始地址的偏移：

```
phy_addr = phy_base + 0x678 = phy_base + (virt_addr & (0x00000fff))。
```

总结，32位地址拆分成3个部分：
```
part1: bit[31:22], 10bits, 作为一级页表的目录, 表示第几个PDE. 若为0, 表示第0个PDE; 若为0x3ff, 表示第1024个PDE;
part2: bit[21:12], 10bits, 作为二级页表的目录, 表示第几个PTE. 若为0, 表示第0个PTE; 若为0x3ff, 表示第1024个PTE;
part3: bit[11.0], 12bits, 作为物理地址的索引, 即在当前物理页中的偏移量. 若为0, 则物理地址 = 物理页起始位置; 若为0xfff, 则物理地址 = 物理页起始地址 + (4K - 1).
```

不管是单级页表还是二级页表，最终phy_addr的算法都是一样的：
```
phy_addr = phy_base + offset = *pte_addr + (virt_addr & (0x00000fff));
```
二者的区别在于，求解pte_addr的过程不同。

对于二级页表而言，PTE可以指向物理页，也可以没有物理页（此时如果有数据访问，将产生缺页异常，为其建立页表项）。一个PTE，只能指向一个物理页；不同的PTE，可以指向相同的物理页。

我们知道，程序有局部性原理： 
当程序中的某一条指令被执行时，不久之后该指令可能会再次被执行；如果某块数据被访问，不久之后该数据可能会再次被访问；而且，其附近（相邻地址）的指令或数据也可能在不久后被访问。事实上，一个进程大概率用不到整个4GB的物理内存，它可能只在某个物理页附近活动，如果像单级页表一样，进程一运行，就创建1024个页表，将会给系统带来不必要的负担。二级页表允许动态增删，进程创建后，可以只存在一个一级页表，也就是目录项（PGD），当需要访问虚拟地址时，由于PDE为空，产生缺页中断，为该虚拟地址建立二级页表，相当于二级页表只有在用到时才建立，大大缩减了内存的占用。缺页异常时，也可以将进程中不常用的页表交换出去，即类似一种回收机制，防止二级页表数量逐渐增多。

##### 5.4. 内存管理单元（mmu）
CPU通过MMU（内存管理单元）来查找页表，MMU是CPU的硬件资源，对于单CPU，有一个MMU；多于多核CPU，每个核都有一个对应的MMU模块。MMU由两部分组成，一个是TLB，用于缓存虚拟地址和物理地址的转化结果；一个是TWU，用于遍历页表项。
MMU工作流程：
```
CPU访问虚拟地址a, 请求读取a的数据;
    ---> 先查找TLB, 若找到a对应的物理地址b, 即页命中; 根据地址b从cache中获取数据, 若成功, 则cache命中; 若miss, 需要访问内存, 从内存加载数据到cache, 再传递给CPU
    ---> TLB未找到a对应的物理地址, 启动TWU, 遍历页表项, 根据地址a取得二级页表的PDE, 根据PDE获得一级页表的PTE. 
        ---> 若PDE或PTE为NULL, 则miss, 产生缺页异常; 
        ---> 若找到页表项PTE, 则得到a对应的物理地址b, 即页命中, 从cache或内存返回地址b上的数据;
            ---> 若缺页异常, 触发相应的缺页异常处理函数, 为虚拟地址a建立页表, 与物理地址b构建映射关系; 数据从flash搬运到内存, 内存又搬运到cache, 最终被CPU获取
```

页表存储在内存中，故TWU遍历时，将经过：MMU ---> RAM ---> MMU ---> Cache/RAM ---> CPU，即要先从内存获取PTE，返回给MMU，再将PTE指向的物理地址传递给Cache或内存。
页表由软件构建，遍历由硬件完成，CPU不需要承担遍历页表带来的效率影响。

#### 6. 同步与互斥
##### 6.1. 临界资源
一般我们在裸核时可以只写一个main函数：
```c
 1  #include <stdbool.h>
 2  #include <stdint.h>
 3  #include <stdlib.h>
 4  
 5  #define GPIO_OUTPUT_HIGH        1
 6  #define GPIO_OUTPUT_LOW         0
 7  
 8  enum {
 9      Gpio_Number_0 = 0,
10      Gpio_Number_1,
11  };
12  
13  static unsigned int led_ctrl = 0;
14  static unsigned int val = 0;
15  static bool status = 0;
16  
17  extern void GpioPin_Toggle(unsigned int iGpioNumber);
18  extern void GpioPin_Output(unsigned int iGpioNumber, bool bGpioLevel);
19  extern void Log_Output(char *fmt, ...);
20  
21  void main(void)
22  {
23      unsigned int cnt = 0;
24  
25      /* 初始化为灯灭 */
26      GpioPin_Output(Gpio_Number_0, GPIO_OUTPUT_LOW);
27  
28      for (;;) {
29          if (!led_ctrl) {
30              if ((cnt++) > 1000) {
31                  cnt = 0;
32  
33                  /* 当灯亮时, status异或结果为1; 否则异或结果为0 */
34                  status ^= 1;
35                  GpioPin_Toggle(Gpio_Number_0);
36  
37                  /* 输出到端口: 当前LED已经翻转了多少次 */
38                  val++;
39                  Log_Output("led has changed %d times\n", val);
40              }
41          }
42          else {
43              cnt = 0;
44  
45              switch (led_ctrl) {
46                  case 1:
47                      GpioPin_Output(Gpio_Number_0, GPIO_OUTPUT_LOW);
48                      break;
49  
50                  case 2:
51                      GpioPin_Output(Gpio_Number_0, GPIO_OUTPUT_HIGH);
52                      break;
53  
54                  default:
55                      break;
56              }
57          }
58      }
59  }
```

这是一个简单的点灯程序，芯片上电到进入main函数后，每隔1000次循环翻转一次灯的状态，这里val是一个全局静态变量，目前仅记录led_ctrl为0时的翻转次数，每翻转一次自动加1；除此之外没有别的途径可以改变val的值，val独属于main函数，没有别人和它竞争。当然，变量led_ctrl的值目前只能是0，也不会执行switch中的代码。
现在我们加入一个外部中断程序，我们希望，当采集到外部按键后，灯的状态由按键决定。
```c
61  typedef int irq_return_t;
62  extern void GlobalIrq_ClearStatus_Flags(void *entry);
63  
64  /* 上升沿中断 */
65  irq_return_t extern_key_isr(void *args)
66  {
67      /* 每按一次, led_ctrl + 1, 在0, 1, 2之间循环往复 */
68      if ((led_ctrl++) > 2)
69          led_ctrl = 0;
70  
71      /* 当led不再以1000次循环翻转时, 由中断来输出翻转次数 */
72      if (led_ctrl) {
73          /* 灯已经是对应状态, 本次按键仅保持当前状态, 不会发生翻转 */
74          if (((1 == led_ctrl) && (!status)) || 
75              ((2 == led_ctrl) && (status)))
76              goto out;
77  
78          /* 输出到端口: 当前LED已经翻转了多少次 */
79          val++;
80          Log_Output("led has changed %d times\n", val);
81      }
82      
83  
84  out:
85      /* 清除中断状态位 */
86      GlobalIrq_ClearStatus_Flags(args);
87  
88      return 0;
89  }
```

这样一来，led_ctrl的值就由中断来控制，当led_ctrl为0时，灯会一闪一灭；当led_ctrl为1时，灯会直接熄灭；当led_ctrl为2时，灯会保持常亮。
由于当led_ctrl不为0时，灯不再循环翻转，val的计数将无法在main函数for循环中递增，但实际上灯可能是会随着按键翻转的，所以在中断程序中也增加了val的计数和日志打印。值得一提的是，如果灯目前的状态status已经处于熄灭状态，在此刻按键触发使led_ctrl为1，灯将保持熄灭状态，也就是不存在翻转的过程；同理，当灯本身已处于亮的status，此刻按键触发使led_ctrl为2，灯依然是处于亮态，也不存在翻转过程，此时val不需要递增计数。
目前看来都很良好，但你要知道，中断触发的时机是不确定的，它可能在main函数的第23行触发，也可能在第47行触发。假设它在第31行触发，并假设status正为1，val为10，目前的操作是要将灯熄灭，但还未来得及更新status为0。此时中断来到，跳转到第68行，led_ctrl加1，第74行判断失败，val成功加1，并打印：led has changed 11 times；中断程序执行结束后，回到main函数第34行，status才变为0，到78行val再次加1并打印。现在灯的状态已经处于熄灭，当第39行执行结束后，回到第29行，此时led_ctrl已不为0，故而跳转到第47行，此处操作也是熄灯，故灯状态保持为灭，并未有再次翻转过程。
灯在此过程中仅是由亮变灭，翻转只有一次，而val却递增了两次，最终计数便不对了。实际上，变量status和val同时在main和中断中出现，存在对变量访问的先后顺序和竞争关系，通俗地说，在第31行到第39行执行的时候，中断应被禁止。
根据以上例子，总结几个概念：
main在执行的时候，中断随时可能触发，即使中断程序执行的时候main函数在待机，但程序的执行往往是快速的，一瞬间内仿佛main和中断同时在进行，故宏观上，main和中断是“并发”关系；二者并发时，全局变量status和val可能会因两个程序“同时”读写而构成竞争关系，这样的变量（数据段）就称为临界资源，相关的代码段就称为临界区。竞争发生时，一方对临界资源的读写会影响到另一方，导致对方运行结果偏离预期。

将上述代码稍作修改，作为一个OS的两个线程：
```c
 1  #define _GNU_SOURCE
 2  #define __USE_GNU
 3  
 4  #include <stdbool.h>
 5  #include <stdint.h>
 6  #include <stdlib.h>
 7  #include <pthread.h>
 8  #include <unistd.h>
 9  #include <string.h>
10  #include <stdio.h>
11  #include <sched.h>
12  #include <sys/time.h>
13  
14  /* 数值越小, 优先级越低 */
15  #define LED_LOOP_TSK_PRIO       98
16  #define LED_SWITCH_TSK_PRIO     99
17  
18  /* 当前机器最大支持6核12线程, 核心为0 ~ 11 */
19  #define PROCESS_MAX_CPUID       11
20  
21  /* IO电平 */
22  #define GPIO_OUTPUT_HIGH        1
23  #define GPIO_OUTPUT_LOW         0
24  
25  enum {
26      /* led */
27      Gpio_Number_0 = 0,
28  
29      /* key */
30      Gpio_Number_1,
31  };
32  
33  static unsigned int led_ctrl = 0;
34  
35  extern void GpioPin_Toggle(unsigned int iGpioNumber);
36  extern bool GpioPin_GetInput(unsigned int iGpioNumber);
37  extern void GpioPin_Output(unsigned int iGpioNumber, bool bGpioLevel);
38  extern void Log_Output(char *fmt, ...);
39  
40  void led_status_change(unsigned int target)
41  {
42      switch (target) {
43          case 0:
44              GpioPin_Toggle(Gpio_Number_0);
45              break;  
46  
47          case 1:
48              GpioPin_Output(Gpio_Number_0, GPIO_OUTPUT_LOW);
49              break;
50  
51          case 2:
52              GpioPin_Output(Gpio_Number_0, GPIO_OUTPUT_HIGH);
53              break;
54  
55          default:
56              break;
57      }
58  }
59  
60  void *led_loop_entry(void *args)
61  {
62      cpu_set_t *cpuset = (cpu_set_t *)args;
63      unsigned int cnt = 0;
64  
65      /* 本线程仅单核运行 */
66      if (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), cpuset) < 0)
67          Log_Output("%s: fix thread running core failed\n", __FUNCTION__);
68  
69      for (;;) {
70          if (!led_ctrl) {
71              /* 灯亮灭翻转 */
72              led_status_change(0);
73          }
74  
75          sleep(1);
76      }
77  
78      return args;
79  }
80  
81  void *led_switch_entry(void *args)
82  {
83      cpu_set_t *cpuset = (cpu_set_t *)args;
84      bool key1 = 0;
85  
86      /* 本线程仅单核运行 */
87      if (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), cpuset) < 0)
88          Log_Output("%s: fix thread running core failed\n", __FUNCTION__);
89  
90      for (;;) {
91          /* 检查是否有按键 */
92          if (!GpioPin_GetInput(Gpio_Number_1)) {
93              key1 = 0;
94              goto end;
95          }
96  
97          /* 仅取上升沿 */
98          if (key1)
99              goto end;
100  
101          key1 = 1;
102  
103          /* 每按一次, led_ctrl + 1, 在0, 1, 2之间循环往复 */
104          if ((led_ctrl++) > 2)
105              led_ctrl = 0;
106  
107          /* 按键按下时, 强制保持亮或灭 */
108          if (led_ctrl)
109              led_status_change(led_ctrl);
110  
111  end:
112          usleep(100 * 1000);
113      }
114  
115      return args;
116  }
117  
118  int main(unsigned int argc, char **argv)
119  {
120      pthread_t tid1, tid2;
121      pthread_attr_t pattr1, pattr2;
122      struct sched_param param;
123      cpu_set_t cpuset;
124      int core;
125      pid_t pid = getpid();
126  
127      /* 获取CPUID */
128      core = (argc > 1) ? atoi(argv[1]) : PROCESS_MAX_CPUID;
129      if (core > PROCESS_MAX_CPUID)
130          return -1;
131  
132  #ifdef __USE_GNU
133      CPU_ZERO(&cpuset);
134      CPU_SET(core, &cpuset);
135  #else
136      memset(&cpuset, 0, sizeof(cpu_set_t));
137      cpuset.__bits[core / __NCPUBITS] |= (1 << (core % __NCPUBITS));
138  #endif
139  
140      /* 设置CPU亲和力, 将本进程限制在指定核心(core), 单核运行 */
141      if (sched_setaffinity(pid, sizeof(cpu_set_t), &cpuset) < 0)
142          Log_Output("fix current process running core failed\n");
143  
144      /* 初始化attr */
145      pthread_attr_init(&pattr1);
146      pthread_attr_init(&pattr2);
147  
148      /* 设置线程栈大小: 2KB */
149      pthread_attr_setstacksize(&pattr1, 2 * 1024);
150      pthread_attr_setstacksize(&pattr2, 2 * 1024);
151  
152      /* 
153       * 设置线程分离/结合状态: 线程默认为结合状态
154       * 分离状态： PTHREAD_CREATE_DETACHED, 本线程结束后即释放资源
155       * 结合状态： PTHREAD_CREATE_JOINABLE, 本线程结束后由其他线程回收资源
156       */
157      pthread_attr_setdetachstate(&pattr1, PTHREAD_CREATE_JOINABLE);
158      pthread_attr_setdetachstate(&pattr2, PTHREAD_CREATE_JOINABLE);
159  
160      /* 若定义了优先级调度策略 */
161  #ifdef _POSIX_THREAD_PRIORITY_SCHEDULING
162      /* 
163       * 是否继承父进程调度
164       * 继承：  PTHREAD_INHERIT_SCHED
165       * 不继承：PTHREAD_EXPLICIT_SCHED
166       *
167       * 注: 若传入PTHREAD_EXPLICIT_SCHED, 程序需以超级用户(root、sudo)权限运行
168       */
169      pthread_attr_setinheritsched(&pattr1, PTHREAD_EXPLICIT_SCHED);
170      pthread_attr_setinheritsched(&pattr2, PTHREAD_EXPLICIT_SCHED);
171  
172      /* 设置调度策略
173       * SCHED_FIFO  ： 先进先出，抢占式调度
174       * SCHED_RR    ： 轮询式调度，同优先级下时间片管理
175       * SCHED_OTHER ： 其他普通调度策略，非实时
176       */
177      pthread_attr_setschedpolicy(&pattr1, SCHED_FIFO);
178      pthread_attr_setschedpolicy(&pattr2, SCHED_FIFO);
179  
180      /* 修改线程1优先级 */
181      pthread_attr_getschedparam(&pattr1, &param);
182      param.sched_priority = LED_LOOP_TSK_PRIO;
183      pthread_attr_setschedparam(&pattr1, &param);
184  
185      /* 修改线程2优先级 */
186      pthread_attr_getschedparam(&pattr2, &param);
187      param.sched_priority = LED_SWITCH_TSK_PRIO;
188      pthread_attr_setschedparam(&pattr2, &param);    
189  #endif
190  
191      /* 初始化为灯灭 */
192      led_status_change(1);
193  
194      /* 创建线程: 优先级抢占调度, 单核运行 */
195      pthread_create(&tid1, &pattr1, led_loop_entry, &cpuset);
196      pthread_create(&tid2, &pattr2, led_switch_entry, &cpuset);
197  
198      /* 输出线程ID */
199      Log_Output("%s: %d, pid: %d, tid1: %ld, tid2: %ld\n", 
200                  __FUNCTION__, __LINE__, pid, tid1, tid2);
201  
202      /* 阻塞, 等待线程1释放 */
203      pthread_join(tid1, NULL);
204      pthread_attr_destroy(&pattr1);
205  
206      /* 阻塞, 等待线程2释放 */
207      pthread_join(tid2, NULL);
208      pthread_attr_destroy(&pattr2);
209  
210      for (;;) {
211          
212      }
213  
214      return 0;
215  }
```

假定两个线程都运行在同一个核，且仅单核运行，则两个线程同一时刻只能运行一个。设置线程2（led_switch_entry）优先级高于线程1（led_loop_entry），允许高优先级线程抢占低优先级。此时线程1就类似于main函数，线程2类似于中断服务程序，同样当线程1判断led_ctrl成功后（第70行），接下来应要令灯翻转，但此时如线程2已就绪，抢占CPU运行，当按键存在时，将设置为灯状态保持；之后线程2睡眠，CPU还给线程1，接着执行第70行以后的内容，并令灯翻转。这样之前的按键效果（灯状态保持）将无法实现。函数led_status_change就是一个临界区，线程1和线程2构成了并发与竞争的关系。
总结并发的原因：
- （a）多线程并发访问；
- （b）抢占式并发访问；
- （c）中断
- （d）SMP，多核对称处理，即当上述两个线程允许多核运行，多核多进程并发访问。

竞争：并发的执行单元对共享资源（硬件资源和软件上的全局变量）的访问而导致的竞争状态。

##### 6.2. 原子变量
临界区是指多个并发单元“同时访问”引发竞争的共享资源。一般来说，当一个执行过程被突然打断，由另一个执行过程接手，并访问了同一个代码段或全局变量时，便导致了所谓的“临界”，临界区资源会在各个并发单元切换的过程中被反复修改，并最终影响计算和判断。如果将一个完整的执行过程钉死，让它无法被打断，这样被称为临界区的代码就会被该执行过程完整执行，之后才允许另一个执行过程接手；这样临界资源便不需要竞争，而是变成了顺序执行。没有了插队现象，资源便能合理调用。这样一个不可分割的执行过程，便称其为“原子”。所谓原子，即无法再进行拆分之意。
对于一个main函数，当不存在中断时，main函数内的各段指令也是按顺序执行，不存在竞争关系；哪怕是全局变量，也在按照预期顺序进行访问。但只有一个main函数并不能满足实际需求，无法应对实时性较高的多任务场景，故使用“乱序”执行在大多数情况下是必然的。为兼容两者，就需要开发者针对可能导致临界的代码或变量增加互斥处理，这样整体是实时多任务运行，关键处又夹杂单一、互斥的访问机制。
回到本节的主角，所谓原子变量，其实不可被拆分的变量。按理我们一个变量，在C里面做计算可以这样写：
```c
int main(unsigned int argc, char **argv)
{
    unsigned int val = 0;
    
    val += 10;

    return 0;
}
```

显然只需要一句代码，就可以完成val += 10，但如果将它反汇编，其对应的汇编代码就是：
```nasm
@ val为局部变量, 存于栈中, 栈地址用r7存储, 偏移12个字节处即val的位置
@ 读取val到r3
ldr  r3, [r7, #12]

@ r3 + 10
adds r3, #10

@ 存回栈中, 更新val的值
str  r3, [r7, #12]
```

可见需要三句汇编指令才能完成val的加法，即加法也是可拆分的；结合上述，如果在ldr指令执行之后，代码突然被另一个线程打断，而另一个线程也同时对val进行了运算，那当它返回到原位置时，因为val已经被读到了寄存器r3，val虽然更新了，但r3却没有更新，还是在用旧值0去加10，等到str命令执行之后，val的值就会变成“0 + 10”，那刚刚另一个线程所做的运算结果就会被覆盖，整个运行效果就偏离预期了。
比如有如下两个线程，线程2优先级高于线程1，且支持抢占：
```c
unsigned int val = 0;

void *thread1_entry(void *args)
{
    for (;;) {
        val++;
        usleep(500 * 1000);
    }

    return args;
}

void *thread2_entry(void *args)
{
    for (;;) {
        val += 10;
        usleep(200 * 1000);
    }

    return args;
}
```

假如产生了如下调度关系（假设线程1用r7来保存栈起始地址，线程2用r8来保存栈起始地址，两个线程栈各自独立，即线程1的栈起始地址≠线程2的栈起始地址）：
```
    线程1                     线程2
    val++:                  val += 10:

汇编:
-----------------------------------------------------------------
1 | ldr r3, [r7, #12]       还未轮到线程2执行, 等待
2 | 被线程2打断              ldr r4, [r8, #12]
3 | adds r3, #1             adds r4, #10
4 | str r3, [r7, #12]       str r4, [r8, #12]
```

可见，虽然线程2抢先将val更新为10，但回到线程1执行后，val却被更新成了1。这里的val就是一个可拆分的变量，在两个线程调度的时候成为了临界资源，不符合本节“原子变量”的定义。
Linux内核提供了原子变量的定义方法及相关API，使用这些API时，变量的操作无法被拆分，即不能被打断；比如要对val进行加法计算，就必须要等当前加法完全结束后，才能允许另一个线程对val进行修改。
原子变量使用结构体atomic表示：
```c
typedef struct
{
    int counter;
} atomic_t;
```

相关API如下（include/asm-generic/atomic.h）：
```c
/* 定义atomic实例时用于初始化值, 如: atomic_t v = ATOMIC_INIT(10) */
#define ATOMIC_INIT(i)                              { (i) }
/* 读取变量值 */
#define atomic_read(v)                              ACCESS_ONCE((v)->counter)
/* 设置变量值 */
#define atomic_set(v, i)                            (((v)->counter) = (i))

/* return (v->counter += i) */
static inline int atomic_add_return(int i, atomic_t *v)
/* return (v->counter -= i) */
static inline int atomic_sub_return(int i, atomic_t *v)
/* return v->counter++ */
static inline int atomic_inc_return(atomic_t *v)
/* return v->counter-- */
static inline int atomic_dec_return(atomic_t *v)
/* 计算后更新v->counter, 无返回值 */
static inline void atomic_add(int i, atomic_t *v)
static inline void atomic_sub(int i, atomic_t *v)
static inline void atomic_inc(atomic_t *v)
static inline void atomic_dec(atomic_t *v)

/* v->counter - i, 结果为0返回1, 否则返回0 */
atomic_sub_and_test(i, v)
/* v->counter - 1, 结果为0返回1, 否则返回0 */
atomic_dec_and_test(v)
/* v->counter + 1, 结果为0返回1, 否则返回0 */
atomic_inc_and_test(v)
/* v->counter + i, 结果为负返回1, 否则返回0 */
atomic_add_negative(i, v)
```

之前的两个线程就可以改成：
```c
atomic_t val = ATOMIC_INIT(0);

void *thread1_entry(void *args)
{
    for (;;) {
        atomic_inc(&val);
        usleep(500 * 1000);
    }

    return args;
}

void *thread2_entry(void *args)
{
    for (;;) {
        atomic_add(10, &val);
        usleep(200 * 1000);
    }

    return args;
}
```

##### 6.3. 自旋锁
如果不想用原子变量呢？是不是也可以加一层限制，当变量val正在操作的时候，其他的线程不能去操作它，让它先等一等，直到val操作完成后，其他的线程才能处理？
自然是可以的，我们可以通过加锁来实现。细心的你可能会发现，前面虽然介绍了原子变量，却没有介绍原子代码，当临界资源是一个函数，或者一个代码块的时候，就没有办法利用原子变量了。于是锁的用途便来了。
本节所述的自旋锁，是一种等待锁，当线程未获得锁时，将原地等待，直到取锁成功。类似于以下一段代码：
```c
unsigned int lock = 0;

void *thread1_entry(void *args)
{
    for (;;) {
        /* 等待, 直到变量lock为0 */
        while (lock);

        /* 开锁成功, 置已上锁标志 */
        lock++;
        /* 执行代码 (临界区) */
        ...
        /* 代码执行完毕, 释放锁, 以便其他线程使用锁 */
        lock--;
    }
}
```

变量lock可能会在其他线程中被自增，此时线程1就会在while (lock)这里死循环，后面的代码将无法执行；线程1也无法主动调度出去；直到被其他高优先级线程抢占，或自身时间片耗尽，被动让出CPU，回到之前的线程，释放lock（自减）；或SMP模式下其他核运行了之前的线程，释放lock，只有lock的值减为0时，表示再无其他线程引用锁，线程1方能继续往下执行。
内核中提供了自旋锁的结构定义（include/linux/spinlock.h）：
```c
typedef struct spinlock {
    union {
        struct raw_spinlock rlock;
    };
} spinlock_t;

typedef struct raw_spinlock {
    arch_spinlock_t raw_lock;
} raw_spinlock_t;

typedef struct {
    union {
        u32 slock;
        struct __raw_tickets {
#ifdef __ARMEB__
            u16 next;
            u16 owner;
#else
            u16 owner;
            u16 next;
#endif
        } tickets;
    };
} arch_spinlock_t;
```

可见spinlock_t真正的核心就是arch_spinlock_t::slock成员。一般搭配如下API，可间接操作spinlock_t结构体中的值：
```c
/* 初始化自旋锁 (赋初值) */
#define spin_lock_init(_lock)

/* 上锁 */
static inline void spin_lock(spinlock_t *lock)
/* 中断下半部使用 */
static inline void spin_lock_bh(spinlock_t *lock)       
/* 非阻塞 */
static inline int spin_trylock(spinlock_t *lock)        
/* 加锁成功后顺便关中断 */
static inline void spin_lock_irq(spinlock_t *lock)      
/* 加锁成功后顺便关中断, 并保存当前中断状态 */
#define spin_lock_irqsave(lock, flags)           
/* 检测是否已加锁, 1: locked; 0: unlocked */
static inline int spin_is_locked(spinlock_t *lock)   
/* 检测是否已加锁, 如未加锁, 加锁后关中断 */
static inline int spin_trylock_irq(spinlock_t *lock)
/* 检测是否已加锁, 如未加锁, 加锁后关中断, 并保存当前中断状态 */
#define spin_trylock_irqsave(lock, flags)   
 
/* 解锁 */
static inline void spin_unlock(spinlock_t *lock)
/* 中断下半部使用 */
static inline void spin_unlock_bh(spinlock_t *lock)
/* 释放锁, 并开中断 (有风险, 可能会误打开不应打开的中断) */
static inline void spin_unlock_irq(spinlock_t *lock)
/* 释放锁, 并恢复上一次中断状态 */
static inline void spin_unlock_irqrestore(spinlock_t *lock, unsigned long flags)
static inline int spin_trylock_bh(spinlock_t *lock)
```

之前的线程就可以改成：
```c
spinlock_t lock;

void *thread1_entry(void *args)
{
    spin_lock_init(&lock);

    for (;;) {
        /* 等待, 直到可以获得锁 */
        spin_lock(&lock);

        /* 开锁成功, 执行代码 (临界区) */
        ...
        /* 代码执行完毕, 释放锁, 以便其他线程使用锁 */
        spin_unlock(&lock);
    }
}
```

虽然自旋锁确实保证了线程1不会贸然访问临界区，但它的代价是线程1原地空耗，一整个核都在等待线程1释放资源，当线程的时间片较大时，等待的时间也较大，无疑是浪费资源。
不过，前面的代码只能作为一个例子，实际上自旋锁并不能很好地用在进程/线程中，因为它加锁时会禁止进程抢占，导致加锁期间无法调度进程。自旋锁一般用于线程/进程与中断之间、SMP多核协作之间，因为进程虽然禁止了调度，但中断却是允许的，中断发生时也可能会访问临界资源，此时就可以用自旋锁来进行保护。不过，对于单核处理器来说，下面这段代码是致命的：
```c
spinlock_t lock;
int val = 0;

void template_main(void)
{
    spin_lock_init(&lock);

    for (;;) {
        spin_lock(&lock);
        val++;
        spin_unlock(&lock);

        ...
    }
}

irq_return_t template_isr(int irq, void *args)
{
    spin_lock(&lock);
    val--;
    spin_unlock(&lock);

    ...

    return IRQ_NONE;
}
```

如果在template_main执行val++的时候中断，此时自旋锁lock还没有被释放，template_isr中断函数又对lock请求了锁，此时就会陷入等待；要知道，Linux内核禁止中断嵌套，中断不能被其他中断抢占，更不要说进程抢占中断（更何况自旋锁已经禁止了进程抢占），故template_isr将永远陷在spin_lock(&lock)这段代码里面，系统陷入死机。这种情况就是所谓的“死锁”。
在SMP多核模式下，其他核也能同时执行template_main，可以释放掉锁，帮助已经死锁的CPU走出困境。但纵使如此，开发者仍应注意自旋锁的使用场合，或改用自旋锁的其他API，比如在加锁的时候同时关中断：
```c
for (;;) {
    spin_lock_irq(&lock);
    val++;
    spin_unlock_irq(&lock);

    ...
}
```

这段代码虽然防止了中断死锁，但却又引发了别的问题。假如在加锁之前，中断本身就是关闭的，那在执行spin_unlock_irq的时候，不但释放了锁，也不管不顾地打开了中断，如此便与之前的中断状态严重不符，可能还会影响整体运行。比如原本不执行的中断程序，突然就执行了。
换成另一套API就可以解决这个问题：
```c
for (;;) {
    spin_lock_irqsave(&lock);
    val++;
    spin_unlock_irqrestore(&lock);

    ...
}
```

在加锁的时候先保存当前的中断状态，然后不管之前中断是开还是关，本次统一关闭中断；解锁的时候不是直接开中断，而是恢复之前保存的中断信息，如之前中断是关闭状态，恢复后还是关闭状态，反之亦然。不过这两个函数也不是完美的，毕竟保存和恢复中断信息，也是一个耗时费力的工作，只能说物无尽美，根据具体场合取舍便是。
综上，自旋锁本质是一种等待锁，开发者在使用自旋锁时，除非已确定非自旋锁不可，否则应先衡量加锁的时长，如大部分情况下锁被占用比较久时，应改用其他非阻塞的锁；或希望加锁时不影响进程调度和中断触发，也应改用其他锁。自旋锁常见于多核SMP的加锁限制，任何情况下，只允许一个CPU访问临界区，申请锁失败时，原地等待，直到另一个CPU解锁。

##### 6.4. 信号量
信号量本身也是一种锁，前面的自旋锁，其实就是一个只有一把钥匙的锁，只要有一个人拿走了钥匙，其他人就别想开锁了。信号量是一个有多把钥匙的锁，允许多个人拿有钥匙，他们都可以访问锁。用户甲开锁后进了房间，然后房间自动锁上；用户乙随后也开锁进了房间，还有用户丙、用户丁……，钥匙都用完后，才是真正的上锁，其他用户便不能再开锁了，只能等里面的人出来，把他的钥匙交给你。
信号量不是一种阻塞锁，当用户不能开锁时，他可以先去吃饭，先去看电影，不需要像在银行取钱一样排队。这样信号量与自旋锁就有了两点不同：
自旋锁获取不到锁时会原地等待，信号量获取不到锁时会切换进程，让其他进程先执行；
自旋锁只能允许一个进程持有锁，信号量允许多个进程持有锁，只有信号量都分配完时才会加锁成功。
信号量的结构定义如下（include/linux/semaphore.h）：
```c
struct semaphore {
    raw_spinlock_t      lock;
    unsigned int        count;
    struct list_head    wait_list;
};
```

成员count用于记录信号量的数量，表示锁的“钥匙数”。常用以下API：
```c
#define __SEMAPHORE_INITIALIZER(name, n)                \
{                                    \
    .lock       = __RAW_SPIN_LOCK_UNLOCKED((name).lock),    \
    .count      = n,                        \
    .wait_list  = LIST_HEAD_INIT((name).wait_list),        \
}

/* 定义信号量, 并初始化count = 1 */
#define DEFINE_SEMAPHORE(name)    \
    struct semaphore name = __SEMAPHORE_INITIALIZER(name, 1)
    
/* 初始化 */
static inline void sema_init(struct semaphore *sem, int val)

/* count减计数, 可知用于请求信号量; down函数会导致休眠, 且不能被其他信号打断 */
void down(struct semaphore *sem)

/* count增计数, 可知用于释放信号量 */
/* up函数不会导致休眠, 即使之前未调用down也没关系, 随便使用 */
void up(struct semaphore *sem)

/* 功能同down, 但休眠后可以被信号打断 */
int __must_check down_interruptible(struct semaphore *sem)

/* 尝试获取信号量, 成功返回0, 失败返回其他值; 由于是尝试获取, 故不会休眠 */
int __must_check down_trylock(struct semaphore *sem)
```

关于信号量不阻塞的原理，且看下一章“互斥锁”。

##### 6.5. 互斥锁
互斥锁其实也是一种信号量，但它只有一把钥匙。互斥锁/信号量本质是利用进程调度实现的，当一个进程无法获得锁时，直接调度另一个就绪的进程运行，自己则退出运行状态，直到下一次恢复运行时，继续判断锁的状态，循环往复，直到锁可用时，才往下执行。故，互斥锁和信号量并不会关闭进程调度。
使用互斥锁，好处是进程不用死等，提高了CPU的利用率；坏处是进程切换引起不小的开销，需要保存当前进程的上下文，并恢复下一个进程的上下文，当锁被进程长期占有时，其它请求锁的进程将陷入反复切换的过程中。信号量情况相对好一些，它只有信号分配完之后才会发起进程调度，进程切换次数比互斥锁少一点。
互斥锁的结构定义为（include/linux/mutex.h）：
```c
struct mutex {
    /* 1: unlocked, 0: locked, negative: locked, possible waiters */
    atomic_t            count;
    spinlock_t          wait_lock;
    struct list_head    wait_list;
};
```

显然，这个结构和信号量struct semaphore几乎一模一样，所不同的是count基本不会大于1，而且也换成了原子变量类型。互斥锁也有自己的一套API：
```c
# define mutex_init(mutex) \
do {                            \
    static struct lock_class_key __key;        \
                            \
    __mutex_init((mutex), #mutex, &__key);        \
} while (0)

#define __MUTEX_INITIALIZER(lockname) \
        { .count = ATOMIC_INIT(1) \
        , .wait_lock = __SPIN_LOCK_UNLOCKED(lockname.wait_lock) \
        , .wait_list = LIST_HEAD_INIT(lockname.wait_list) }

#define DEFINE_MUTEX(mutexname) \
    struct mutex mutexname = __MUTEX_INITIALIZER(mutexname)

/* 其实就是count初始化为1, 加锁时减1, 解锁时加1, 看这个函数就知道了: 已加锁返回1 */
static inline int mutex_is_locked(struct mutex *lock)
{
    return atomic_read(&lock->count) != 1;
}

/* 请求获得互斥锁, 成功则加锁; 否则切换进程 (当前进程休眠) */
void mutex_lock(struct mutex *lock);
/* 休眠后可被信号打断 */
int __must_check mutex_lock_interruptible(struct mutex *lock); 
/* 请求获得互斥锁, 成功则加锁; 否则直接返回 */
int mutex_trylock(struct mutex *lock);
/* 释放互斥锁 */
void mutex_unlock(struct mutex *lock);
```

由于信号量和互斥锁在加锁失败时都会发生进程调度，使当前进程进入休眠状态，故不能在中断中使用。因为中断程序无法切换进程，更不能休眠。此外，进程切换会带来额外开销，当临界区代码较短时，应慎重使用信号量和互斥锁，它们比较适合占用资源比较久的场合。
前面提到，自旋锁在一定场合下会发生死锁，这里互斥锁也同样是死锁的多发原因。常见于递归加锁，如：
```c
mutex_lock(&lock1)
mutex_lock(&lock2)
...
mutex_unlock(&lock2)
mutex_unlock(&lock1)
```

若lock1加锁失败，一切正常；
若lock1加锁成功， lock2加锁失败，则当前线程被调度，若另一个线程正在占据lock2，但它申请lock1，它将求而不得，局面将变成：线程1占有lock1，且申请lock2；线程2占有lock2，且申请lock1。两方程序由于还没有执行到mutex_unlock，都无法率先解锁，于是就死锁了。
自旋锁不会引起线程调度，只会原地等待，只要做好“关闭抢占”，“禁止中断”，就不会有递归死锁的问题；这里也能看出一点，既然关闭了抢占，那就不会有其他线程同时访问临界区；既然禁止了中断，那就不会有中断程序同时访问临界区。所以，自旋锁一般用于SMP多核访问临界区的情况。
除了自旋锁和互斥锁，还有其他的各种锁，如读锁（读时加锁，写随意），写锁（写时加锁，读随意），读写锁，顺序锁等。机制与互斥锁基本类似，使用或阅读内核代码时可结合文意了解它们的含义。
总结：
```
互斥锁:
    1) 互斥锁请求时, 如请求锁失败, 当前线程将睡眠, 引发进程调度; 
    2) 如请求锁成功, 加锁后发生了内核抢占(如时间片耗尽, 高优先级进程就绪等), 新的线程也请求了这把锁, 结果同上一点, 不会引发死锁;
    3) 由于本函数使用了互斥锁, 故绝不可应用于中断服务程序中: 中断服务程序严禁使用互斥锁, 故不需要考虑关中断的问题;
    4) 互斥锁加锁失败时, 用户态会切换为内核态, 内核将当前线程设置成睡眠态, 并切换其他线程运行. 相当于一下子经历了用户态 ---> 内核态的切换, 线程上下文的切换, 耗时费力.

自旋锁:
    1) 自旋锁不会引起睡眠, 故如果加锁后发生了内核抢占(比如时间片耗尽), 新的线程也请求了这把锁, 将引发死锁. 因而使用自旋锁时, 内核抢占会被禁止(preemt_disable);
    2) 在中断之外使用自旋锁, 应调用spin_lock_irqsave/restore, 用来关闭/开启中断, 保存/还原中断状态; 因为如果加锁成功后, 此时又发生了中断, 而中断也在请求这把锁, 同样会死锁(因为中断无法睡眠无法调度);
    3) 还有一种函数叫spin_lock_irq/spin_unlock_irq, 也是使用关中断的方式, 但由于它并没有获取当前中断的状态, 会错误地使中断打开或关闭, 在多个自旋锁嵌套时, 该问题越严重;
    4) 自旋锁不会引发进程调度, 一旦加锁失败, 将会原地循环等待, 不仅没有线程上下文切换, 也没有用户态到内核态的切换; 缺点是线程会原地卡住, 影响运行效率;
    5) 当要保护的代码较短时, 建议使用自旋锁; 如果一意孤行使用互斥锁, 将经历巨大的开销, 得不偿失.

信号量:
    1) 信号量由计数器和等待队列组成;
    2) P(proberen): 尝试, 试图; 用于申请信号量, 即内核中的down(), 应用层的sem_wait(). 当申请成功时, 信号量 - 1; 当申请失败时, 线程被阻塞;
    3) V(verhogen): 增加, 提高; 用于释放信号量, 即内核中的up(), 应用层的sem_post(). 当释放后, 信号量 + 1;
    4) down()会引起进程的阻塞和睡眠;
    5) up()不会引起进程的阻塞和睡眠, 故可以在任何上下文中调用, 即使之前没有使用过down(), 也可以直接调用up().

信号量与互斥锁:
    信号量类似于一串钥匙, 每个人领一把锁开门, 当锁领完后, 其他人只能等待房间中的人出来还钥匙. 即: 允许多个线程访问临界区;
    互斥锁类似于一把钥匙, 只能一个人领锁开门, 其他所有人都只能等这个人出来还钥匙. 即: 只允许一个线程访问临界区.
```

#### 7. 阻塞、休眠与唤醒
上一章节在描述互斥锁和信号量时，提到加锁失败时，会发起进程调度，使当前进程进入休眠状态；而描述自旋锁时，提到加锁失败时，进程会持续等待，系统阻塞。阻塞与休眠便是本章节的主要话题。
一般我们称代码持续在一个地方循环为阻塞，比如这样：
```c
while (!isHaveData());
```

没有数据的时候函数isHaveData()返回0，就导致while循环判定成功，整个系统都陷在这里，直到有数据为止；在此之前，while后面的代码都不能执行，故后面的代码被while循环给阻塞了。但如果改一改：
```c
if (!isHaveData()) {
    return -1;
}
```

没有数据的时候直接返回，该怎么处理由接收返回值的函数决定，这里的代码就不再阻塞。应用层可以决定一个操作是否需要阻塞，比如它在打开一个设备文件的时候，传入标志O_NONBLOCK，此时就是非阻塞访问，否则相反。这种一般都在读设备数据的时候有用，因为设备数据不一定经常有，比如串口数据，用户不一定经常去发指令；再比如按键，谁也不可能24小时一直疯狂按，打游戏也不可能。没有数据的时候，要不要一直等下去？还是每隔1个时间查询一下，又或者直接返回，等下一次查询。
一个暴力的阻塞方式可以这样写（简单写一个设备的template_read函数，当应用层调用read函数时，就会层层调用，直到运行到这里）：
```c
static ssize_t template_read(struct file *filp, 
                    char __user *buffer, size_t size, loff_t *offset)
{
    struct template_data *priv = (struct template_data *)filp->private;
    size_t buffer_len;
    
    if (IS_ERR(priv))
        return -EINVAL;
        
    /* 应用层设置了非阻塞, 当buffer为空直接返回负值 */
    if (filp->f_flags & O_NONBLOCK) {
        if (!priv->buffer_len)
            return -EAGAIN;
    } 
    /* 应用层设置了阻塞, 当buffer为空继续等待, 直到buffer有值 */
    else {
        while (!priv->buffer_len);
    }
        
    buffer_len = size < priv->buffer_len ? size : priv->buffer_len;
    copy_to_user(buffer, priv->buffer, buffer_len);
    
    return buffer_len;
}
```

当设置为允许阻塞时，当前进程无法再主动更新priv->buffer_len的值，只能依靠中断，或其他进程（由优先级抢占或时间片耗尽后被动退出当前进程），或SMP模式下其他核的处理，当它们更新了变量值后，当前进程才能往下执行。
说完了阻塞，再到休眠。和自旋锁、互斥锁的差别一样，休眠其实就是借用的进程调度，当数据不可读时，将当前进程调度出去，先执行别的进程，等下次回来的时候再重新判断，要是还没有数据，就再调度，再判断。进程被调度出去后，自身就处于休眠态；与之相对的概念就是唤醒，一般通过信号来实现（singal_pending），或者设备有数据，此时终止再次调度的过程，继续执行本进程的程序。

##### 7.1. 等待队列
等待队列是阻塞、休眠、唤醒的一种综合性用法，顾名思义，当条件不满足时，进程等待，等待的方式可以是死等，也可以是休眠；结束等待的方式便称为唤醒。
它可以具象化为结构体（include/linux/wait.h），并包含两个部分，一个叫等待队列头（wait_queue_head），一个叫等待队列（wait_queue），所谓等待队列头，即一系列等待队列的集合，也即链表头。内核中等待的事件不止一个，可以将多个相关的等待队列链接到一起，当链表头被“唤醒”时，所有等待队列也被唤醒。当然，如果希望只唤醒某个工作队列，只需单独定义一个等待队列头和一个等待队列就好了。
它们两个的定义如下：
```c
/* 等待队列头 */
struct __wait_queue_head {
    /* 自旋锁 */
    spinlock_t          lock;
    /* 等待队列项的链表头, 用于连接各等待队列 */
    struct list_head    task_list;
};
typedef struct __wait_queue_head wait_queue_head_t;

/* 等待队列项 */
struct __wait_queue {
    unsigned int        flags;
    /* 用于保存当前进程, 一般为current */
    void                *private;
    /* 唤醒队列的方法, 一般为默认函数, 内核提供 */
    wait_queue_func_t   func;
    /* 等待队列链表项, 插入到等待队列头的task_list后面 */
    struct list_head    task_list;
};
typedef struct __wait_queue wait_queue_t;
```

内核提供了相关的操作API：
```c
void __init_waitqueue_head(wait_queue_head_t *q, const char *name, struct lock_class_key *);

/* 初始化队列头 */
#define init_waitqueue_head(q)                \
    do {                        \
        static struct lock_class_key __key;    \
                            \
        __init_waitqueue_head((q), #q, &__key);    \
    } while (0)

/* @param  tsk: 等待队列属于哪个进程(当前进程: current) */
#define __WAITQUEUE_INITIALIZER(name, tsk) {                \
    .private    = tsk,                        \
    .func       = default_wake_function,            \
    .task_list  = { NULL, NULL } }

#define DECLARE_WAITQUEUE(name, tsk)                    \
    wait_queue_t name = __WAITQUEUE_INITIALIZER(name, tsk)

/* 
 * 看一个添加到队列头的方法:
 * 本质是添加到task_list, 组成一个等待队列链表, 链表头就是等待队列头 
 */
static inline void __add_wait_queue(wait_queue_head_t *head, wait_queue_t *new)
{
    list_add(&new->task_list, &head->task_list);
}
```

用法：
（1）定义并初始化等待队列头
```c
init_waitqueue_head(&wait_head);
```

（2）在需要阻塞的函数中定义和初始化等待队列项（如read函数）
```c
DECLARE_WAITQUEUE(wait, current);
```

（3）将等待队列项添加到等待队列头
```c
void add_wait_queue(wait_queue_head_t *q, wait_queue_t *wait);
```

（4）将等待队列项从等待队列头移除
```c
void remove_wait_queue(wait_queue_head_t *q, wait_queue_t *wait);
```

（5）阻塞函数不可能一直阻塞，需要其他地方将其唤醒，比如中断。
```c
/* 手动唤醒使用API(需人为调用, 强制唤醒): */
void __wake_up(wait_queue_head_t *q, unsigned int mode, int nr, void *key);

/* 唤醒所有休眠进程 */
#define wake_up(x)                  __wake_up(x, TASK_NORMAL, 1, NULL)
/* 唤醒可中断(被信号打断)的休眠进程 */
#define wake_up_interruptible(x)    __wake_up(x, TASK_INTERRUPTIBLE, 1, NULL)

// 其中:
#define TASK_NORMAL                 (TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)

/* -------------------------------------------------------------- */
/* 自动唤醒使用API(即某个条件满足后自动退出休眠): */
/* 
 * condition is true ? wake_up : sleep(wait); 
 * 类似于wake_up, condition为1时被唤醒 
 */
#define wait_event(wq, condition)                    \
do {                                    \
    might_sleep();                            \
    if (condition)                            \
        break;                            \
    __wait_event(wq, condition);                    \
} while (0)

/* 类似于wake_up_interruptible, condition为1时被唤醒 */
#define wait_event_interruptible(wq, condition)    ...

/* 
 * 类似于wake_up, condition为1时被唤醒, 或: 
 *      (timeout < 0) || (jiffies > timeout) 
 * timeout(单位: jiffies)
 * 如果在睡眠期间被唤醒, 且condition为真则返回剩余的睡眠时间 
 */
#define wait_event_timeout(wq, condition, timeout)

/* wait_event_interruptible + wait_event_timeout; */
/* 如果在睡眠期间被信号打断, return -ERESTARTSYS */
#define wait_event_interruptible_timeout(wq, condition, timeout)
```

看一个示例，便能大概知道它的用法：
```c
struct template_struct
{
    /* 定义一个链表头(全局变量) */
    wait_queue_head_t wait_qh;
    struct cdev cdev;
    int irq_n;
    spinlock_t lock;
    int buffer_len;
    char buffer[128];
    ...
}

irqreturn_t tempalte_handler(int irq, void *dev)
{
    struct template_data *priv = (struct template_data *)dev;

    if (IS_ERR_OR_NULL(priv))
        return IRQ_HANDLED;

    ...

    /* 中断发生时, 说明有数据更新; 唤醒等待队列 */
    wake_up_interruptible(&priv->wait_qh);
}

/*!
 * @brief   休眠 - 唤醒, 休眠后手动调度进程
 * @note    refer to <include/linux/sched.h>
 */
static int do_waitqueue_schedule(struct file *filp, 
                    struct template_data *data, int condition)
{
    int ret = 0;
    /* 定义等待队列项 */
    DECLARE_WAITQUEUE(wait_q, current);

    if (IS_ERR_OR_NULL(data))
        return -EINVAL;

    /* 添加队列项到等待队列头; 当队列头被唤醒时, 所有队列项都被唤醒 */
    add_wait_queue(&data->wait_qh, &wait_q);
    
    for (;;) {
        /* 相比于__set_current_state, set_current_state增加了内存屏障 */
        set_current_state(TASK_INTERRUPTIBLE);

        /* 有数据直接跳出循环, 不管是不是阻塞IO */
        if (condition)
            break;

        /* 非阻塞, 且没有数据, 必须返回错误码 */
        if (filp->f_flags & O_NONBLOCK) {
            ret = -EAGAIN;
            break;
        }

        /* 被信号打断 */
        if (signal_pending(current)) {
            ret = -ERESTARTSYS;
            break;
        }

        /* 被调度后随时会回到这里, 若condition不满足, 需要再次调度 */
        schedule();
    }

out:
    set_current_state(TASK_RUNNING);
    /* 休眠已经被唤醒, 移除队列项 (此处队列项定义在栈区, 必须移除, 防止内存访问错误) */
    remove_wait_queue(&data->wait_qh, &wait_q);

    return ret;
}

static ssize_t template_read(struct file *filp, 
                    char __user *buffer, size_t size, loff_t offset)
{
    struct template_data *priv = (struct template_data *)filp->private;
    size_t buffer_len;
    unsigned long flags;
    int ret;
    
    if (IS_ERR_OR_NULL(priv))
        return -EINVAL;
     
    /* 
     * 等价于直接调用: 
     * wait_event_interruptible(&priv->wait_qh, !!priv->buffer_len) 
     */   
    ret = do_waitqueue_schedule(filp, priv, !!priv->buffer_len);
    if (ret)
        return ret;
    
    spin_lock_irqsave(&priv->lock, flags);

    buffer_len = size < priv->buffer_len ? size : priv->buffer_len;
    copy_to_user(buffer, priv->buffer, buffer_len);

    spin_unlock_irqrestore(&priv->lock, flags);
    
    return buffer_len;
}

static int template_open(struct inode *inode, struct file *filp)
{
    struct template_data *priv;
    
    priv = container_of(inode->i_cdev, typeof(*priv), cdev);
    if (IS_ERR_OR_NULL(priv))
        return -EINVAL;

    filp->private = priv;
}

static int template_probe(struct platform_device *pdev)
{
    struct device_node *np;
    struct template_struct *priv;
    int ret;

    np = pdev->dev.of_node;
    
    priv = (struct template_struct *)kzalloc(sizeof(struct template_struct), GFP_KERNEL);
    if (IS_ERR(priv))
        return PTR_ERR(priv);

    if (np) {
        priv->irq_n = irq_of_parse_and_map(np, 0);
        ret = request_threaded_irq(priv->irq_n, template_handler, 
                  template_bottom_handler, IRQF_TRIGGER_FALLING, "template", priv);
        if (ret) {
            dev_err(&pdev->dev, "fail to request template interrupt!\n");

            kfree(priv);
            return -EAGAIN;
        }
    } else {
        ...
    }

    ...

    spin_lock_init(&priv->lock);
    init_waitqueue_head(&priv->wait_qh);
    platform_set_drvdata(pdev, priv);
}

static void template_remove(struct platform_device *pdev)
{
    struct template_struct *priv = platform_get_drvdata(pdev);

    if (IS_ERR_OR_NULL(priv))
        return;

    ...

    free_irq(priv->irq_n, priv);
    kfree(priv);
}
```

函数do_waitqueue_schedule其实也表达了wait_event_interruptible的原理，当条件不满足时，调用schedule让出CPU。这与之前所述的while循环方式大同小异，只是不再那么粗暴，希望CPU能更好的利用起来罢了。wait_event_timeout则更换了schedule函数为schedule_timeout，其实就是sleep函数的最底层实现，睡眠一段时间后再恢复就绪态，好处是不需要频繁切换进程，缺点是少了一些实时性。

##### 7.2. select、poll与epoll
如果说wait_queue等待队列是while循环的变种，那poll就是if判断的典型实现方式。和if判断一样，poll是一种查询机制，条件不管满不满足都立即返回，开发者根据返回值确定状态。select和epoll则是它的一种高级用法。
这一类查询方式被称为非阻塞IO，与等待队列这种阻塞IO相反。使用非阻塞IO时，应用程序应在打开设备文件时配置O_NONBLOCK标志。

###### 7.2.1. 驱动层
应用程序可以使用select、poll和epoll，但驱动层其实只有一个poll函数，调用以上3个，最终都是进入到同一个驱动接口。所以，三者的区别其实也是由应用层或内核层来进行封装，与驱动并没有什么关系。
之前file_operations结构体中就看到一个名叫poll的函数成员，这正是定义fops结构实例时需要填充的对象。我们可以简单写一个例程：

```c
static unsigned int template_poll(struct file *filp, poll_table *wait)
{
    struct template_data *priv = (struct template_data *)filp->private;

    if (IS_ERR_OR_NULL(priv))
        goto end;

    /* 仅调用, 不会阻塞 */
    poll_wait(filp, &priv->wait_qh, wait);

    /* 若条件不满足, 此处会阻塞; 阻塞时长为应用程序的timeout */
    if (priv->buffer_len)
        return POLLIN | POLLRDNORM;
    
end:
    return 0;
}
```

其实poll函数一般做两件事情，一个是调用poll_wait，本质是创建一个等待队列项，将其插入到priv->wait_qh等待队列头里面去（也就是调用了add_wait_queue函数）；另一个是查询，当有数据时返回一个大于0的值。返回值由template_poll的调用者负责处理，当判断出返回值有效（条件满足）时，应用程序的select/poll/epoll函数就可以返回非负值，可以正常读写数据；否则将返回错误码，或者陷入睡眠等待（取决于是否配置了timeout，以便等待队列调用wait_queue_timeout函数）。

###### 7.2.2. select
应用层包含头文件“sys/select.h”，可发现如下定义：
```c
/*!
 * @param   nfds: 所监视的fd中最大值 + 1;
 *                  即nfds = max(fd1, fd2, ...) + 1, 而不是表示fd的数量
 * @param   readfds: 可读取的fd集合, 当这些fd里面有一个可读时, select返回大于0的值;
 *                  若不需要读, 传入NULL
 * @param   writefds: 可写入的fd集合, 若不需要写, 传入NULL
 * @param   exceptfds: 有异常的fd集合, 若不需要关心异常, 传入NULL
 * @param   timeout: 阻塞时间, 当无可操作的文件时(如: 无数据可读), 阻塞一段时间
 * @retval  0: timeout; < 0: error; > 0: 可操作的fd数量(有数据可读/可写)
 * @note    fd_set: 该结构体内只有一个成员 long __fds_bits[1024 / (8 * sizeof(int))],
 *                  即__fds_bits的每1个bit表示1个fd, 最大可表示1024个fd
 */
int select(int nfds, fd_set *readfds, fd_set *writefds,
                    fd_set *exceptfds, struct timeval *timeout);

/* 将set->__fds_bits[]的所有bit都清零 */
void FD_ZERO(fd_set *set);
/* 将set->__fds_bits[]的第fd个bit置1, 其实就是set_bit(set->__fds_bits, fd) */
void FD_SET(int fd, fd_set *set);
/* FD_SET的反操作, 第fd个bit置0 */
void FD_CLR(int fd, fd_set *set);
/* 测试fd是否属于某个集合, 其实就是判断第fd个bit是否置1(即: FD-IS-SET) */
int FD_ISSET(int fd, fd_set *set);
```

其中：
```c
(linux/time.h)

struct timeval {
    /* seconds */
    __kernel_time_t         tv_sec;
    /* microseconds */
    __kernel_suseconds_t    tv_usec;
};
```

select显然是一种比较全面的接口，它一次性可以监视多个fd，并根据读、写、异常划分，也允许timeout休眠等待。直接看一个示例，基本便能了解它的用法。
```c
int main(int argc, char **argv)
{
    int fd, nfds;
    fd_set readfds;
    struct timeval timeout = {0, 500 * 1000};
    char buffer[32];
    int ret;

    fd = open("/dev/template", O_RDWR | O_NONBLOCK);
    if (fd < 0)
        return -1;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    nfds = fd + 1;

    for (;;) {
        ret = select(nfds, &readfds, NULL, NULL, &timeout);
        if (!ret)
            printf("read data timeout !\n");
        else if (ret < 0)
            printf("read data error !\n");
        else if (FD_ISSET(fd, &readfds)) {
            memset(buffer, 0, sizeof(buffer));

            ret = read(fd, buffer, sizeof(buffer));
            if (ret)
                printf("read data success ! data is: %s\n", buffer);
        }
    }

    close(fd);
    return 0;
}
```

###### 7.2.3. poll
poll可以理解为select的简单版，它一般只能监视一个fd。在“poll.h”中有如下定义：
```c
struct pollfd {
    /* file descriptor */
    int   fd;
    /* requested events */
    short events;
    /* returned events */
    short revents;
};
```

其中events/revents有如下选择：
```c
/* There is data to read */
#define POLLIN          0x0001

/* There is some exceptional condition on the fd */
#define POLLPRI         0x0002

/* Writing is now possible */
#define POLLOUT         0x0004

/* Error condition (only returned in revents; ignored in events) */
#define POLLERR         0x0008

/* Hang up (only returned in revents; ignored in events) */
#define POLLHUP         0x0010

/* Invalid request: fd not open (only returned in revents; ignored in events) */
#define POLLNVAL        0x0020

/* Equivalent to POLLIN */
#define POLLRDNORM      0x0040

/* Priority band data can be read (generally unused on Linux) */
#define POLLRDBAND      0x0080

/* Equivalent to POLLOUT */
#define POLLWRNORM      0x0100

/* Priority data may be written */
#define POLLWRBAND      0x0200

#define POLLMSG         0x0400
#define POLLREMOVE      0x1000

/* Stream socket peer closed connection, or shut down writing half of connection */
#define POLLRDHUP       0x2000

/* currently only for epoll */
#define POLLFREE        0x4000
```

从poll的结构可知，一个poll可以监视一个fd，也就是单个设备文件；开发者可预先设定events的值，当检测到revents等于设定值时，就表示当前设备有数据可读/可写。所以我们一般用这个函数来达成监视功能：
```c
/*!
 * @param   fds: 需监视的fd集合, 类似于select中的readfds, writefds, exceptfds
 * @param   nfds: 所监视的fd个数, 和select中的nfds意思完全不一样
 * @param   timeout: 单位, ms
 * @retval  0: timeout; < 0: error; 
 *          > 0: revents不为0的fd数量(有数据可读/可写/有错误POLLERR, ...)
 * @note    由于使用nfds来动态设置个数, 没有之前select的1024个fd的数量限制
 */
int poll(struct pollfd *fds, nfds_t nfds, int timeout);
```

用法与select比较相似，只是不再需要FD_SET/FD_ISSET来判断是哪个fd了，因为它通过定义pollfd数组来表示每一个fd，nfds就是它的数量。比如：
```c
struct pollfd fds[2];

...
fds[0].fd = fd;
fds[0].events = POLLIN | POLLRDNORM;
...

ret = poll(&fds, ARRAY_SIZE(fds), 500);
if (!ret) {
    ...
}

...
```

###### 7.2.4. epoll
一般带“e”开头的都有增强型的意思，epoll便是poll的升级版。它与select都可以监视多个fd，但有区别：
|   | select | poll | epoll |
| - | ------ | ---- | ----- |
| 可监视的fd数量 | 采用结构体fd_set，其本质是一个长度为32的int类型数组，或称位图，即每1个bit表示1个fd，一共可记录1024个fd，可监视的fd有数量上限 | 一个pollfd结构体只能监视一个fd，要监视多个fd时可建立pollfd数组；故理论上可监视fd数量无限制 | 使用链表维护，无监视上限 |
| 查询效率 | 1024个fd采用轮询机制，最极端需轮询1024次 | 轮询机制，pollfd数组越大，速度越慢 | 链表采用红黑树结构，查询速度快 |

应用程序要使用epoll，可包含“sys/epoll.h”；常见的用法包括：

1）创建epoll，返回一个epoll描述符（fs/eventpoll.c）：
```c
int epoll_create(int size)

/* 原型如下(可见, size没有任何用处, 只要大于0即可) */
SYSCALL_DEFINE1(epoll_create, int, size)
{
    if (size <= 0)
        return -EINVAL;

    return sys_epoll_create1(0);
}
```

2）向epoll描述符添加要监视的fd及事件event：
```c
#define EPOLL_CTL_ADD 1
#define EPOLL_CTL_DEL 2
#define EPOLL_CTL_MOD 3

/*!
 * @param   epfd: 通过epoll_create创建后的返回值, epoll描述符
 * @param   op: 操作符, 包括: EPOLL_CTL_ADD(增加fd), 
 *                           EPOLL_CTL_DEL(删除fd), EPOLL_CTL_MOD(修改event)
 * @param   fd: 要增/删的fd
 * @param   event: 要监视的事件类型, 类似于pollfd中的events成员
 * @retval  0: success; < 0: error
 * @note    主要用来添加fd和事件, 和epoll_create一样, 都是被调用于初始化步骤
 */
int epoll_ctl(int epfd, int op, int fd, struct epoll_event *event)

/* 原型: */
SYSCALL_DEFINE4(epoll_ctl, int, epfd, int, op, int, fd, struct epoll_event __user *, event)

/* 其中: */
struct epoll_event {
    __u32 events;
    __u64 data;
} EPOLL_PACKED;

/* events有如下选择, 对应于驱动层poll的返回值 */
/* 有数据可以读取 */
#define EPOLLIN         POLLIN
/* 可以写数据 */
#define EPOLLOUT        POLLOUT
/* 有紧急的数据需要读取 */
#define EPOLLPRI        POLLPRI
/* 指定的文件描述符发生错误 */
#define EPOLLERR        POLLERR
/* 指定的文件描述符挂起 */
#define EPOLLHUP        POLLHUP
/* 设置epoll为边沿触发, 默认触发模式为水平触发 */
#define EPOLLET         0x40000000
/* 一次性的监视, 当监视完成以后还需要再次监视某个fd, 就需要将fd重新添加到epoll */
#define EPOLLONESHOT    0x80000000
```

3）等待事件发生
```c
/*!
 * @param   epfd: epoll描述符, 已通过epoll_ctl添加要监视的fd和事件
 * @param   event: 已发生事件类型, 由内核自动填写, 类似于pollfd中的revents成员; 
 *                  此处应传入events结构体地址
 * @param   maxevents: events数组大小, 必须 > 0
 * @param   timeout: 单位, ms
 * @retval  0: timeout; < 0: error; > 0: 就绪的fd数量(有数据可读/可写)
 * @note    用法同select, poll, 如: ret = epoll_wait(epfd, &r_events, 1, 500)
 */
int epoll_wait(int epfd, struct epoll_event *events, int maxevents, int timeout)
    
/* 原型: */
SYSCALL_DEFINE4(epoll_wait, int, epfd, struct epoll_event __user *, events, int, maxevents, int, timeout)
```

更多用法可通过“man epoll”详细了解。

##### 7.3. 异步通知
与传统的非阻塞IO不同，异步通知更类似于中断，不需要反复轮询，效率更高。应用程序可包含“signal.h”，用法步骤如下：

1）设置信号处理函数（类似于注册中断）:
```c
/* 中断服务函数接口 */
typedef void (*sighandler_t)(int);
sighandler_t signal(int signum, sighandler_t handler);

/* signum有如下几种常见选择, 用于指定信号的类型 */
/* "include/uapi/asm-generic/signal.h" */
#define SIGHUP       1                   /* 终端挂起或控制进程终止 */
#define SIGINT       2                   /* 终端中断(Ctrl+C 组合键) */
#define SIGQUIT      3                   /* 终端退出(Ctrl+\ 组合键) */
#define SIGILL       4                   /* 非法指令 */
#define SIGTRAP      5                   /* debug 使用，有断点指令产生 */
#define SIGABRT      6                   /* 由 abort(3)发出的退出指令 */
#define SIGIOT       6                   /* IOT 指令 */
#define SIGBUS       7                   /* 总线错误 */
#define SIGFPE       8                   /* 浮点运算错误 */
#define SIGKILL      9                   /* 杀死、终止进程 */
#define SIGUSR1      10                  /* 用户自定义信号 1 */
#define SIGSEGV      11                  /* 段违例(无效的内存段) */
#define SIGUSR2      12                  /* 用户自定义信号 2 */
#define SIGPIPE      13                  /* 向非读管道写入数据 */
#define SIGALRM      14                  /* 闹钟 */
#define SIGTERM      15                  /* 软件终止 */
#define SIGSTKFLT    16                  /* 栈异常 */
#define SIGCHLD      17                  /* 子进程结束 */
#define SIGCONT      18                  /* 进程继续 */
#define SIGSTOP      19                  /* 停止进程的执行，只是暂停 */
#define SIGTSTP      20                  /* 停止进程的运行(Ctrl+Z 组合键) */
#define SIGTTIN      21                  /* 后台进程需要从终端读取数据 */
#define SIGTTOU      22                  /* 后台进程需要向终端写数据 */
#define SIGURG       23                  /* 有"紧急"数据 */
#define SIGXCPU      24                  /* 超过 CPU 资源限制 */
#define SIGXFSZ      25                  /* 文件大小超额 */
#define SIGVTALRM    26                  /* 虚拟时钟信号 */
#define SIGPROF      27                  /* 时钟信号描述 */
#define SIGWINCH     28                  /* 窗口大小改变 */
#define SIGIO        29                  /* 可以进行输入/输出操作 */
#define SIGPOLL      SIGIO
#define SIGPWR       30                  /* 断点重启 */
#define SIGSYS       31                  /* 非法的系统调用 */
#define SIGUNUSED    31                  /* 未使用信号 */
```

2）将进程pid传递给内核（需包含头文件<fcntl.h>）：
```c
int fcntl(int fd, int cmd, ...);

/* 例: */
fcntl(fd, F_SETOWN, getpid());
```

3）使能本进程的异步通知功能:
```c
/* 读取当前fd的标志: */
flags = fcntl(fd, F_GETFL);

/* 改变当前fd的标志: file->f_flags |= FASYNC */
fcntl(fd, F_SETFL, flags | FASYNC);
```

事实上，在<fcntl.h>中有许多相对应的命令：
```c
/* get file->f_flags */
#define F_GETFL         3

/* set file->f_flags */
#define F_SETFL         4

/* for sockets. */
#define F_SETOWN        8

/* for sockets. */
#define F_GETOWN        9

/* for sockets. */
#define F_SETSIG        10

/* for sockets. */
#define F_GETSIG        11
```

看个示例基本就清楚了：
```c
int fd = 0;

void template_signal_func(int signum)
{
    int ret;
    char buffer[32];

    if (fd <= 0)
        return;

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

    fd = open("/dev/template", O_RDWR | O_NONBLOCK);
    if (fd < 0)
        return -1;

    fcntl(fd, F_SETOWN, getpid());
    flags = fcntl(fd, F_GETFL);
    fcntl(fd, F_SETFL, flags | FASYNC);

    /* 关联信号回调函数 */
    signal(SIGIO, template_signal_func);

    for (;;) {
        ...
    }

    close(fd);
    return 0;
}
```

信号“SIGIO”需要由驱动程序来发送。内核可使用如下接口发送一个信号（可在中断中调用，有数据时发送信号，触发应用层的信号处理函数）：
```c
/*!
 * @param   fp: 要操作的fasync_struct, 表示一个具体的异步通知
 * @param   sig: 信号类型, 应与应用层的一致. 如: SIGIO
 * @param   band: POLL_IN, POLL_OUT, 或者其他, 表示数据的状态; 
 *                和poll/epoll的一个意思
 */
void kill_fasync(struct fasync_struct **fp, int sig, int band)

/* 内核定义在<uapi/asm-generic/siginfo.h> */
/* data input available */
#define POLL_IN     (__SI_POLL|1)

/* output buffers available */
#define POLL_OUT    (__SI_POLL|2)

/* input message available */
#define POLL_MSG    (__SI_POLL|3)

/* i/o error */
#define POLL_ERR    (__SI_POLL|4)

/* high priority input available */
#define POLL_PRI    (__SI_POLL|5)

/* device disconnected */
#define POLL_HUP    (__SI_POLL|6)
```

其中：
```c
struct fasync_struct {
    spinlock_t fa_lock;
    int magic;
    int fa_fd;
    struct fasync_struct *fa_next;
    struct file *fa_file;
    struct rcu_head fa_rcu;
};
```

内核中使用fasync_helper来初始化一个fasync_struct；file_operations结构体的fasync函数成员可调用它。
```c
int (*fasync) (int fd, struct file *filp, int on);
```

fasync_helper原型为：
```c
/*!
 * @param   fd, filp, on: 取自驱动函数fasync的3个参数
 * @param   fapp: fasync_struct指针的地址, fasync_helper会[分配]和初始化它
 * @retval  0: no changes; < 0: error; > 0: add/delete finished
 */
int fasync_helper(int fd, struct file * filp, int on, struct fasync_struct **fapp)
```

如果是增加和初始化一个fasync_struct：
```c
fasync_helper(fd, filp, on, &fapp);
```

如果是删除和销毁掉一个fasync_struct：
```c
fasync_helper(-1, filp, 0, &fapp);
```

且看如下例程：
```c
struct template_struct {
    int irq;
    struct cdev cdev;
    struct fasync_struct *fapp;
    ...
}

irqreturn_t template_irq_handler(void *dev)
{
    struct template_struct *priv = (struct template_struct *)dev;

    ...
    kill_fasync(&priv->fapp, SIGIO, POLL_IN);

    return IRQ_HANDLED;
}

static int template_open(struct inode *inode, struct file *filp)
{
    struct template_struct *priv;

    priv = container_of(inode->i_cdev, typeof(*priv), cdev);
    ...

    filp->private = priv;

    return 0;
}

static int tempalte_fasync(int fd, struct file *filp, int on)
{
    struct template_struct *priv = (struct template_struct *)filp->private;

    ...
    return fasync_helper(fd, filp, on, &priv->fapp);
}

static int template_close(struct inode *inode, struct file *filp)
{
    struct template_struct *priv = (struct template_struct *)filp->private;

    ...
    fasync_helper(-1, filp, 0, &priv->fapp);

    return 0;
}
```

#### 8. IO与内存访问
##### 8.1. ioremap
CPU只能访问虚拟地址，不能直接操作寄存器，必须得到寄存器物理地址在linux中对应的虚拟地址。
在“arch/arm/include/asm/io.h”中定义了两个宏，用于映射物理地址为虚拟地址：
```c
#define ioremap(cookie,size)    __arm_ioremap((cookie), (size), MT_DEVICE)
#define iounmap                  __arm_iounmap
```

“__arm_ioremap”和“__arm_iounmap”本质是两个函数，形式为：
```c
typedef u32                         phys_addr_t
void __iomem *__arm_ioremap(phys_addr_t phys_addr, size_t size, unsigned int mtype)
void __arm_iounmap(volatile void __iomem *io_addr)
```

故，参数cookie本质是物理地址，ioremap返回值为映射后的虚拟地址；而iounmap传入的参数为虚拟地址，用于将虚拟地址进行释放。

##### 8.2. writel/readl
虚拟地址可以是物理内存地址转化而来，也可以是寄存器的物理地址映射得到。对地址资源的读写可以使用内核提供的writel/writew/writeb和readl/readw/readb。

#### 9. 隐式调用
    （敬请期待）

