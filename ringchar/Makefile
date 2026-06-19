obj-m += ringchar.o

KDIR ?= /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD)/kernel modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD)/kernel clean
