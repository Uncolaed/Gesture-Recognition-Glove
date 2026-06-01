/******************************************/
/******** SWC : CLCD          *************/
/******** Date 14 August 2024 *************/
/******** version : 1.0       *************/
/******** Author : Mazen Belal*************/
/******************************************/
/******************************************/
#include<util/delay.h>
//
#include"STD_TYPES.h"
#include"BIT_MATH.h"

// DIO
#include"DIO_interface.h"

#include"CLCD_interface.h"
#include"CLCD_config.h"
#include"CLCD_private.h"



static void CLCD_voidSendCommand(u8 Copy_u8Command)
{
	// set RS ->0 and RW ->0
	DIO_voidSetPinVal(CTRL_PORT, RS, PIN_LOW);
	DIO_voidSetPinVal(CTRL_PORT, RW, PIN_LOW);
	// set command to data port
	DIO_voidSetPortVal(DATA_PORT, Copy_u8Command);
	//set enable pulse
	DIO_voidSetPinVal(CTRL_PORT, EN, PIN_HIGH);
	_delay_ms(1);
	DIO_voidSetPinVal(CTRL_PORT, EN, PIN_LOW);

}


static void CLCD_voidSendDaTa(u8 Copy_u8Data)
{
	// set RS->1 and RW ->0
	DIO_voidSetPinVal(CTRL_PORT, RS, PIN_HIGH);
	DIO_voidSetPinVal(CTRL_PORT, RW, PIN_LOW);
	// set command to data port
	DIO_voidSetPortVal(DATA_PORT, Copy_u8Data);
	//set enable pulse
	DIO_voidSetPinVal(CTRL_PORT, EN, PIN_HIGH);
	_delay_ms(1);
	DIO_voidSetPinVal(CTRL_PORT, EN, PIN_LOW);
}

void CLCD_voidInit(void)
{
	_delay_ms(40);
	CLCD_voidSendCommand(FUNCTION_SET);
	_delay_ms(1);
	CLCD_voidSendCommand(DISPLAY_CTRL);
	_delay_ms(1);
	CLCD_voidSendCommand(1);
	_delay_ms(2);

	DIO_voidSetPortDir(DATA_PORT, PORT_OUT);
	DIO_voidSetPinDir(CTRL_PORT, PIN0, PIN_OUT);
	DIO_voidSetPinDir(CTRL_PORT, PIN1, PIN_OUT);
	DIO_voidSetPinDir(CTRL_PORT, PIN2, PIN_OUT);
}

// the ASCII value is the same value as its address im the cgrom thus just sending the ASCII is enough to print it on the CLCD
void CLCD_voidSendString(const char* pcString)
{
	u8 Local_u8Counter = 0;

	while (pcString[Local_u8Counter] != '\0')
	{
		CLCD_voidSendDaTa(pcString[Local_u8Counter]);
		Local_u8Counter++;
	}
}

void CLCD_voidSetPosition(u8 Copy_u8x,u8 Copy_u8y)
{
	u8 Local_u8Position;
	if(Copy_u8x == LINE0)
	{
		Local_u8Position = Copy_u8y;
	}
	else if(Copy_u8x == LINE1)
	{
		Local_u8Position = Copy_u8y + LINE1_BASE;
	}

	CLCD_voidSendCommand(Local_u8Position+MSB_DD_RAM);

}

//function to send special charchter and store it in CG-Ram
void CLCD_voidSendSpecialPattern(u8* pu8_arr, u8 Copy_u8BlockNum,u8 Copy_u8x,u8 Copy_u8y)
{
	u8 Local_u8Start = Copy_u8BlockNum *PAGE_SIZE;

	CLCD_voidSendCommand(Local_u8Start+MSB_CG_RAM);

	for(u8 i = 0; i<8;i++)
	{
		CLCD_voidSendDaTa(pu8_arr[i]);
	}

	CLCD_voidSetPosition(Copy_u8x,Copy_u8y);

	CLCD_voidSendDaTa(Copy_u8BlockNum);

}

//function to convert u16 to string to be able to print it using
void CLCD_voidSendNum(u16 Copy_u16Num)
{
	u8 str[6];  // Buffer to hold the number as a string (max 5 digits + null terminator)
	u8 i = 0;

	// Handle the case where the number is 0
	if (Copy_u16Num == 0) {
		CLCD_voidSendDaTa('0');
		return;
	}

	// Convert the number to a string in reverse order
	while (Copy_u16Num > 0)
	{
		str[i++] = (Copy_u16Num % 10) + '0';  // Get the last digit and convert it to ASCII
		Copy_u16Num /= 10;
	}

	// Now `i` is the length of the string in reverse order
	// Send the string in correct order to the CLCD
	while (i > 0)
	{
		CLCD_voidSendDaTa(str[--i]);
	}
}



// deletes the first letter from the string???
void CLCD_voidClearDisplay(void)
{
	_delay_ms(1);
	CLCD_voidSendCommand(1);
	_delay_ms(2);

}
