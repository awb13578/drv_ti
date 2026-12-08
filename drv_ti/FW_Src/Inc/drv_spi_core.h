#ifndef DRV_SPI_CORE_H_
#define DRV_SPI_CORE_H_

#include "interface_spi.h"

#ifdef ENABLE_SPI

spi_status_e drv_spi_init(void);
spi_status_e drv_spi_pushTX(uint16_t byte);
/* Returns 0..255 when data is ready, or -1 when the RX buffer is empty. */
int16_t drv_spi_readRX(void);

#endif /* ENABLE_SPI */
#endif /* DRV_SPI_CORE_H_ */
