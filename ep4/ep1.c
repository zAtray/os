#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("student");
MODULE_DESCRIPTION("Addition Module");

static int a = 0;
static int b = 0;

module_param(a, int, 0644);
module_param(b, int, 0644);

static int __init ep1_init(void)
{
    printk(KERN_INFO "EP1 Module Loaded!\n");
    printk(KERN_INFO "a = %d\n", a);
    printk(KERN_INFO "b = %d\n", b);
    printk(KERN_INFO "Result = %d\n", a + b);

    return 0;
}

static void __exit ep1_exit(void)
{
    printk(KERN_INFO "EP1 Module Removed!\n");
}

module_init(ep1_init);
module_exit(ep1_exit);
