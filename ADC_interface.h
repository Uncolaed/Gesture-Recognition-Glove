/**************************************************/
/**************************************************/
/******** SWC : ADC                  **************/
/******** Date 21 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/
/**************************************************/
#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_


void ADC_voidInit(void);

u16 ADC_u16GetChannelReading(u8 Copy_u8ChannelNum);

Std_Err_e ADC_eGetChannelReadingSynch(u8 Copy_u8ChannelNum,u16 *Pu16_Reading);

Std_Err_e ADC_eGetChannelReadingAsynch(u8 Copy_u8ChannelNum,u16 *Pu16_Reading,void (*PfuncNotification)(void));





#endif
