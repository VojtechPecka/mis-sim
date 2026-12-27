#ifndef SIM_ATTRIBS_H
#define SIM_ATTRIBS_H
#include <xc.h>
#define __ISR(v,ipl) __attribute__((used,export_name("isr_" #v)))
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
