#ifndef DEFS_H
#define DEFS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Standard x86 COM Port Base I/O Addresses */
#define COM1_PORT 0x3F8
#define COM2_PORT 0x2F8
#define COM3_PORT 0x3E8
#define COM4_PORT 0x2E8

/* Standard COM Port IRQs */
#define COM1_IRQ  4
#define COM2_IRQ  3
#define COM3_IRQ  4
#define COM4_IRQ  3

/* Default Boot Console Port */
#define SERIAL_DEFAULT_PORT COM1_PORT

/* Registers accessible when DLAB = 0 */
#define UART_RBR 0  /* Receiver Buffer Register (Read) */
#define UART_THR 0  /* Transmitter Holding Register (Write) */
#define UART_IER 1  /* Interrupt Enable Register (Read/Write) */

/* Registers accessible when DLAB = 1 (LCR bit 7 set) */
#define UART_DLL 0  /* Divisor Latch Low Byte (Read/Write) */
#define UART_DLH 1  /* Divisor Latch High Byte (Read/Write) */

/* Registers always accessible */
#define UART_IIR 2  /* Interrupt Identification Register (Read) */
#define UART_FCR 2  /* FIFO Control Register (Write) */
#define UART_LCR 3  /* Line Control Register (Read/Write) */
#define UART_MCR 4  /* Modem Control Register (Read/Write) */
#define UART_LSR 5  /* Line Status Register (Read) */
#define UART_MSR 6  /* Modem Status Register (Read) */
#define UART_SCR 7  /* Scratch Register (Read/Write) */

/* Line Control Register (LCR) flags */
#define UART_LCR_8N1        0x03  /* 8 data bits, no parity, 1 stop bit */
#define UART_LCR_DLAB       0x80  /* Divisor Latch Access Bit */

/* Line Status Register (LSR) flags */
#define UART_LSR_DR         0x01  /* Data Ready (RX buffer has data) */
#define UART_LSR_THRE       0x20  /* Transmitter Holding Register Empty (ready to send) */

/* FIFO Control Register (FCR) flags */
#define UART_FCR_ENABLE     0x01  /* Enable FIFOs */
#define UART_FCR_CLEAR_RX   0x02  /* Clear receive FIFO */
#define UART_FCR_CLEAR_TX   0x04  /* Clear transmit FIFO */
#define UART_FCR_TRIGGER_14 0xC0  /* 14-byte interrupt trigger threshold */

/* Modem Control Register (MCR) flags */
#define UART_MCR_DTR        0x01  /* Data Terminal Ready */
#define UART_MCR_RTS        0x02  /* Request To Send */
#define UART_MCR_OUT2       0x08  /* Auxiliary Output 2 (enables IRQs on PC) */
#define UART_MCR_LOOP       0x10  /* Loopback mode (for hardware self-test) */

/* Baud Rate Divisors (based on standard 115200 Hz clock) */
#define UART_BAUD_115200    1
#define UART_BAUD_57600     2
#define UART_BAUD_38400     3
#define UART_BAUD_9600      12


#endif
