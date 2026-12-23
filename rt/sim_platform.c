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
volatile sim_ifs6_t IFS6bits; volatile sim_iec6_t IEC6bits; volatile uint32_t IEC6CLR, IEC6SET;
volatile sim_ipc54_t IPC54bits;
/* libc */
void *memcpy(void *d, const void *s, size_t n){unsigned char *a=d;const unsigned char *b=s;while(n--)*a++=*b++;return d;}
void *memmove(void *d, const void *s, size_t n){unsigned char *a=d;const unsigned char *b=s;if(a<b){while(n--)*a++=*b++;}else{a+=n;b+=n;while(n--)*--a=*--b;}return d;}
void *memset(void *d, int c, size_t n){unsigned char *a=d;while(n--)*a++=(unsigned char)c;return d;}
size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}
int strcmp(const char *a,const char *b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a-(unsigned char)*b;}
static int fmt(char *o, size_t cap, const char *f, va_list ap){
  size_t n=0;
  #define PUT(c) do{ if(n+1<cap) o[n]=(char)(c); n++; }while(0)
  for(;*f;f++){
    if(*f!='%'){PUT(*f);continue;}
    f++; int zero=0,left=0,w=0; if(*f=='-'){left=1;f++;} if(*f=='0'){zero=1;f++;}
    while(*f>='0'&&*f<='9'){w=w*10+(*f-'0');f++;}
    while(*f=='l'||*f=='h'||*f=='z')f++;
    char tmp[34];int t=0;const char *s=0;
    if(*f=='d'||*f=='i'){long v=va_arg(ap,int);int neg=v<0;unsigned long u=neg?-v:v;do{tmp[t++]='0'+u%10;u/=10;}while(u);if(neg)tmp[t++]='-';}
    else if(*f=='u'){unsigned long u=va_arg(ap,unsigned);do{tmp[t++]='0'+u%10;u/=10;}while(u);}
    else if(*f=='x'||*f=='X'){unsigned long u=va_arg(ap,unsigned);do{int d=u&15;tmp[t++]=d<10?'0'+d:(*f=='x'?'a':'A')+d-10;u>>=4;}while(u);}
    else if(*f=='c'){tmp[t++]=(char)va_arg(ap,int);}
    else if(*f=='s'){s=va_arg(ap,const char*);if(!s)s="(null)";}
    else if(*f=='%'){PUT('%');continue;} else {PUT('%');PUT(*f);continue;}
    int len=s?(int)strlen(s):t; int pad=w>len?w-len:0;
    if(!left&&!zero)while(pad--)PUT(' ');
    if(s){while(*s)PUT(*s++);}
    else{ if(!left&&zero&&t&&tmp[t-1]=='-'){PUT('-');t--;} if(!left&&zero)while(pad--)PUT('0'); while(t)PUT(tmp[--t]); }
    if(left)while(pad--)PUT(' ');
  }
  if(cap)o[n<cap?n:cap-1]=0; return (int)n;
}
int snprintf(char *b,size_t c,const char *f,...){va_list ap;va_start(ap,f);int r=fmt(b,c,f,ap);va_end(ap);return r;}
int sprintf(char *b,const char *f,...){va_list ap;va_start(ap,f);int r=fmt(b,1<<20,f,ap);va_end(ap);return r;}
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
