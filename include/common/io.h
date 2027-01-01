#ifndef IO_H
#define IO_H

#include <stdarg.h>
#include "common/defs.h"

/* dependency injection, set at runtime in kmain */
void io_set_putc(void (*putc_fn)(char c)); 

void kputc(const char ch);
void kputs(const char* restrict str);
void kprintf(const char* restrict format, ...);

#endif
