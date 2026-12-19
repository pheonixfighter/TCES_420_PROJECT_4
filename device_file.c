/**
 * @file light_driver.c
 * @author Robert Cromer  
 * @brief This file contains the code for a GPIO-based LED driver
 * @version 0.1
 * @date 2026-12-16
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "device_file.h"
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/gpio.h>
#include <linux/printk.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

#define GPIO_LED_PIN_NUMBER 589

dev_t dev_number = 0;
static char driver_name[] = "LED-GPIO-Driver";
static char driver_class_name[] = "LED-GPIO-Driver-class";
struct cdev g_cdev = {};
static struct class * g_class = NULL;
static struct device *g_device = NULL;

static ssize_t device_file_read(struct file *file_ptr, char __user *user_buffer,
				size_t count, loff_t *position)
{
	char state[2];

	state[0] = gpio_get_value_cansleep(GPIO_LED_PIN_NUMBER) ? '1' : '0';
	state[1] = '\n';

	return simple_read_from_buffer(user_buffer, count, position, state, sizeof(state));
}

static ssize_t device_file_write(struct file * file_ptr, const char __user *user_buffer, size_t count, loff_t* position){
    char cmd;
    if (get_user(cmd, user_buffer)){
        return -EFAULT;
    }

    if (count == 0) return 0;

    if (cmd == '1'){
        gpio_set_value_cansleep(GPIO_LED_PIN_NUMBER, 1);        
    } else {
        gpio_set_value_cansleep(GPIO_LED_PIN_NUMBER, 0);
    }

    return count;
}

static const struct file_operations GPIO_LED_driver_fops = {
    .owner = THIS_MODULE,
    .read = device_file_read,
    .write = device_file_write,
};



int register_device(void){
    int result = 0;

    pr_notice("LED GPIO driver: regiser_device() is called\n");

    unsigned int base_minor = 0;
    unsigned int minor_count_required = 1; // we only want one device
    result = alloc_chrdev_region(&dev_number, base_minor, minor_count_required, driver_name);
    if (result){
        pr_err("%s: alloc_chrdev_region failed: %d\n", driver_name, result);
        goto err_out;
    }


    cdev_init(&g_cdev, &GPIO_LED_driver_fops);
    g_cdev.owner = THIS_MODULE;
    result = cdev_add(&g_cdev, dev_number, minor_count_required);
    if (result){
        pr_err("%s: cdev_add failed: %d\n", driver_name, result);
        goto err_unregister_chrdev_region;
    }

    g_class = class_create(driver_class_name);
    if (IS_ERR(g_class)){
        result = PTR_ERR(g_class);
        pr_err("%s: class_created failed: %d\n", driver_name, result);
        goto err_cdev_del;
    }

    g_device = device_create(g_class, NULL, dev_number, NULL, "%s", driver_name);
    if(IS_ERR(g_device)){
        result = PTR_ERR(g_device);
        pr_err("%s: device_create failed: %d\n", driver_name, result);
        goto err_class_destroy;
    }


    return 0;


err_class_destroy:
    if(!IS_ERR_OR_NULL(g_class)){
        class_destroy(g_class);
        g_class = NULL;
    }


err_cdev_del:
    cdev_del(&g_cdev);

err_unregister_chrdev_region:
    if (dev_number){
        unsigned minor_count_allocated = 1;
        unregister_chrdev_region(dev_number, minor_count_allocated);
        dev_number = 0;
    }

err_out:
    return result;

}

void unregister_device(){
    pr_notice("%s: unregister_device is called\n", driver_name);

    if (!IS_ERR_OR_NULL(g_device)){
        device_destroy(g_class, dev_number);
        g_device = NULL;
    }

    if (!IS_ERR_OR_NULL(g_class)){
        class_destroy(g_class);
        g_class = NULL;
    }

    cdev_del(&g_cdev);

    if (dev_number){
        unsigned minor_count_allocated = 1;
        unregister_chrdev_region(dev_number, minor_count_allocated);
    }
    pr_info("%s: Unregistered:)\n", driver_name);
}