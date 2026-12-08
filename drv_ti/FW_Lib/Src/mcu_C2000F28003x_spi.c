#include "mcu_C2000F28003x_spi.h"
#include <stddef.h>

#ifdef ENABLE_SPI

#define SPI_RX_BUFFER_MASK (SPI_RX_BUFFER_SIZE - 1U)

static volatile uint16_t rx_buffer[SPI_RX_BUFFER_SIZE];
/* Monotonic indices keep all 16 slots usable; 16-bit accesses are atomic on C28x. */
static volatile uint16_t rx_write_index;
static volatile uint16_t rx_read_index;
static volatile uint16_t spi_initialized;

static void mcu_spi_copy_rx_fifo(uint32_t base);

static spi_status_e mcu_spi_init(spi_ctx_t *ctx)
{
    if ((ctx == NULL) || (ctx->hw_cfg.base != SPIA_BASE)) {
        return SPI_STATUS_ERROR;
    }

    spi_initialized = 0U;
    rx_write_index = 0U;
    rx_read_index = 0U;

    /* Board_init() applies the SysConfig pin mux, SPI mode, and FIFO setup. */
    SPI_resetRxFIFO(ctx->hw_cfg.base);
    SPI_resetTxFIFO(ctx->hw_cfg.base);
    /* Override SysConfig's RX-empty threshold to interrupt on each byte. */
    SPI_setFIFOInterruptLevel(ctx->hw_cfg.base, SPI_FIFO_TXEMPTY, SPI_FIFO_RX1);
    SPI_clearInterruptStatus(ctx->hw_cfg.base,
                             SPI_INT_RXFF | SPI_INT_RXFF_OVERFLOW);

    /* SysConfig registers the RX ISR and leaves its PIE vector disabled. */
    SPI_enableInterrupt(ctx->hw_cfg.base, SPI_INT_RXFF);
    Interrupt_enable(INT_SPIA_RX);

    spi_initialized = 1U;
    return SPI_STATUS_OK;
}

static spi_status_e mcu_spi_push_tx(spi_ctx_t *ctx, uint16_t data)
{
    if ((ctx == NULL) || (spi_initialized == 0U)) {
        return SPI_STATUS_ERROR;
    }

    if (SPI_getTxFIFOStatus(ctx->hw_cfg.base) == SPI_FIFO_TXFULL) {
        return SPI_STATUS_BUSY;
    }

    SPI_writeDataNonBlocking(ctx->hw_cfg.base,
                             (uint16_t)((data & 0x00FFU) << 8U));
    return SPI_STATUS_OK;
}

static int16_t mcu_spi_read_rx(spi_ctx_t *ctx)
{
    uint16_t read_index;

    if ((ctx == NULL) || (spi_initialized == 0U)) {
        return -1;
    }

    read_index = rx_read_index;
    if (read_index == rx_write_index) {
        return -1;
    }

    rx_read_index = (uint16_t)(read_index + 1U);
    return (int16_t)rx_buffer[read_index & SPI_RX_BUFFER_MASK];
}

static void mcu_spi_copy_rx_fifo(uint32_t base)
{
    /* Read every pending FIFO word so the hardware FIFO cannot overflow. */
    while (SPI_getRxFIFOStatus(base) != SPI_FIFO_RXEMPTY) {
        uint16_t data = SPI_readDataNonBlocking(base) & 0x00FFU;
        uint16_t write_index = rx_write_index;

        /* Queue this received byte for the next full-duplex SPI byte. */
        SPI_writeDataNonBlocking(base, (uint16_t)(data << 8U));

        if ((uint16_t)(write_index - rx_read_index) < SPI_RX_BUFFER_SIZE) {
            rx_buffer[write_index & SPI_RX_BUFFER_MASK] = data;
            rx_write_index = (uint16_t)(write_index + 1U);
        }
        /* If the software ring is full, discard the newest byte. */
    }

    SPI_clearInterruptStatus(base, SPI_INT_RXFF | SPI_INT_RXFF_OVERFLOW);
}

/* These names match the interrupt callbacks generated for mySPI0. */
__interrupt void INT_mySPI0_RX_ISR(void)
{
    mcu_spi_copy_rx_fifo(SPIA_BASE);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP6);
}

/* SysConfig registers a TX vector too; it remains disabled in this driver. */
__interrupt void INT_mySPI0_TX_ISR(void)
{
    SPI_clearInterruptStatus(SPIA_BASE, SPI_INT_TXFF);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP6);
}

const spi_method_t drv_spi_method = {
    .init   = mcu_spi_init,
    .pushTX = mcu_spi_push_tx,
    .readRX = mcu_spi_read_rx,
};

#endif /* ENABLE_SPI */
