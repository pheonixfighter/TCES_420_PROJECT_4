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

#define GPIO_LED_PIN_NUMBER 20

dev_t dev_number = {};
static char driver_name[] = "LED-GPIO-Driver";
static char driver_class_name[] = "LED-GPIO-Driver-class";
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

    if (cmd == '1'){
        gpio_set_value_cansleep(GPIO_LED_PIN_NUMBER, 1);        
    } else {
        gpio_set_value_cansleep(GPIO_LED_PIN_NUMBER, 0);
    }
}

static const struct file_operations simple_driver_fops = {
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

    
    return 0;



err_out:
    return result;

}