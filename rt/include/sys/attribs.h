#ifndef SIM_ATTRIBS_H
#define SIM_ATTRIBS_H
#define __ISR(v,ipl) __attribute__((used,export_name("isr_" #v)))
#endif
