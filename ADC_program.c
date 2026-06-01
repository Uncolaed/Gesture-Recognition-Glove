/**************************************************/
/**************************************************/
/******** SWC : ADC                  **************/
/******** Date 21 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/
/**************************************************/
#include "STD_TYPES.h"
#include"BIT_MATH.h"
#include "ADC_interface.h"
#include"ADC_config.h"
#include "ADC_private.h"

static u16* Global_u16ptr = NULL;
static void(*Global_PtrFunc)(void) = NULL;
static u8 ADC_State = IDLE;

void ADC_voidInit(void)
{
	//INT OPEN OR NOT
	CLR_BIT(ADCSRA,ADCSRA_ADIE);
	// 10 BIT MODE
	CLR_BIT(ADMUX,ADMUX_ADLAR);
	//REF --> AVCC
	SET_BIT(ADMUX,ADMUX_REFS0);
	CLR_BIT(ADMUX,ADMUX_REFS1);
	//PRESCALER -> DIV/128
	SET_BIT(ADCSRA,ADCSRA_ADPS0);
	SET_BIT(ADCSRA,ADCSRA_ADPS1);
	SET_BIT(ADCSRA,ADCSRA_ADPS2);
	//ENABLE
	SET_BIT(ADCSRA,ADCSRA_ADEN);
}

u16 ADC_u16GetChannelReading(u8 Copy_u8ChannelNum)
{
	ADMUX &= 0B11100000;
	ADMUX |= Copy_u8ChannelNum;
	// start conversion
	SET_BIT(ADCSRA,ADCSRA_ADSC);
	//Polling for the flag
	while(GET_BIT(ADCSRA, ADCSRA_ADIF) == 0);
	//clearing of flag
	SET_BIT(ADCSRA,ADCSRA_ADIF);
	return ADC;
}

Std_Err_e ADC_eGetChannelReadingSynch(u8 Copy_u8ChannelNum,u16 *Pu16_Reading)
{
	Std_Err_e Local_e_ErrorState = OK;
	u32 Local_u32Counter = 0;
	if(Pu16_Reading == NULL)
	{
		Local_e_ErrorState = NOT_OK;
	}
	else if(Pu16_Reading != NULL)
	{
		ADMUX &= 0B11100000;
		ADMUX |= Copy_u8ChannelNum;
		// start conversion
		SET_BIT(ADCSRA,ADCSRA_ADSC);

		//Polling for the flag
		while(!GET_BIT(ADCSRA, ADCSRA_ADIF) && (Local_u32Counter<TIME_OUT_CYCLE));
		{
			Local_u32Counter++;
		}
		if(Local_u32Counter == TIME_OUT_CYCLE)
		{
			// set that there is a flag error
			Local_e_ErrorState = TIME_OUT_ERR;
		}
		else
		{
			//clear the flag if everything worked well
			*Pu16_Reading = ADC;
			SET_BIT(ADCSRA,ADCSRA_ADIF);
		}

	}
	return Local_e_ErrorState;

}

Std_Err_e ADC_eGetChannelReadingAsynch(u8 Copy_u8ChannelNum,u16 *Pu16_Reading,void (*PfuncNotification)(void))
{
	Std_Err_e Local_e_ErrorState = OK;
	if(ADC_State == IDLE)
	{
		ADC_State = BUSY;
		if((Pu16_Reading == NULL) && (PfuncNotification == NULL))
		{
			Local_e_ErrorState = NOT_OK;
		}
		else if ((Pu16_Reading != NULL) && (PfuncNotification != NULL))
		{
			// handing the pointers globally to hand them to ISR
			Global_u16ptr = Pu16_Reading;
			Global_PtrFunc = PfuncNotification;
			//set channel
			ADMUX &= 0B11100000;
			ADMUX |= Copy_u8ChannelNum;
			//start Conversation
			SET_BIT(ADCSRA,ADCSRA_ADSC);
			//enable INTRUPT
			CLR_BIT(ADCSRA,ADCSRA_ADIE);
		}
	}
	return Local_e_ErrorState;
}

void __vector__16(void) __attribute__((signal));

void __vector_16(void)
{
	ADC_State = IDLE;
	*Global_u16ptr= ADC;
	Global_PtrFunc();
	CLR_BIT(ADCSRA,ADCSRA_ADIE);
}

