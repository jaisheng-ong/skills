# Kbuild Makefile for the practice kernel modules (run inside your Linux VM).
# Needs: sudo apt install build-essential linux-headers-$(uname -r)
# Recipe lines MUST start with a TAB.

obj-m += echodev.o

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean

.PHONY: all clean
