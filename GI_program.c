/**************************************************/
/**************************************************/
/******** SWC : GI                   **************/
/******** Date 21 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author : Nesrin Gamal      **************/
/**************************************************/
/**************************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "GI_interface.h"
#include "GI_private.h"
void GI_voidEnable(void)
{
	
	SET_BIT(SREG,GIE);
		
}
void GI_voidDisable(void)
{
	
	GET_BIT(SREG,GIE);//in atmega 32 getting the bit sets it to 0;
	
}
