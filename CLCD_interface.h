/******************************************/
/******** SWC : CLCD          *************/
/******** Date 14 August 2024 *************/
/******** version : 1.0       *************/
/******** Author : Mazen Belal*************/
/******************************************/
/******************************************/

#ifndef CLCD_interface_H_
#define CLCD_interface_H_

#include "STD_TYPES.h"

#define LINE0 0
#define LINE1 1

void CLCD_voidInit(void);

void CLCD_voidSendString(const char* pcString);
void CLCD_voidSendNum(u16 Copy_u16Num);

void CLCD_voidSetPosition(u8 Copy_u8x,u8 Copy_u8y);

void CLCD_voidSendSpecialPattern(u8* Pu8_arr, u8 Copy_u8Block,u8 Copy_u8x,u8 Copy_u8y);

void CLCD_voidClearDisplay(void);



#endif // !CLCD_interface
