/******************************************/
/******** SWC : CLCD          *************/
/******** Date 14 August 2024 *************/
/******** version : 1.0       *************/
/******** Author : Mazen Belal*************/
/******************************************/
/******************************************/

#ifndef CLCD_CONFIG_H_
#define CLCD_CONFIG_H_

/*
PORT OPTIONS:
1-PORT_u8A
2-PORT_u8B
3-PORT_u8C
4-PORT_u8D
*/

#define DATA_PORT PORT_u8D
#define CTRL_PORT PORT_u8B

/*
PIN OPTIONS FROM CTRL_PORT:
1-PIN0
2-PIN1
3-PIN2
4-PIN3
5-PIN4
6-PIN5
7-PIN7
8-PIN8
*/
#define RS PIN0
#define RW PIN1
#define EN PIN2

/*
N = number of lines 1-2
F = size of font 5*8-5*11
FUNCTION SET OPTIONS:
1-0B0000111000 // 2 lines and small font
2-0B0000110000 // 1 Line and small font
3-0B0000111100 // 2 lines and large font
4-0B0000110100 // 1 line and large font
*/

#define FUNCTION_SET 0B0000111000 // 2 lines and small font

/*
B = blink
C = curser
D = display 
DISPLAY CTRL OPTIONS:
1- 0B0000001111 // curser and blink
2- 0B0000001110 // curser and no blink
3- 0B0000001100 // no curser and no blink
*/

#define DISPLAY_CTRL 0B0000001100 // no curser and no blink

#endif // !CLCD_CONFIG_H_
