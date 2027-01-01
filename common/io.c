
#include "prim/serial.h"
#include "common/io.h"
#include "common/defs.h"
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

static void (*put_char)(char c);

static void uart_send_int(uint64_t num, unsigned int base) {
    int dig_buf[20];
    int idx = 20;
    do {
        dig_buf[--idx] = "0123456789abcdef"[num % base];
        num /= base;
    } while (num > 0);

    for (int i = idx; i < 20; i++) {
        kputc((char)dig_buf[i] + '0');
    }
}

void io_set_putc(void (*putc_fn)(char c)) {
    put_char = putc_fn;
}

void kputc(const char ch) {
    put_char(ch);
}

void kputs(const char* restrict str) {
    while (*str) {
        kputc(*str++);
    } 
}

void kprintf(const char* restrict format, ...) {
    va_list args;
    va_start(args, format);
    
    while (*format) {
        if (*format != '%') {
            kputc(*format++);
            continue;
        }

        format++;

        bool is_long = false;
        if (*format == 'l') {
            is_long = true;
            format++;
        }

        if (*format == '\0')
            break;

        switch(*format) {
            case 's': {
                const char* str = va_arg(args, char*);
                if (str)
                    kputs(str);
                else
                    kputs("(null)");
                break;
            }
            case 'c':
                kputc((char)va_arg(args, int));    
                break;
            case 'd': {
                long num;
                if (is_long) {
                    num = va_arg(args, long);
                } else {
                    num = va_arg(args, int);
                }
                uint64_t n = (uint64_t)num;
                if (num < 0) {
                    kputc('-');
                    n = -n;
                }
                uart_send_int(n, 10);    
                break;
            }
            case 'u':
                if (is_long) {
                    uart_send_int(va_arg(args, unsigned long), 10);
                } else {
                    uart_send_int(va_arg(args, unsigned int), 10);
                }
                break;
            case 'x':
                if (is_long) {
                    uart_send_int(va_arg(args, unsigned long), 16);
                } else {
                    uart_send_int(va_arg(args, unsigned int), 16);
                }
                break;
            case 'p': {
                void* addr = va_arg(args, void *);
                kputs("0x");
                uart_send_int((uintptr_t)addr, 16);
                break;
            }
            case '%':
                kputc('%');    
                break;
            default:
                kputc('%');
                kputc(*format); 
                break;
        }
        format++;
    } 

    va_end(args);
}