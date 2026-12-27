/* Náhrada knihovny platformMISLib.X.a pro simulátor (WebAssembly) */
#include <xc.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdbool.h>
#include "platformMIS32mk.h"
#include "messengerMIS.h"
#define IMP(n) __attribute__((import_module("env"),import_name(n)))
IMP("hw_in") int hw_in(int id);
IMP("hw_out") void hw_out(int id, int v);
IMP("hw_msg") int hw_msg(int kind, const void *a, const void *b);
/* registry */
volatile sim_t2con_t T2CONbits; volatile uint32_t TMR2, PR2;
volatile sim_occon_t OC16CONbits; volatile uint32_t OC16R, OC16RS;
volatile sim_ifs6_t IFS6bits; volatile sim_iec6_t IEC6bits; volatile uint32_t IEC6CLR, IEC6SET, IEC6INV, IFS6CLR, IFS6SET, IFS6INV;
volatile sim_ipc54_t IPC54bits;
/* vstupy */
#define IN(name,id) bool name(void){return hw_in(id)!=0;}
IN(getButtonS1,1) IN(getButtonS2,2) IN(getButtonS3,3) IN(getButtonS4,4) IN(getButtonS5,5) IN(getButtonS6,6) IN(getButtonS7,7) IN(getButtonS8,8)
IN(getCoderChannelA,10) IN(getCoderChannelB,11) IN(getCoderButtonSw,12)
IN(isUserMode,30) IN(isAutoMode,31) IN(getIrcChannelBValue,40) IN(getPwmOutputValue,41)
IN(getConverterVlegErrorFlag,50) IN(getConverterUlegErrorFlag,51) IN(getConverterWlegErrorFlag,52) IN(getConverterError,53) IN(getLedPulseActive,54)
signed short getPotentiometerValue(void){return (signed short)hw_in(20);}
signed short getAdc1Value(void){return (signed short)hw_in(21);}
unsigned getPlatformDepVersion(void){return 1;} unsigned getPlatformDepDate(void){return 0;}
bool is1ms(void){return true;}
/* výstupy */
#define OUT(name,id) void name(bool v){hw_out(id,v?1:0);}
OUT(setLedV1,101) OUT(setLedV2,102) OUT(setLedV3,103) OUT(setLedV4,104) OUT(setLedV5,105) OUT(setLedV6,106) OUT(setLedV7,107) OUT(setLedV8,108)
OUT(setLedV13,113) OUT(setLedV14,114) OUT(setLedV15,115) OUT(setLedV16,116) OUT(setLedV17,117) OUT(setLedV18,118)
OUT(setLedV19,119) OUT(setLedV20,120) OUT(setLedV21,121) OUT(setLedV22,122) OUT(setLedV23,123) OUT(setLedV24,124)
OUT(setCoderLedHL,134) OUT(setCoderLedA,132) OUT(setCoderLedB,133) OUT(setCoderLedLL,131)
OUT(setFpgaLedV1,201) OUT(setFpgaLedV2,202) OUT(setFpgaLedV3,203) OUT(setFpgaLedV4,204) OUT(setFpgaLedV5,205) OUT(setFpgaLedV6,206)
OUT(setFpgaLedV7,207) OUT(setFpgaLedV8,208) OUT(setFpgaLedV9,209) OUT(setFpgaLedV10,210) OUT(setFpgaLedV11,211) OUT(setFpgaLedV12,212)
void setFpgaVxValue(unsigned short v){hw_out(300,v);}
OUT(setSimulatorOn,310) OUT(setSimulatorDir,311) OUT(setSimulatorUp,312) OUT(setSimulatorDown,313)
void setAdcTrigger(int us){hw_out(320,us);}
void setComparator1HighLimit(signed short v){hw_out(321,v);} void setComparator1LowLimit(signed short v){hw_out(322,v);}
OUT(setConverterUlegErrorFlag,323) OUT(setConverterVlegErrorFlag,324) OUT(setConverterWlegErrorFlag,325) OUT(setConverterError,326)
void setEnableConverter(void){hw_out(330,1);} void setDisableConverter(void){hw_out(330,0);}
void setTestPinIRCAasPwmOutput(void){hw_out(340,1);} void setTestPinIRCAasIrcOutput(void){hw_out(340,0);}
OUT(setLedPulseActive,350)
void configCPU32mk(void){} void configPlatformAutoMode(void){} void configPlatformUserMode(void){} void runPlatform(void){}
/* messenger */
void initSendGetMessageUART(void){} bool sendMessageUART(unsigned char *m,bool r){(void)m;(void)r;return true;} bool getMessageUART(unsigned char *m,bool r){(void)m;(void)r;return false;}
void sendCharUart(void){} void sendCharUARTn3(void){}
void initSendGetMessageUSB(void){hw_msg(0,0,0);}
bool sendMessageUSB(unsigned char *m,bool r){(void)r;return hw_msg(1,m,0)!=0;}
bool getMessageUSB(unsigned char *m,bool r){(void)r;return hw_msg(2,m,0)!=0;}
void initSendGetMessageFRAM(void){} bool sendMessageFRAM(unsigned char *m,unsigned a,unsigned l,bool r){(void)m;(void)a;(void)l;(void)r;return true;}
bool getMessageFRAM(unsigned char *m,unsigned a,unsigned l,bool r){(void)m;(void)a;(void)l;(void)r;return false;}
void integerToBytes(const signed short v,unsigned char o[]){o[0]=(unsigned char)(v&0xFF);o[1]=(unsigned char)((v>>8)&0xFF);}
signed short bytesToInteger(const unsigned char r[]){return (signed short)(r[0]|(r[1]<<8));}
void floatToBytes(const float f,unsigned char o[]){union{float f;unsigned char b[4];}u;u.f=f;for(int i=0;i<4;i++)o[i]=u.b[i];}
float bytesToFloat(const unsigned char r[]){union{float f;unsigned char b[4];}u;for(int i=0;i<4;i++)u.b[i]=r[i];return u.f;}
bool sendTableTerminalMessageUART(char *c,char *t){(void)c;(void)t;return true;}
bool sendTableTerminalMessageUSB(char *c,char *t){return hw_msg(3,c,t)!=0;}
bool sendTextTerminalMessageUART(char *t){(void)t;return true;}
bool sendTextTerminalMessageUSB(char *t){return hw_msg(4,t,0)!=0;}
/* vstupní body simulátoru */
__attribute__((export_name("sim_init"))) void sim_init(void){configApplication();}
__attribute__((export_name("sim_tick"))) void sim_tick(void){runApplication();}
