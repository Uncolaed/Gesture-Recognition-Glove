/**************************************************/
/**************************************************/
/******** SWC : ADC                  **************/
/******** Date 21 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/
/**************************************************/
#ifndef ADC_PRIVATE_H_
#define ADC_PRIVATE_H_

// ADC Multiplexer Selection Register
#define ADMUX   	*((volatile u8*)0X27)
#define ADMUX_REFS1	7
#define ADMUX_REFS0	6
#define ADMUX_ADLAR 5

//ADC Control and Status Register A
#define ADCSRA  	*((volatile u8*)0X26)

#define ADCSRA_ADEN		7
#define ADCSRA_ADSC		6
#define ADCSRA_ADATE	5
#define ADCSRA_ADIF		4
#define ADCSRA_ADIE		3
#define ADCSRA_ADPS2    2
#define ADCSRA_ADPS1    1
#define ADCSRA_ADPS0    0

#define ADC			*((volatile u16*)0X24)
#define ADCH		*((volatile u8*)0X25)

#define IDLE	1
#define BUSY	2




#endif
