/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef DAC_H
#define DAC_H

#include <asm-generic/types.h>
#include <linux/i2c.h>

#define PRIMES_DAC0_BASE 0x00
#define PRIMES_DAC1_BASE 0x08
#define PRIMES_DAC_OFF_TX 1
#define PRIMES_DAC_OFF_RX 4
#define PRIMES_DAC_ADDR_SDO 0x26
#define PRIMES_DAC_ADDR_COMMON_CONFIG 0x1f
#define PRIMES_DAC_ADDR_DATA 0x19
#define PRIMES_DAC_ADDR_VOUT_CMP_CONFIG_0 0x03
#define PRIMES_DAC_ADDR_VOUT_CMP_CONFIG_1 0x09
#define PRIMES_DAC_ADDR_VOUT_CMP_CONFIG_2 0x0f
#define PRIMES_DAC_ADDR_VOUT_CMP_CONFIG_3 0x15

#define PRIMES_DAC_CC_VOUT_POWER_UP 0b00
#define PRIMES_DAC_CC_VOUT_POWER_DOWN_10K 0b01
#define PRIMES_DAC_CC_VOUT_POWER_DOWN_100K 0b10
#define PRIMES_DAC_CC_VOUT_POWER_DOWN_Hi_Z 0b11
#define PRIMES_DAC_CC_VOUT_PDN_0(V) (V << 1)
#define PRIMES_DAC_CC_VOUT_PDN_1(V) (V << 4)
#define PRIMES_DAC_CC_VOUT_PDN_2(V) (V << 7)
#define PRIMES_DAC_CC_VOUT_PDN_3(V) (V << 10)
#define PRIMES_DAC_CC_IOUT_PDN_0 (1 << 0)
#define PRIMES_DAC_CC_IOUT_PDN_1 (1 << 3)
#define PRIMES_DAC_CC_IOUT_PDN_2 (1 << 6)
#define PRIMES_DAC_CC_IOUT_PDN_3 (1 << 9)
#define PRIMES_DAC_CC_EN_INT_REF (1 << 12)
#define PRIMES_DAC_CC_EE_READ_ADDR (1 << 13)
#define PRIMES_DAC_CC_DEV_LOCK (1 << 14)
#define PRIMES_DAC_CC_WIN_LATCH_EN (1 << 15)

#define PRIMES_DAC_VCC_VOUT_GAIN_1X_EXTERNAL (0b000 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_1X_VDD (0b001 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_1_5X_INTERNAL (0b010 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_2X_INTERNAL (0b011 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_3X_INTERNAL (0b100 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_4X_INTERNAL (0b101 << 10)
#define PRIMES_DAC_VCC_VOUT_GAIN_MASK (0b111 << 10)

struct primes_dac {
	struct i2c_client *client;
	u8 base;
};

void primes_dac_sdo_en(struct primes_dac *dac);
u16 primes_dac_read_common_config(struct primes_dac *dac);
void primes_dac_write_common_config(struct primes_dac *dac, u16 data);
void primes_dac_write_vout_cmp_config(struct primes_dac *dac, u8 i, u16 data);
u16 primes_dac_read_vout_cmp_config(struct primes_dac *dac, u8 i);
void primes_dac_write_data(struct primes_dac *dac, u8 i, u16 data);
u16 primes_dac_read_data(struct primes_dac *dac, u8 i);

#endif /* DAC_H */
