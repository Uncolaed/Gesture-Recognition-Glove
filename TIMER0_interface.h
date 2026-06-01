/**************************************************/
/**************************************************/
/******** SWC :TIMER0                **************/
/******** Date 27 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author :  Nesrin Gamal     **************/
/**************************************************/
/**************************************************/
#ifndef TIMER0_INTERFACE_H_
#define TIMER0_INTERFACE_H_



void TIMER0_voidInit(void);
void TIMER0_voidSetPreLoad(u8 Copy_u8Ticks);
void TIMER0_voidSetCmpMatchValue(u8 Copy_u8Ticks);
Std_Err_e TIMER0_e_SetCallBackCMP(void(*ptrFunc)(void));
Std_Err_e TIMER0_e_SetCallBackOVF(void(*ptrFunc)(void));


#endif
