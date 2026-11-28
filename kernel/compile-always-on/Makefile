KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

obj-m += snd-soc-rockchip-i2s-tdm.o
snd-soc-rockchip-i2s-tdm-y := rockchip_i2s_tdm.o

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

install:
	$(MAKE) -C $(KDIR) M=$(PWD) modules_install
	/sbin/depmod -a
