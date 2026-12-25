obj-m += KernelModule.0

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
