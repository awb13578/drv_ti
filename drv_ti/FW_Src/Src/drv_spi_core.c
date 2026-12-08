#include "drv_spi_core.h"
#include "board_config.h"

#ifdef ENABLE_SPI

static uint16_t spi_inited;

spi_status_e drv_spi_init(void)
{
    spi_obj_t *obj = &spi_inst[SPI_ID_A];

    if ((obj->method == NULL) || (obj->method->init == NULL)) {
        return SPI_STATUS_ERROR;
    }

    spi_inited = 0U;
    if (obj->method->init(&obj->ctx) != SPI_STATUS_OK) {
        return SPI_STATUS_ERROR;
    }

    spi_inited = 1U;
    return SPI_STATUS_OK;
}

spi_status_e drv_spi_pushTX(uint16_t data)
{
    spi_obj_t *obj = &spi_inst[SPI_ID_A];

    if ((spi_inited == 0U) || (obj->method == NULL) ||
        (obj->method->pushTX == NULL)) {
        return SPI_STATUS_ERROR;
    }

    return obj->method->pushTX(&obj->ctx, data);
}

int16_t drv_spi_readRX(void)
{
    spi_obj_t *obj = &spi_inst[SPI_ID_A];

    if ((spi_inited == 0U) || (obj->method == NULL) ||
        (obj->method->readRX == NULL)) {
        return -1;
    }

    return obj->method->readRX(&obj->ctx);
}

#endif /* ENABLE_SPI */
