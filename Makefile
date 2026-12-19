TARGET_MODULE=GPIO_LED_Driver
DRIVER_DIRECTORY = LED_driver

# If we are using the kernel build system
ifneq ($(KERNELRELEASE),)
	obj-m +=$(TARGET_MODULE).o
	$(TARGET_MODULE)-y += $(LED_driver)/main.o $(LED_driver)/device_file.o

# If we are gunning without kernel byild system
else
	BUILDSYSTEM_DIR:=/lib/modules/$(shell uname -r)/build
	PWD:=$(shell pwd)

all: GPIO_client_code.c
# run kernel bul=ild system to make moudle
	$(MAKE) -C $(BUILDSYSTEM_DIR) M=$(PWD) modules
	gcc GPIO_client_code.c -o LED_client_program

clean:
# run kernel build system to cleanup in current directory
	$(MAKE) -C $(BUILDSYSTEM_DIR) M=$(PWD) cleanup

load:
	insmod ./$(TARGET_MODULE).ko

unload: 
	rmmod ./$(TARGET_MODULE).ko

endif