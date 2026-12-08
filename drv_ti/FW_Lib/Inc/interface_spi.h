#ifndef INTERFACE_SPI_H_
#define INTERFACE_SPI_H_

#include "_config_lib.h"
#include "drv_config.h"
#include <stdint.h>

#ifdef ENABLE_SPI

#define SPI_RX_BUFFER_SIZE 16U

typedef enum {
    SPI_STATUS_OK = 0,
    SPI_STATUS_ERROR,
    SPI_STATUS_BUSY,
    SPI_STATUS_EMPTY
} spi_status_e;

typedef struct {
    uint32_t base;
} spi_hw_cfg_t;

typedef struct {
    spi_hw_cfg_t hw_cfg;
} spi_ctx_t;

typedef struct {
    spi_status_e (*init)(spi_ctx_t *ctx);
    /* C28x has 16-bit char; use uint16_t and only the low 8 bits for SPI data. */
    spi_status_e (*pushTX)(spi_ctx_t *ctx, uint16_t data);
    int16_t (*readRX)(spi_ctx_t *ctx);
} spi_method_t;

typedef struct {
    spi_ctx_t ctx;
    const spi_method_t *method;
} spi_obj_t;

extern const spi_method_t drv_spi_method;

#endif /* ENABLE_SPI */
#endif /* INTERFACE_SPI_H_ */
