#ifndef SIM_XC_REGS_H
#define SIM_XC_REGS_H
#include <stdint.h>
/* Pomocné registry PIC32MK: zápisy se nikam nepromítají, jen aby šel přeložit kód, který je používá */
typedef union { uint32_t w; struct { uint32_t ON:1; } ; } sim_reg_on_t;
typedef union { uint32_t w; struct { uint32_t RA0:1; uint32_t RA1:1; uint32_t RA2:1; uint32_t RA3:1; uint32_t RA4:1; uint32_t RA5:1; uint32_t RA6:1; uint32_t RA7:1; uint32_t RA8:1; uint32_t RA9:1; uint32_t RA10:1; uint32_t RA11:1; uint32_t RA12:1; uint32_t RA13:1; uint32_t RA14:1; uint32_t RA15:1; }; } sim_portA_t;
typedef union { uint32_t w; struct { uint32_t LATA0:1; uint32_t LATA1:1; uint32_t LATA2:1; uint32_t LATA3:1; uint32_t LATA4:1; uint32_t LATA5:1; uint32_t LATA6:1; uint32_t LATA7:1; uint32_t LATA8:1; uint32_t LATA9:1; uint32_t LATA10:1; uint32_t LATA11:1; uint32_t LATA12:1; uint32_t LATA13:1; uint32_t LATA14:1; uint32_t LATA15:1; }; } sim_latA_t;
typedef union { uint32_t w; struct { uint32_t TRISA0:1; uint32_t TRISA1:1; uint32_t TRISA2:1; uint32_t TRISA3:1; uint32_t TRISA4:1; uint32_t TRISA5:1; uint32_t TRISA6:1; uint32_t TRISA7:1; uint32_t TRISA8:1; uint32_t TRISA9:1; uint32_t TRISA10:1; uint32_t TRISA11:1; uint32_t TRISA12:1; uint32_t TRISA13:1; uint32_t TRISA14:1; uint32_t TRISA15:1; }; } sim_trisA_t;
typedef union { uint32_t w; struct { uint32_t ANSELA0:1; uint32_t ANSELA1:1; uint32_t ANSELA2:1; uint32_t ANSELA3:1; uint32_t ANSELA4:1; uint32_t ANSELA5:1; uint32_t ANSELA6:1; uint32_t ANSELA7:1; uint32_t ANSELA8:1; uint32_t ANSELA9:1; uint32_t ANSELA10:1; uint32_t ANSELA11:1; uint32_t ANSELA12:1; uint32_t ANSELA13:1; uint32_t ANSELA14:1; uint32_t ANSELA15:1; }; } sim_anselA_t;
extern volatile sim_portA_t PORTAbits; extern volatile sim_latA_t LATAbits; extern volatile sim_trisA_t TRISAbits; extern volatile sim_anselA_t ANSELAbits;
#define PORTA PORTAbits.w
#define LATA LATAbits.w
#define TRISA TRISAbits.w
#define ANSELA ANSELAbits.w
extern volatile uint32_t LATACLR, LATASET, LATAINV, TRISACLR, TRISASET, TRISAINV, ANSELACLR, ANSELASET, CNPUA, CNPDA, ODCA;
typedef union { uint32_t w; struct { uint32_t RB0:1; uint32_t RB1:1; uint32_t RB2:1; uint32_t RB3:1; uint32_t RB4:1; uint32_t RB5:1; uint32_t RB6:1; uint32_t RB7:1; uint32_t RB8:1; uint32_t RB9:1; uint32_t RB10:1; uint32_t RB11:1; uint32_t RB12:1; uint32_t RB13:1; uint32_t RB14:1; uint32_t RB15:1; }; } sim_portB_t;
typedef union { uint32_t w; struct { uint32_t LATB0:1; uint32_t LATB1:1; uint32_t LATB2:1; uint32_t LATB3:1; uint32_t LATB4:1; uint32_t LATB5:1; uint32_t LATB6:1; uint32_t LATB7:1; uint32_t LATB8:1; uint32_t LATB9:1; uint32_t LATB10:1; uint32_t LATB11:1; uint32_t LATB12:1; uint32_t LATB13:1; uint32_t LATB14:1; uint32_t LATB15:1; }; } sim_latB_t;
typedef union { uint32_t w; struct { uint32_t TRISB0:1; uint32_t TRISB1:1; uint32_t TRISB2:1; uint32_t TRISB3:1; uint32_t TRISB4:1; uint32_t TRISB5:1; uint32_t TRISB6:1; uint32_t TRISB7:1; uint32_t TRISB8:1; uint32_t TRISB9:1; uint32_t TRISB10:1; uint32_t TRISB11:1; uint32_t TRISB12:1; uint32_t TRISB13:1; uint32_t TRISB14:1; uint32_t TRISB15:1; }; } sim_trisB_t;
typedef union { uint32_t w; struct { uint32_t ANSELB0:1; uint32_t ANSELB1:1; uint32_t ANSELB2:1; uint32_t ANSELB3:1; uint32_t ANSELB4:1; uint32_t ANSELB5:1; uint32_t ANSELB6:1; uint32_t ANSELB7:1; uint32_t ANSELB8:1; uint32_t ANSELB9:1; uint32_t ANSELB10:1; uint32_t ANSELB11:1; uint32_t ANSELB12:1; uint32_t ANSELB13:1; uint32_t ANSELB14:1; uint32_t ANSELB15:1; }; } sim_anselB_t;
extern volatile sim_portB_t PORTBbits; extern volatile sim_latB_t LATBbits; extern volatile sim_trisB_t TRISBbits; extern volatile sim_anselB_t ANSELBbits;
#define PORTB PORTBbits.w
#define LATB LATBbits.w
#define TRISB TRISBbits.w
#define ANSELB ANSELBbits.w
extern volatile uint32_t LATBCLR, LATBSET, LATBINV, TRISBCLR, TRISBSET, TRISBINV, ANSELBCLR, ANSELBSET, CNPUB, CNPDB, ODCB;
typedef union { uint32_t w; struct { uint32_t RC0:1; uint32_t RC1:1; uint32_t RC2:1; uint32_t RC3:1; uint32_t RC4:1; uint32_t RC5:1; uint32_t RC6:1; uint32_t RC7:1; uint32_t RC8:1; uint32_t RC9:1; uint32_t RC10:1; uint32_t RC11:1; uint32_t RC12:1; uint32_t RC13:1; uint32_t RC14:1; uint32_t RC15:1; }; } sim_portC_t;
typedef union { uint32_t w; struct { uint32_t LATC0:1; uint32_t LATC1:1; uint32_t LATC2:1; uint32_t LATC3:1; uint32_t LATC4:1; uint32_t LATC5:1; uint32_t LATC6:1; uint32_t LATC7:1; uint32_t LATC8:1; uint32_t LATC9:1; uint32_t LATC10:1; uint32_t LATC11:1; uint32_t LATC12:1; uint32_t LATC13:1; uint32_t LATC14:1; uint32_t LATC15:1; }; } sim_latC_t;
typedef union { uint32_t w; struct { uint32_t TRISC0:1; uint32_t TRISC1:1; uint32_t TRISC2:1; uint32_t TRISC3:1; uint32_t TRISC4:1; uint32_t TRISC5:1; uint32_t TRISC6:1; uint32_t TRISC7:1; uint32_t TRISC8:1; uint32_t TRISC9:1; uint32_t TRISC10:1; uint32_t TRISC11:1; uint32_t TRISC12:1; uint32_t TRISC13:1; uint32_t TRISC14:1; uint32_t TRISC15:1; }; } sim_trisC_t;
typedef union { uint32_t w; struct { uint32_t ANSELC0:1; uint32_t ANSELC1:1; uint32_t ANSELC2:1; uint32_t ANSELC3:1; uint32_t ANSELC4:1; uint32_t ANSELC5:1; uint32_t ANSELC6:1; uint32_t ANSELC7:1; uint32_t ANSELC8:1; uint32_t ANSELC9:1; uint32_t ANSELC10:1; uint32_t ANSELC11:1; uint32_t ANSELC12:1; uint32_t ANSELC13:1; uint32_t ANSELC14:1; uint32_t ANSELC15:1; }; } sim_anselC_t;
extern volatile sim_portC_t PORTCbits; extern volatile sim_latC_t LATCbits; extern volatile sim_trisC_t TRISCbits; extern volatile sim_anselC_t ANSELCbits;
#define PORTC PORTCbits.w
#define LATC LATCbits.w
#define TRISC TRISCbits.w
#define ANSELC ANSELCbits.w
extern volatile uint32_t LATCCLR, LATCSET, LATCINV, TRISCCLR, TRISCSET, TRISCINV, ANSELCCLR, ANSELCSET, CNPUC, CNPDC, ODCC;
typedef union { uint32_t w; struct { uint32_t RD0:1; uint32_t RD1:1; uint32_t RD2:1; uint32_t RD3:1; uint32_t RD4:1; uint32_t RD5:1; uint32_t RD6:1; uint32_t RD7:1; uint32_t RD8:1; uint32_t RD9:1; uint32_t RD10:1; uint32_t RD11:1; uint32_t RD12:1; uint32_t RD13:1; uint32_t RD14:1; uint32_t RD15:1; }; } sim_portD_t;
typedef union { uint32_t w; struct { uint32_t LATD0:1; uint32_t LATD1:1; uint32_t LATD2:1; uint32_t LATD3:1; uint32_t LATD4:1; uint32_t LATD5:1; uint32_t LATD6:1; uint32_t LATD7:1; uint32_t LATD8:1; uint32_t LATD9:1; uint32_t LATD10:1; uint32_t LATD11:1; uint32_t LATD12:1; uint32_t LATD13:1; uint32_t LATD14:1; uint32_t LATD15:1; }; } sim_latD_t;
typedef union { uint32_t w; struct { uint32_t TRISD0:1; uint32_t TRISD1:1; uint32_t TRISD2:1; uint32_t TRISD3:1; uint32_t TRISD4:1; uint32_t TRISD5:1; uint32_t TRISD6:1; uint32_t TRISD7:1; uint32_t TRISD8:1; uint32_t TRISD9:1; uint32_t TRISD10:1; uint32_t TRISD11:1; uint32_t TRISD12:1; uint32_t TRISD13:1; uint32_t TRISD14:1; uint32_t TRISD15:1; }; } sim_trisD_t;
typedef union { uint32_t w; struct { uint32_t ANSELD0:1; uint32_t ANSELD1:1; uint32_t ANSELD2:1; uint32_t ANSELD3:1; uint32_t ANSELD4:1; uint32_t ANSELD5:1; uint32_t ANSELD6:1; uint32_t ANSELD7:1; uint32_t ANSELD8:1; uint32_t ANSELD9:1; uint32_t ANSELD10:1; uint32_t ANSELD11:1; uint32_t ANSELD12:1; uint32_t ANSELD13:1; uint32_t ANSELD14:1; uint32_t ANSELD15:1; }; } sim_anselD_t;
extern volatile sim_portD_t PORTDbits; extern volatile sim_latD_t LATDbits; extern volatile sim_trisD_t TRISDbits; extern volatile sim_anselD_t ANSELDbits;
#define PORTD PORTDbits.w
#define LATD LATDbits.w
#define TRISD TRISDbits.w
#define ANSELD ANSELDbits.w
extern volatile uint32_t LATDCLR, LATDSET, LATDINV, TRISDCLR, TRISDSET, TRISDINV, ANSELDCLR, ANSELDSET, CNPUD, CNPDD, ODCD;
typedef union { uint32_t w; struct { uint32_t RE0:1; uint32_t RE1:1; uint32_t RE2:1; uint32_t RE3:1; uint32_t RE4:1; uint32_t RE5:1; uint32_t RE6:1; uint32_t RE7:1; uint32_t RE8:1; uint32_t RE9:1; uint32_t RE10:1; uint32_t RE11:1; uint32_t RE12:1; uint32_t RE13:1; uint32_t RE14:1; uint32_t RE15:1; }; } sim_portE_t;
typedef union { uint32_t w; struct { uint32_t LATE0:1; uint32_t LATE1:1; uint32_t LATE2:1; uint32_t LATE3:1; uint32_t LATE4:1; uint32_t LATE5:1; uint32_t LATE6:1; uint32_t LATE7:1; uint32_t LATE8:1; uint32_t LATE9:1; uint32_t LATE10:1; uint32_t LATE11:1; uint32_t LATE12:1; uint32_t LATE13:1; uint32_t LATE14:1; uint32_t LATE15:1; }; } sim_latE_t;
typedef union { uint32_t w; struct { uint32_t TRISE0:1; uint32_t TRISE1:1; uint32_t TRISE2:1; uint32_t TRISE3:1; uint32_t TRISE4:1; uint32_t TRISE5:1; uint32_t TRISE6:1; uint32_t TRISE7:1; uint32_t TRISE8:1; uint32_t TRISE9:1; uint32_t TRISE10:1; uint32_t TRISE11:1; uint32_t TRISE12:1; uint32_t TRISE13:1; uint32_t TRISE14:1; uint32_t TRISE15:1; }; } sim_trisE_t;
typedef union { uint32_t w; struct { uint32_t ANSELE0:1; uint32_t ANSELE1:1; uint32_t ANSELE2:1; uint32_t ANSELE3:1; uint32_t ANSELE4:1; uint32_t ANSELE5:1; uint32_t ANSELE6:1; uint32_t ANSELE7:1; uint32_t ANSELE8:1; uint32_t ANSELE9:1; uint32_t ANSELE10:1; uint32_t ANSELE11:1; uint32_t ANSELE12:1; uint32_t ANSELE13:1; uint32_t ANSELE14:1; uint32_t ANSELE15:1; }; } sim_anselE_t;
extern volatile sim_portE_t PORTEbits; extern volatile sim_latE_t LATEbits; extern volatile sim_trisE_t TRISEbits; extern volatile sim_anselE_t ANSELEbits;
#define PORTE PORTEbits.w
#define LATE LATEbits.w
#define TRISE TRISEbits.w
#define ANSELE ANSELEbits.w
extern volatile uint32_t LATECLR, LATESET, LATEINV, TRISECLR, TRISESET, TRISEINV, ANSELECLR, ANSELESET, CNPUE, CNPDE, ODCE;
typedef union { uint32_t w; struct { uint32_t RF0:1; uint32_t RF1:1; uint32_t RF2:1; uint32_t RF3:1; uint32_t RF4:1; uint32_t RF5:1; uint32_t RF6:1; uint32_t RF7:1; uint32_t RF8:1; uint32_t RF9:1; uint32_t RF10:1; uint32_t RF11:1; uint32_t RF12:1; uint32_t RF13:1; uint32_t RF14:1; uint32_t RF15:1; }; } sim_portF_t;
typedef union { uint32_t w; struct { uint32_t LATF0:1; uint32_t LATF1:1; uint32_t LATF2:1; uint32_t LATF3:1; uint32_t LATF4:1; uint32_t LATF5:1; uint32_t LATF6:1; uint32_t LATF7:1; uint32_t LATF8:1; uint32_t LATF9:1; uint32_t LATF10:1; uint32_t LATF11:1; uint32_t LATF12:1; uint32_t LATF13:1; uint32_t LATF14:1; uint32_t LATF15:1; }; } sim_latF_t;
typedef union { uint32_t w; struct { uint32_t TRISF0:1; uint32_t TRISF1:1; uint32_t TRISF2:1; uint32_t TRISF3:1; uint32_t TRISF4:1; uint32_t TRISF5:1; uint32_t TRISF6:1; uint32_t TRISF7:1; uint32_t TRISF8:1; uint32_t TRISF9:1; uint32_t TRISF10:1; uint32_t TRISF11:1; uint32_t TRISF12:1; uint32_t TRISF13:1; uint32_t TRISF14:1; uint32_t TRISF15:1; }; } sim_trisF_t;
typedef union { uint32_t w; struct { uint32_t ANSELF0:1; uint32_t ANSELF1:1; uint32_t ANSELF2:1; uint32_t ANSELF3:1; uint32_t ANSELF4:1; uint32_t ANSELF5:1; uint32_t ANSELF6:1; uint32_t ANSELF7:1; uint32_t ANSELF8:1; uint32_t ANSELF9:1; uint32_t ANSELF10:1; uint32_t ANSELF11:1; uint32_t ANSELF12:1; uint32_t ANSELF13:1; uint32_t ANSELF14:1; uint32_t ANSELF15:1; }; } sim_anselF_t;
extern volatile sim_portF_t PORTFbits; extern volatile sim_latF_t LATFbits; extern volatile sim_trisF_t TRISFbits; extern volatile sim_anselF_t ANSELFbits;
#define PORTF PORTFbits.w
#define LATF LATFbits.w
#define TRISF TRISFbits.w
#define ANSELF ANSELFbits.w
extern volatile uint32_t LATFCLR, LATFSET, LATFINV, TRISFCLR, TRISFSET, TRISFINV, ANSELFCLR, ANSELFSET, CNPUF, CNPDF, ODCF;
typedef union { uint32_t w; struct { uint32_t RG0:1; uint32_t RG1:1; uint32_t RG2:1; uint32_t RG3:1; uint32_t RG4:1; uint32_t RG5:1; uint32_t RG6:1; uint32_t RG7:1; uint32_t RG8:1; uint32_t RG9:1; uint32_t RG10:1; uint32_t RG11:1; uint32_t RG12:1; uint32_t RG13:1; uint32_t RG14:1; uint32_t RG15:1; }; } sim_portG_t;
typedef union { uint32_t w; struct { uint32_t LATG0:1; uint32_t LATG1:1; uint32_t LATG2:1; uint32_t LATG3:1; uint32_t LATG4:1; uint32_t LATG5:1; uint32_t LATG6:1; uint32_t LATG7:1; uint32_t LATG8:1; uint32_t LATG9:1; uint32_t LATG10:1; uint32_t LATG11:1; uint32_t LATG12:1; uint32_t LATG13:1; uint32_t LATG14:1; uint32_t LATG15:1; }; } sim_latG_t;
typedef union { uint32_t w; struct { uint32_t TRISG0:1; uint32_t TRISG1:1; uint32_t TRISG2:1; uint32_t TRISG3:1; uint32_t TRISG4:1; uint32_t TRISG5:1; uint32_t TRISG6:1; uint32_t TRISG7:1; uint32_t TRISG8:1; uint32_t TRISG9:1; uint32_t TRISG10:1; uint32_t TRISG11:1; uint32_t TRISG12:1; uint32_t TRISG13:1; uint32_t TRISG14:1; uint32_t TRISG15:1; }; } sim_trisG_t;
typedef union { uint32_t w; struct { uint32_t ANSELG0:1; uint32_t ANSELG1:1; uint32_t ANSELG2:1; uint32_t ANSELG3:1; uint32_t ANSELG4:1; uint32_t ANSELG5:1; uint32_t ANSELG6:1; uint32_t ANSELG7:1; uint32_t ANSELG8:1; uint32_t ANSELG9:1; uint32_t ANSELG10:1; uint32_t ANSELG11:1; uint32_t ANSELG12:1; uint32_t ANSELG13:1; uint32_t ANSELG14:1; uint32_t ANSELG15:1; }; } sim_anselG_t;
extern volatile sim_portG_t PORTGbits; extern volatile sim_latG_t LATGbits; extern volatile sim_trisG_t TRISGbits; extern volatile sim_anselG_t ANSELGbits;
#define PORTG PORTGbits.w
#define LATG LATGbits.w
#define TRISG TRISGbits.w
#define ANSELG ANSELGbits.w
extern volatile uint32_t LATGCLR, LATGSET, LATGINV, TRISGCLR, TRISGSET, TRISGINV, ANSELGCLR, ANSELGSET, CNPUG, CNPDG, ODCG;
typedef union { uint32_t w; struct { uint32_t :1; uint32_t TCS:1; uint32_t :1; uint32_t :1; uint32_t TCKPS:2; uint32_t TGATE:1; uint32_t :6; uint32_t SIDL:1; uint32_t :1; uint32_t ON:1; }; } sim_t1con_t;
extern volatile sim_t1con_t T1CONbits; extern volatile uint32_t TMR1, PR1;
#define T1CON T1CONbits.w
typedef union { uint32_t w; struct { uint32_t ICM:3; uint32_t ICBNE:1; uint32_t ICOV:1; uint32_t ICI:2; uint32_t ICTMR:1; uint32_t C32:1; uint32_t FEDGE:1; uint32_t :3; uint32_t SIDL:1; uint32_t :1; uint32_t ON:1; }; } sim_iccon_t;
extern volatile sim_iccon_t IC1CONbits; extern volatile uint32_t IC1BUF;
extern volatile sim_iccon_t IC2CONbits; extern volatile uint32_t IC2BUF;
extern volatile sim_iccon_t IC3CONbits; extern volatile uint32_t IC3BUF;
extern volatile sim_iccon_t IC4CONbits; extern volatile uint32_t IC4BUF;
extern volatile sim_iccon_t IC5CONbits; extern volatile uint32_t IC5BUF;
extern volatile sim_iccon_t IC6CONbits; extern volatile uint32_t IC6BUF;
extern volatile sim_iccon_t IC7CONbits; extern volatile uint32_t IC7BUF;
extern volatile sim_iccon_t IC8CONbits; extern volatile uint32_t IC8BUF;
extern volatile sim_iccon_t IC9CONbits; extern volatile uint32_t IC9BUF;
extern volatile sim_iccon_t IC7CONbits;
#endif
