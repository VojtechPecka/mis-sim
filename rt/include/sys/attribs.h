/* Náhrada sys/attribs.h z XC32 pro simulátor (rozhraní stejné jako v originále, atributy pro MIPS se vynechávají) */
#ifndef SIM_ATTRIBS_H
#define SIM_ATTRIBS_H
#include <xc.h>
#define __section__(n)
#define __unique_section__
#define __ramfunc__ __attribute__((noinline))
#define __longramfunc__ __attribute__((noinline))
#define __longcall__
#define __ISR(v,...) __attribute__((used,export_name("isr_" #v)))
#define __ISR_AT_VECTOR(v,...) __attribute__((used,export_name("isr_" #v)))
#define __ISR_SINGLE__ __attribute__((used,export_name("isr_single")))
#define __ISR_SINGLE() __ISR_SINGLE__
#define __ISR_SINGLE_AT_VECTOR__ __attribute__((used,export_name("isr_single")))
#define __ISR_SINGLE_AT_VECTOR() __ISR_SINGLE_AT_VECTOR__
#define IPL0SOFT 0
#define IPL1SOFT 1
#define IPL2SOFT 2
#define IPL3SOFT 3
#define IPL4SOFT 4
#define IPL5SOFT 5
#define IPL6SOFT 6
#define IPL7SOFT 7
#define IPL0AUTO 0
#define IPL1AUTO 1
#define IPL2AUTO 2
#define IPL3AUTO 3
#define IPL4AUTO 4
#define IPL5AUTO 5
#define IPL6AUTO 6
#define IPL7AUTO 7
#endif
