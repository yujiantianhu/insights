<h1 align="center">第18章 Linux内核启动流程</h1>
<p align="center">作者：杨雨俊（Night-Rain.Yang）</p>

-----------------------------------------------------------------------------
**[# 点击此处回到上层目录](00_目录.md)**

-----------------------------------------------------------------------------

**目录**
- [1. 内核引导](#1-内核引导)
- [2. start\_kernel](#2-start_kernel)
  - [2.1. set\_task\_stack\_end\_magic](#21-set_task_stack_end_magic)
  - [2.2. smp\_setup\_processor\_id](#22-smp_setup_processor_id)
  - [2.3. boot\_init\_stack\_canary](#23-boot_init_stack_canary)
  - [2.4. cgroup\_init\_early](#24-cgroup_init_early)
  - [2.5. boot\_cpu\_init](#25-boot_cpu_init)
  - [2.6. page\_address\_init](#26-page_address_init)
  - [2.7. setup\_arch](#27-setup_arch)
  - [2.8. mm\_init\_cpumask](#28-mm_init_cpumask)
  - [2.9. setup\_command\_line](#29-setup_command_line)
  - [2.10. setup\_nr\_cpu\_ids](#210-setup_nr_cpu_ids)
  - [2.11. setup\_per\_cpu\_areas](#211-setup_per_cpu_areas)
  - [2.12. boot\_cpu\_state\_init](#212-boot_cpu_state_init)
  - [2.13. smp\_prepare\_boot\_cpu](#213-smp_prepare_boot_cpu)
- [3. reset\_init](#3-reset_init)
  - [3.1. kernel\_init](#31-kernel_init)
  - [3.2. kthreadd](#32-kthreadd)

-----------------------------------------------------------------------------
#### 1. 内核引导
上一章uboot的代码最后，调用kernel_entry函数，跳转到Linux镜像在内存中的起始地址，此后uboot的使命结束，Linux镜像开始启动。
```c
kernel_entry(0, machid, r2);
```

r2变量保存着uboot环境变量参数gd->bd->bi_boot_params，虽然uboot结束了，但它的数据需要保留并传递给Linux内核，毕竟它也不是一个只启动内核的角色。machid则是机器id。
从vmlinux.lds可知，内核相关启动文件为：
```shell
arch/arm/kernel/head.S
arch/arm/kernel/head-common.S
arch/arm/mm/proc-xxx.S               # such as "proc-arm920.S"
```

- 1）内核引导阶段（汇编代码）

判断是否支持本处理器，判断是否支持本单板，创建页表，使能mmu，跳转到start_kernel。
```c
b. 确定内核是否支持该单板: __lookup_machine_type
c. 建立一级页表: __create_page_tables
d. 设置CPU, 禁止i-cache和d-cache: xxxx_setup (如arm920_setup)
e. 使能mmu: __enable_mmu ---> __turn_mmu_on ---> __mmap_switched
f. 复制数据段, 清除bss段(初始化), 设置栈指针, 保存cpu id到processor_id变量, 保存机器类型id到__machine_arch_type变量, 调用start_kernel: __mmap_switched
```

- 2）内核启动第二阶段

汇编的工作完成后，跳转到start_kernel，这是一个C函数，定义在“init/main.c”，系统初始化由它来完成。承接uboot和内核开头的汇编，start_kernel会先完成这两件事情：
```
a. 输出Linux版本信息: printk(linux_banner)
b. 设置与体系结构相关的环境, 处理uboot传入的参数: setup_arch(&command_line), setup_commandline(command_line). 
    宏MACHINE_START(_type, _name) ===> static const struct machine_desc __mach_desc_##_type, machine_desc的成员之一即boot_params (= gd->bd->bi_boot_params = CONFIG_SYS_SDRAM_BASE + 0x100);
    在BootLoader一章中, 有一个结构体叫struct tag, 它采用模仿链表的方式对uboot参数进行了分类存储, 并且存在了DRAM的CONFIG_SYS_SDRAM_BASE + 0x100地址开始处; 但实际上, tag结构体是linux的一员, uboot之所以使用tag来存储, 就是为了linux能够正确解析.
c. 各种初始化
d. 初始化控制台: console_init
e. 启动init过程: rest_init
```

其中：
```c
#define MACHINE_START(_type, _name) \
static const struct machine_desc __mach_desc_##_type \
__used  \
__attribute_((__section__(".arch.info.init"))) =    \
{   \
    .nr   = MACH_TYPE_##_type,  \
    .name = _name,
    
#define MACHINE_END \
};
```

“.arch.info.init”的内存段用于保存架构相关的初始化信息，宏MACHINE_START已将所有machine_desc结构体关联到此处，采用的是虚拟的地址。在链接脚本vmlinux.lds中有：
```c
...
__arch_info_begin = .;
*(.arch.info.init)
__arch_info_end = .;
```

在head.S的__lookup_machine_type入口中处理它们：
```nasm
3:
    .long .
    .long __arch_info_begin
    .long __arch_info_end
    
__lookup_machine_type:
    /* 令r3 = 3b这个标号的地址(mmu未初始化, 此处为物理地址) */
    adr r3, 3b                          
    /* 以r3为起始存放的值依次赋给r4, r5, r6; r4 ~ r6得到的是虚拟地址 */
    ldmia r3, {r4, r5, r6}              
    /* r3为物理地址, r4为虚拟地址, 做差后得到二者之间的偏移量 */
    sub r3, r3, r4                      
    /* r5加上偏移量, 得到r5(__arch_info_begin)对应的物理地址 */
    add r5, r5, r3                      
    /* r6加上偏移量, 得到r6(__arch_info_end)对应的物理地址 */
    add r6, r6, r3      

1:
    /* r3 = [r5 + MACHINFO_TYPE], 偏移到机器ID定义的位置, 获取机器ID */
    ldr r3, [r5, #MACHINFO_TYPE]
    
    /* kernel_entry(0, machid, r2), r1 = machid; 此处比较r1是否等于r3, 若相等, 则机器ID匹配, 表示内核支持此单板 */
    teq r3, r1                          
    beq 2f
    add r5, r5, #SIZEOF_MACHINE_DESC
    cmp r5, r6
    blo 1b
    mov r5, #0

2:
    mov pc, lr
```

-----------------------------------------------------------------------------
#### 2. start_kernel
将start_kernel函数去掉所有的注释，全部内容如下：
```c
asmlinkage __visible void __init start_kernel(void)
{
    char *command_line;
    char *after_dashes;

    set_task_stack_end_magic(&init_task);
    smp_setup_processor_id();
    debug_objects_early_init();

    boot_init_stack_canary();

    cgroup_init_early();

    local_irq_disable();
    early_boot_irqs_disabled = true;

    boot_cpu_init();
    page_address_init();
    pr_notice("%s", linux_banner);
    setup_arch(&command_line);
    mm_init_cpumask(&init_mm);
    setup_command_line(command_line);
    setup_nr_cpu_ids();
    setup_per_cpu_areas();
    smp_prepare_boot_cpu();

    build_all_zonelists(NULL, NULL);
    page_alloc_init();

    pr_notice("Kernel command line: %s\n", boot_command_line);
    parse_early_param();
    after_dashes = parse_args("Booting kernel",
                  static_command_line, __start___param,
                  __stop___param - __start___param,
                  -1, -1, &unknown_bootoption);
    if (!IS_ERR_OR_NULL(after_dashes))
        parse_args("Setting init args", after_dashes, NULL, 0, -1, -1,
               set_init_arg);

    jump_label_init();

    setup_log_buf(0);
    pidhash_init();
    vfs_caches_init_early();
    sort_main_extable();
    trap_init();
    mm_init();

    sched_init();

    preempt_disable();
    if (WARN(!irqs_disabled(),
         "Interrupts were enabled *very* early, fixing it\n"))
        local_irq_disable();
    idr_init_cache();
    rcu_init();

    trace_init();

    context_tracking_init();
    radix_tree_init();

    early_irq_init();
    init_IRQ();
    tick_init();
    rcu_init_nohz();
    init_timers();
    hrtimers_init();
    softirq_init();
    timekeeping_init();
    time_init();
    sched_clock_postinit();
    perf_event_init();
    profile_init();
    call_function_init();
    WARN(!irqs_disabled(), "Interrupts were enabled early\n");
    early_boot_irqs_disabled = false;
    local_irq_enable();

    kmem_cache_init_late();

    console_init();
    if (panic_later)
        panic("Too many boot %s vars at `%s'", panic_later,
              panic_param);

    lockdep_info();

    locking_selftest();

#ifdef CONFIG_BLK_DEV_INITRD
    if (initrd_start && !initrd_below_start_ok &&
        page_to_pfn(virt_to_page((void *)initrd_start)) < min_low_pfn) {
        pr_crit("initrd overwritten (0x%08lx < 0x%08lx) - disabling it.\n",
            page_to_pfn(virt_to_page((void *)initrd_start)),
            min_low_pfn);
        initrd_start = 0;
    }
#endif

    page_ext_init();
    debug_objects_mem_init();
    kmemleak_init();
    setup_per_cpu_pageset();
    numa_policy_init();
    if (late_time_init)
        late_time_init();
    sched_clock_init();
    calibrate_delay();
    pidmap_init();
    anon_vma_init();
    acpi_early_init();

#ifdef CONFIG_X86
    if (efi_enabled(EFI_RUNTIME_SERVICES))
        efi_enter_virtual_mode();
#endif

#ifdef CONFIG_X86_ESPFIX64
    init_espfix_bsp();
#endif

    thread_info_cache_init();
    cred_init();
    fork_init();
    proc_caches_init();
    buffer_init();
    key_init();
    security_init();
    dbg_late_init();
    vfs_caches_init(totalram_pages);
    signals_init();

    page_writeback_init();
    proc_root_init();
    nsfs_init();
    cpuset_init();
    cgroup_init();
    taskstats_init_early();
    delayacct_init();

    check_bugs();

    acpi_subsystem_init();
    sfi_init_late();

    if (efi_enabled(EFI_RUNTIME_SERVICES)) {
        efi_late_init();
        efi_free_boot_services();
    }

    ftrace_init();

    rest_init();
}
```

下文将基于start_kernel的各个初始化函数，分析各个入口所做的工作。

##### 2.1. set_task_stack_end_magic
    （敬请期待）

##### 2.2. smp_setup_processor_id
    （敬请期待）

##### 2.3. boot_init_stack_canary
    （敬请期待）

##### 2.4. cgroup_init_early
    （敬请期待）

##### 2.5. boot_cpu_init
    （敬请期待）

##### 2.6. page_address_init
    （敬请期待）

##### 2.7. setup_arch
setup_arch的最大作用就是解析uboot传来的tag结构体：
```c
void __init setup_arch(char **cmdline_p)
{
    struct tag *tags = (struct tag *)&init_tags;
    struct machine_desc *mdesc;
    char *from = default_command_line;
    
    setup_processor();
    mdesc = setup_machine(machine_arch_type);
    machine_name = mdesc->name;
    
    ...
    if (mdesc->boot_params)
    {
        /* 将CONFIG_SYS_SDRAM_BASE + 0x100转成虚拟地址后, 将地址交给tags */
        tags = phys_to_virt(mdesc->boot_params);
    }
        
    /* 解析tags内容 */
    if (tags->hdr.tag != ATAG_CORE)
        convert_to_tag_list(tags);           
    ...
    
    if (tags->hdr.tag == ATAG_CORE)
    {
        ...
    }
    
    ...
}
```

##### 2.8. mm_init_cpumask
    （敬请期待）

##### 2.9. setup_command_line
    （敬请期待）

##### 2.10. setup_nr_cpu_ids
    （敬请期待）

##### 2.11. setup_per_cpu_areas
    （敬请期待）

##### 2.12. boot_cpu_state_init
    （敬请期待）

##### 2.13. smp_prepare_boot_cpu
    （敬请期待）

-----------------------------------------------------------------------------
#### 3. reset_init
start_kernel最后一个调用的函数就是reset_init，如果是按照裸核/单片机的写法，一般都会以一个死循环结尾，然后各种要做的工作都在这个循环里面，轮回反复，永无休止，就像拉磨的骡子。但在系统内核中，原本的一个死循环被拆分为多个死循环，每个死循环称为一个进程或线程，各进程/线程共同瓜分CPU的资源和时间，以轮流或抢占的方式一个接一个执行。
reset_init用于创建内核的第一个进程：kernel_init，以及内核线程kthread。
```c
static void noinline __init_refok rest_init(void) __releases(kernel_lock)
{
    int pid;
    
    /*!
     * 内核线程kernel_thread(以下缩进表示上下级调用)
     * 调用kernel_init函数 \
     *      调用prepare_namespace函数 \
     *          调用mount_root函数
     *           (挂载根文件系统, 通过宏__setup("root=", root_dev_setup),
     *           保存uboot命令行传入的"root=/dev/mmcblk0p2"路径到saved_boot_name)
     *      调用init_post函数(执行应用程序, 内核启动完毕) \
     *          run_init_process("/sbin/init");
     *          run_init_process("/etc/init");
     *          run_init_process("/bin/init");
     *          run_init_process("/bin/sh");
     */
    kernel_thread(kernel_init, NULL, CLONE_FS | CLONE_STGHAND);
    numa_default_policy();
    pid = kernel_thread(kthreadd, NULL, CLONE_FS | CLONE_STGHAND);
    kthread_task = find_task_by_pid(pid);
    unlock_kernel();
    
    ...
}
```

##### 3.1. kernel_init
    （敬请期待）

##### 3.2. kthreadd
    （敬请期待）
