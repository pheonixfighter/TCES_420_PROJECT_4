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

#include <linux/gpio.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>


#define LED_GPIO_PIN_NUMBER 20

int __init LED_driver_init(void){
    if(gpio_is_valid(20)){

        // initialize GPIO
    } else{
        return -EINVAL;
    }
    return 0;
}



