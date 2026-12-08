#ifndef MCU_C2000F28003X_SPI_H_
#define MCU_C2000F28003X_SPI_H_

#include "interface_spi.h"
#include "driverlib.h"
#include "device.h"
#include "board.h"

#ifdef ENABLE_SPI

extern spi_obj_t spi_inst[SPI_ID_MAX];

#endif /* ENABLE_SPI */
#endif /* MCU_C2000F28003X_SPI_H_ */
