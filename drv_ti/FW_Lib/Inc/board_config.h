#ifndef BOARD_CONFIG_H_
#define BOARD_CONFIG_H_

#include "interface_i2c.h"
#include "interface_spi.h"
#include "driverlib.h"
#include "board.h"
#include "device.h"

extern i2c_obj_t i2c_inst[I2C_ID_MAX];

extern spi_obj_t spi_inst[SPI_ID_MAX];

#endif /* BOARD_CONFIG_H_ */
