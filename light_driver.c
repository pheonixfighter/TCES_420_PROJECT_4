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
#define GPIO_LOW 0
#define GPIO_HIGH 1

int __init LED_driver_init(void){



    if(!gpio_is_valid(LED_GPIO_PIN_NUMBER)){
        pr_err("LED GPIO driver: GPIO Pin unavailable \n");
        return -EINVAL;
    }
        
    int ret;

    ret = gpio_request(LED_GPIO_PIN_NUMBER, "GPIO20");
    if (ret){
        pr_err("LED GPIO driver: GPIO pin request failed");
    }

    ret = gpio_direction_output(LED_GPIO_PIN_NUMBER, GPIO_LOW);
    if (ret){
        pr_err("LED driver: failed to set pin value");
        goto release_gpio;
    }


    printk(KERN_INFO"GPIO driver initialized\n");
    // initialize GPIO




    return 0;

    release_gpio:
    gpio_free(LED_GPIO_PIN_NUMBER);


    return -1;

}

void __exit LED_driver_exit(void){
    gpio_set_value_cansleep(LED_GPIO_PIN_NUMBER, GPIO_LOW);
    gpio_free(LED_GPIO_PIN_NUMBER);
}


module_init(LED_driver_init);
module_exit(LED_driver_exit);

MODULE_LICENSE("GPL");
