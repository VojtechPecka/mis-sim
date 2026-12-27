/* Zjednodušená náhrada xc.h pro simulátor: jen registry, které používají projekty MIS */
#ifndef SIM_XC_H
#define SIM_XC_H
#include <stdint.h>
#include <stdbool.h>
typedef union { uint32_t w; struct { uint32_t :1; uint32_t TCS:1; uint32_t :1; uint32_t T32:1; uint32_t TCKPS:3; uint32_t TGATE:1; uint32_t :5; uint32_t SIDL:1; uint32_t :1; uint32_t ON:1; }; } sim_t2con_t;
typedef union { uint32_t w; struct { uint32_t OCM:3; uint32_t OCTSEL:1; uint32_t OCFLT:1; uint32_t OC32:1; uint32_t :9; uint32_t ON:1; }; } sim_occon_t;
typedef union { uint32_t w; struct { uint32_t :16; uint32_t OC16IF:1; }; } sim_ifs6_t;
typedef union { uint32_t w; struct { uint32_t :16; uint32_t OC16IE:1; }; } sim_iec6_t;
typedef union { uint32_t w; struct { uint32_t OC16IS:2; uint32_t OC16IP:3; }; } sim_ipc54_t;
extern volatile sim_t2con_t T2CONbits;
#define T2CON T2CONbits.w
extern volatile uint32_t TMR2, PR2;
extern volatile sim_occon_t OC16CONbits;
#define OC16CON OC16CONbits.w
extern volatile uint32_t OC16R, OC16RS;
extern volatile sim_ifs6_t IFS6bits;
#define IFS6 IFS6bits.w
extern volatile sim_iec6_t IEC6bits;
#define IEC6 IEC6bits.w
extern volatile uint32_t IEC6CLR, IEC6SET, IEC6INV, IFS6CLR, IFS6SET, IFS6INV;
extern volatile sim_ipc54_t IPC54bits;
#define _IEC6_OC16IE_MASK 0x10000u
#define _IFS6_OC16IF_MASK 0x10000u
#define _OUTPUT_COMPARE_16_VECTOR 1
#define IPL1SOFT 1
#define IPL2SOFT 2
#define IPL3SOFT 3
#define IPL4SOFT 4
#define IPL5SOFT 5
#define IPL6SOFT 6
#define IPL7SOFT 7
#include <xc_regs.h>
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
