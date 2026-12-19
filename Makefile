TARGET_MODULE=GPIO_LED_Driver

# If we are using the kernel build system
ifneq ($(KERNELRELEASE),)
	obj-m +=$(GPIO_LED_Driver).o
	$(TARGET_MODULE)-y += main.o device_file.o

# If we are gunning without kernel byild system
else
	BUILDSYSTEM_DIR:=/lib/modules/$(shell uname -r)/build
	PWD:=$(shell pwd)

all: 
# run kernel bul=ild system to make moudle
	$(MAKE) -C $(BUILDSYSTEM_DIR) M=$(PWD) modules

clean:
# run kernel build system to cleanup in current directory
	$(MAKE) -C $(BUILDSYSTEM_DIR) M=$(PWD) cleanup

load:
	insmod ./$(TARGET_MODULE).ko

unload: 
	rmmod ./$(TARGET_MODULE).ko

endif