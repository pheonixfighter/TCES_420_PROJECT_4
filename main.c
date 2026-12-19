/**
 * @file main.c
 * @author Robert Croemr
 * @brief Contains the main code for the LED driver
 * @version 0.1
 * @date 2026-12-17
 * 
 * @copyright Copyright (c) 2026
 * 
 */


#include "common_constants.h"           
#include "device_file.h"
#include <linux/fs.h>
#include <linux/gpio.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>


#define GPIO_LOW 0
#define GPIO_HIGH 1


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("LED GPIO driver");
MODULE_AUTHOR("Robert Cromer");

int LED_driver_init(void);
void LED_driver_exit(void);


int __init LED_driver_init(){

    int result = 0;
    pr_notice("LED GPIO driger: Initializaiont started\n");

    result = gpio_request(GPIO_LED_PIN_NUMBER, "my-led");
    if (result)
        return result;

    result = gpio_direction_output(GPIO_LED_PIN_NUMBER, 0);
    if (result) {
        gpio_free(GPIO_LED_PIN_NUMBER);
        return result;
    }

    result = register_device();
    if(result){
        pr_notice("LED GPIO driver: Failed to register character device");
    }

    return result;
}

void __exit LED_driver_exit(){
    pr_notice("LED GPIO Driver: Exiting\n");
    gpio_set_value_cansleep(GPIO_LED_PIN_NUMBER, GPIO_LOW);
    gpio_free(GPIO_LED_PIN_NUMBER);
}


module_init(LED_driver_init);
module_exit(LED_driver_exit);
