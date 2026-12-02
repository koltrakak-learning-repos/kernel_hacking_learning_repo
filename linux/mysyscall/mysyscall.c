#include <linux/kernel.h>
#include <linux/syscalls.h>

SYSCALL_DEFINE0(identity)
{
    printk("Hello, sono kevin e questa è la mia syscall!\n");
    return 0;
}