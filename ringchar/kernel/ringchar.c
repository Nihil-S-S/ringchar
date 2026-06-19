#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/device.h>

#define DEVICE_NAME "ringchar"
#define CLASS_NAME  "ringchar"

static dev_t dev_num;
static struct cdev  ring_cdev;
static struct class  *ring_class;
static struct device *ring_device;

static int ring_open(struct inode *inode, struct file *file)
{
    pr_info("ringchar: opened\n");
    return 0;
}

static int ring_release(struct inode *inode, struct file *file)
{
    pr_info("ringchar: closed\n");
    return 0;
}

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = ring_open,
    .release = ring_release,
};
static int __init ringchar_init(void)
{
    alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
    pr_info("ringchar: major=%d\n", MAJOR(dev_num));

    cdev_init(&ring_cdev, &fops);
    cdev_add(&ring_cdev, dev_num, 1);

    ring_class  = class_create(CLASS_NAME);
    ring_device = device_create(ring_class, NULL,
                                dev_num, NULL, DEVICE_NAME);

    pr_info("ringchar: /dev/%s created\n", DEVICE_NAME);
    return 0;
}
static void __exit ringchar_exit(void)
{
    device_destroy(ring_class, dev_num);
    class_destroy(ring_class);
    cdev_del(&ring_cdev);
    unregister_chrdev_region(dev_num, 1);
    pr_info("ringchar: removed\n");
}

module_init(ringchar_init);
module_exit(ringchar_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Nihil S S");
MODULE_DESCRIPTION("Ring buffer character device");