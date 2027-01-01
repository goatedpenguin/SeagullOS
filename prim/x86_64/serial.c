#include "prim/serial.h"

static inline int in_b(uint16_t com_port) {
    uint8_t val;
     __asm__ volatile ("inb %1, %0" : "=a"(val) : "Nd"(com_port));
    return val;
	
}

static inline void out_b(uint8_t val, uint16_t com_port) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(com_port));
}






