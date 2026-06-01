/**************************************************/
/**************************************************/
/******** SWC : I2C                  **************/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/
/**************************************************/
#ifndef I2C_INTERFACE_H_
#define I2C_INTERFACE_H_

#include "STD_TYPES.h"

void I2C_voidInit(void);

u8 I2C_u8Start(u8 Copy_u8WriteAddress);

u8 I2C_u8RepeatedStart(u8 Copy_u8ReadAddress);

u8 I2C_u8Write(u8 Copy_u8Data);

u8 I2C_u8GetStatus(void);

u8 I2C_u8ReadAck(void);

u8 I2C_u8ReadNack(void);

void I2C_voidStop(void);

#endif
