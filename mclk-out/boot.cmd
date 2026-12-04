setenv kernel_addr_r 0x02000000
setenv ramdisk_addr_r 0x0a000000
setenv fdt_addr_r 0x08000000

setenv dac_addr_r 0x09000000
setenv mclk_addr_r 0x09100000

setenv bootargs "console=ttyS0,1500000n8 rootwait loglevel=7 nozswap nortc tce=UUID=29815126-91dc-45a5-b0b4-a8216f70364b/tce restore=mmcblk1p1/tce"

echo "Loading Tiny Core for ROCK Pi S"

load ${devtype} ${devnum}:1 ${kernel_addr_r} /boot/Image || reset
load ${devtype} ${devnum}:1 ${ramdisk_addr_r} /boot/initramfs.cpio.gz || reset
setenv ramdisk_size ${filesize}

load ${devtype} ${devnum}:1 ${fdt_addr_r} /boot/dtb/rockchip/rk3308-rock-pi-s.dtb || reset

fdt addr ${fdt_addr_r} || reset
fdt resize 0x10000 || reset

echo "Loading DAC overlay"
load ${devtype} ${devnum}:1 ${dac_addr_r} /boot/overlays/dac.dtbo || reset
fdt apply ${dac_addr_r} || reset

echo "Loading MCLK overlay"
load ${devtype} ${devnum}:1 ${mclk_addr_r} /boot/overlays/i2s0-mclk.dtbo || reset
fdt apply ${mclk_addr_r} || reset

echo "Starting Tiny Core"
booti ${kernel_addr_r} ${ramdisk_addr_r}:${ramdisk_size} ${fdt_addr_r}
