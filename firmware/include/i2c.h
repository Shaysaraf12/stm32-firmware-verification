/* I2C1 driver (PB6 = SCL, PB7 = SDA), polling, 100 kHz */
#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void i2c_init(void);

/* Read one register from an I2C device. Returns 1 on success, 0 on error (NACK or timeout). */
int i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t *value);

#endif /* I2C_H */
