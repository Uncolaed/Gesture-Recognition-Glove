#pragma once
/******************************************/
/******** SWC : CLCD          *************/
/******** Date 14 August 2024 *************/
/******** version : 1.0       *************/
/******** Author : Mazen Belal*************/
/******************************************/
/******************************************/

#ifndef CLCD_PRIVATE_H_
#define CLCD_PRIVATE_H_

#define LINE1_BASE 0X40
#define MSB_DD_RAM 128
#define MSB_CG_RAM 64
#define PAGE_SIZE 8

static void CLCD_voidSendCommand(u8 Copy_u8Command);
static void CLCD_voidSendDaTa(u8 Copy_u8Data);

#endif // !CLCD_PRIVATE_H_
