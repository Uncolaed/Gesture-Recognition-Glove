/**************************************************/
/**************************************************/
/******** SWC :TIMER0                **************/
/******** Date 27 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author :  Nesrin Gamal     **************/
/**************************************************/
/**************************************************/
#include "STD_TYPES.h"
#include"BIT_MATH.h"
#include "TIMER0_interface.h"
#include "TIMER0_private.h"
#include "TIMER0_config.h"

static void(*GlobalOvfpPtr)(void)=NULL;
static void(*GlobalCmpPtr)(void)=NULL;

void TIMER0_voidInit(void)
{
	//TIMER MOOD
#if TIMER_MOOD==OVF_MOOD
	CLR_BIT(TCCR0,TCCR0_WGM00);
	CLR_BIT(TCCR0,TCCR0_WGM01);
#elif TIMER_MOOD==CMP_MOOD
	CLR_BIT(TCCR0,TCCR0_WGM00);
	SET_BIT(TCCR0,TCCR0_WGM01);
#else
#error ("Wrong Timer Mode")
#endif
	//INT SRC FOR REQ MOOD
#if INT_SRC==CMP_MOOD
	SET_BIT(TIMSK,TIMSK_OCIE0);
#elif INT_SRC==OVF_MOOD
	SET_BIT(TIMSK,TIMSK_TOIE0);
#else
#error ("Wrong Timer Int Mode")
#endif
	//PRESCALER
#if  PRE_SCALER==NO_DIV
	TCCR0&=0b11111000;
	TCCR0|=NO_DIV;
#elif PRE_SCALER==DIV_8
	TCCR0&=0b11111000;
	TCCR0|=DIV_8;
#elif PRE_SCALER==DIV_64
	TCCR0&=0b11111000;
	TCCR0|=DIV_64;
#elif PRE_SCALER==DIV_256
	TCCR0&=0b11111000;
	TCCR0|=DIV_256;
#elif PRE_SCALER==DIV_1024
	TCCR0&=0b11111000;
	TCCR0|=DIV_1024;
#else
#error ("Wrong  Prescaler")

#endif


}
void TIMER0_voidSetPreLoad(u8 Copy_u8Ticks)
{
	TCNT0=Copy_u8Ticks;
}
void TIMER0_voidSetCmpMatchValue(u8 Copy_u8Ticks)
{
OCR0=Copy_u8Ticks;
}
Std_Err_e TIMER0_e_SetCallBackCMP(void(*ptrFunc)(void))
{
	Std_Err_e Local_e_ErrorState= OK;
	if(ptrFunc !=NULL)
	{
		GlobalCmpPtr=ptrFunc;
	}
	else
	{
		Local_e_ErrorState= NOT_OK;
	}
return Local_e_ErrorState;
}
Std_Err_e TIMER0_e_SetCallBackOVF(void(*ptrFunc)(void))
{
	Std_Err_e Local_e_ErrorState= OK;
		if(ptrFunc !=NULL)
		{
			GlobalOvfpPtr=ptrFunc;
		}
		else
		{
			Local_e_ErrorState= NOT_OK;
		}
	return Local_e_ErrorState;
}
void __vector_11(void) __attribute__((signal));
void __vector_11(void)
{
	GlobalOvfpPtr();
}
void __vector_10(void) __attribute__((signal));
void __vector_10(void)
{
	GlobalCmpPtr();
}




