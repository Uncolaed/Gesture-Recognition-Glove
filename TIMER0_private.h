/**************************************************/
/**************************************************/
/******** SWC :TIMER0                **************/
/******** Date 27 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author :  Nesrin Gamal     **************/
/**************************************************/
/**************************************************/
#ifndef TIMER0_PRIVATE_H
#define TIMER0_PRIVATE_H

#define TCCR0         *((volatile u8*)0x53)
#define TCCR0_WGM00    3
#define TCCR0_WGM01    6
//#define TCCR0_CS00     0
//#define TCCR0_CS01     1
//#define TCCR0_CS02     2

#define TCNT0   *((volatile u8*)0x52)



#define OCR0   *((volatile u8*)0x5C)


#define TIMSK   *((volatile u8*)0x59)
#define TIMSK_TOIE0    0
#define TIMSK_OCIE0    1

#define NO_DIV     1
#define DIV_8      2
#define DIV_64     3
#define DIV_256    4
#define DIV_1024   5

#define  OVF_MOOD  1
#define  CMP_MOOD  2


#endif
