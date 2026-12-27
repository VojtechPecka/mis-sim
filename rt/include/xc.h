/* Zjednodušená náhrada xc.h pro simulátor: jen registry, které používají projekty MIS */
#ifndef SIM_XC_H
#define SIM_XC_H
#include <stdint.h>
#include <stdbool.h>
#include <proc/p32mk1024mcf100.h>

/* makra a pomůcky z XC32 */
#define __XC32 1
#define __PIC32MK 1
#define Nop() ((void)0)
#define _nop() ((void)0)
#define __delay_ms(x) ((void)0)
extern uint32_t sim_cp0_count;
#define _CP0_GET_COUNT() (sim_cp0_count += 1200u)
#define _CP0_SET_COUNT(x) (sim_cp0_count = (uint32_t)(x))
#define __builtin_get_isr_state() 0u
#define __builtin_set_isr_state(x) ((void)(x))
#define __builtin_enable_interrupts() ((void)0)
#define __builtin_disable_interrupts() ((void)0)
#if defined(__has_include)
#if __has_include("sim_auto.h")
#include "sim_auto.h"
#endif
#endif
#endif
