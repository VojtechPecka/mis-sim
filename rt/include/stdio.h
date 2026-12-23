#ifndef SIM_STDIO_H
#define SIM_STDIO_H
#include <stddef.h>
int sprintf(char *buf, const char *fmt, ...);
int snprintf(char *buf, size_t n, const char *fmt, ...);
#endif
