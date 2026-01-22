#ifndef UART_H
#define UART_H



#define UART_BASE 0x09000000

/* Data Register (UARTDR)
 * Read  : receive data
 * Write : transmit data
 * Offset: 0x00
 */
#define UARTDR_OFFSET        0x00

/* Receive Status / Error Clear Register (UARTRSR / UARTECR)
 * Read  : error status
 * Write : clear framing, parity, break, overrun errors
 * Offset: 0x04
 */
#define UARTRSR_OFFSET       0x04

/* Flag Register (UARTFR)
 * Indicates FIFO status and modem signals
 * Offset: 0x18
 */
#define UARTFR_OFFSET        0x18

/* IrDA Low-Power Counter Register (UARTILPR)
 * Used for IrDA mode baud generation
 * Offset: 0x20
 */
#define UARTILPR_OFFSET      0x20

/* Integer Baud Rate Divider Register (UARTIBRD)
 * Sets integer part of baud rate divisor
 * Offset: 0x24
 */
#define UARTIBRD_OFFSET      0x24

/* Fractional Baud Rate Divider Register (UARTFBRD)
 * Sets fractional part of baud rate divisor
 * Offset: 0x28
 */
#define UARTFBRD_OFFSET      0x28

/* Line Control Register (UARTLCR_H)
 * Controls word length, parity, FIFO enable
 * Offset: 0x2C
 */
#define UARTLCR_H_OFFSET     0x2C

/* Control Register (UARTCR)
 * Enables UART, TX, RX and modem control
 * Offset: 0x30
 */
#define UARTCR_OFFSET        0x30

/* Interrupt FIFO Level Select Register (UARTIFLS)
 * Selects FIFO interrupt trigger levels
 * Offset: 0x34
 */
#define UARTIFLS_OFFSET      0x34

/* Interrupt Mask Set/Clear Register (UARTIMSC)
 * Enables or masks UART interrupts
 * Offset: 0x38
 */
#define UARTIMSC_OFFSET      0x38

/* Raw Interrupt Status Register (UARTRIS)
 * Shows interrupt status before masking
 * Offset: 0x3C
 */
#define UARTRIS_OFFSET       0x3C

/* Masked Interrupt Status Register (UARTMIS)
 * Shows interrupt status after masking
 * Offset: 0x40
 */
#define UARTMIS_OFFSET       0x40

/* Interrupt Clear Register (UARTICR)
 * Clears asserted interrupt sources
 * Offset: 0x44
 */
#define UARTICR_OFFSET       0x44

/* DMA Control Register (UARTDMACR)
 * Enables DMA for transmit/receive
 * Offset: 0x48
 */
#define UARTDMACR_OFFSET     0x48



static inline void uart_put(char c)
{
    while (*(volatile unsigned int *)(UART_BASE + UARTFR_OFFSET) & (1 << 5))
        ;

    *(volatile unsigned int *)(UART_BASE + UARTDR_OFFSET) = c;
}



static void print(char *str){

    if (!str)
        return;
    while (*str){
        uart_put(*str++);
    };

};


#endif