obj-m := primes-bcm2835-unicam.o
primes-bcm2835-unicam-objs := primes-bcm2835-unicam-main.o dac.o

KERNEL_SRC ?= $(KERNEL_PATH)
KERNEL_SRC ?= $(KERNELDIR)
KERNEL_SRC ?= $(SDKTARGETSYSROOT)/usr/src/kernel

PWD := $(CURDIR)

DTS_DIR := overlays
DTS_FILES := \
	$(DTS_DIR)/primes-unicam-cam0-overlay.dts \
	$(DTS_DIR)/primes-unicam-cam1-overlay.dts

DTBO_FILES := $(DTS_FILES:.dts=.dtbo)
DTS_PP_FILES := $(DTS_FILES:.dts=.dts.pp)

DTC ?= dtc
CPP ?= cpp

DTS_INCLUDES := \
	-I$(KERNEL_SRC)/include \
	-I$(KERNEL_SRC)/include/uapi \
	-I$(KERNEL_SRC)/arch/arm64/boot/dts \
	-I$(KERNEL_SRC)/arch/arm64/boot/dts/overlays

all: modules dtbo

modules:
	@test -n "$(KERNEL_SRC)" || (echo "Error: KERNEL_SRC is empty"; exit 1)
	@test -d "$(KERNEL_SRC)" || (echo "Error: Kernel dir not found: $(KERNEL_SRC)"; exit 1)
	$(MAKE) -C $(KERNEL_SRC) M=$(PWD) modules

dtbo: $(DTBO_FILES)

$(DTS_DIR)/%.dtbo: $(DTS_DIR)/%.dts
	@test -d "$(KERNEL_SRC)" || (echo "Error: Kernel dir not found: $(KERNEL_SRC)"; exit 1)
	@test -x "$(DTC)" || command -v "$(DTC)" >/dev/null 2>&1 || (echo "Error: dtc not found: $(DTC)"; exit 1)
	$(CPP) -nostdinc -undef -x assembler-with-cpp $(DTS_INCLUDES) $< > $(DTS_DIR)/$*.dts.pp
	$(DTC) -@ -I dts -O dtb -o $@ $(DTS_DIR)/$*.dts.pp

clean:
	-$(MAKE) -C $(KERNEL_SRC) M=$(PWD) clean
	rm -f $(DTBO_FILES) $(DTS_PP_FILES)

modules_install:
	$(MAKE) -C $(KERNEL_SRC) M=$(PWD) modules_install
