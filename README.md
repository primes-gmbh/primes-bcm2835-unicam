# primes-bcm2835-unicam

An out-of-tree Linux kernel driver for the BCM2835/BCM2711 Unicam CSI-2
receiver, adapted to capture raw data from a PRIMES FPGA-based sensor
front-end instead of a conventional image sensor.

It is derived from the upstream
[`bcm2835-unicam`](https://github.com/torvalds/linux/blob/master/drivers/media/platform/broadcom/bcm2835-unicam.c)
driver, with the V4L2 video capture pipeline replaced by an IIO buffered
input.

## Build

```
make KERNEL_SRC=<path to configured kernel source tree>
```

This builds the kernel module (`primes-bcm2835-unicam.ko`) and the device
tree overlays below.

```
make modules_install KERNEL_SRC=<path to configured kernel source tree>
```

## Device tree overlays

See the [`overlays`](overlays) folder for the CSI0/CSI1 overlay sources.
Each overlay binds the driver to a Unicam peripheral instance, the FPGA SPI
manager, and the FPGA's I2C configuration/amplifier interfaces.

## Sysfs interface

The driver exposes an IIO device (`primes-iio-dev`) with a buffered input
channel plus a set of read/write attributes for FPGA sensor timing, DAC
channels, and amplifier gain/TIA control.

## License

This driver is licensed under the GNU General Public License v2.0-only (see
[`LICENSE`](LICENSE)), as required by its upstream origin in the Linux
kernel's `bcm2835-unicam` driver.
