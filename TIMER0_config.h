/**************************************************/
/**************************************************/
/******** SWC :TIMER0                **************/
/******** Date 27 August 2024        **************/
/******** Version : 1.0              **************/
/******** Author :  Nesrin Gamal     **************/
/**************************************************/
/**************************************************/
#ifndef TIMER0_CONFIG_H
#define TIMER0_CONFIG_H


/*
 * OPTIONS:
 * NO_DIV
 * DIV_8
 * DIV_64
 * DIV_256
 * DIV_1024
 */
/* OPTIONS:
 * OVF_MOOD
 * CMP_MOOD
 */

#define TIMER_MOOD    OVF_MOOD



#define PRE_SCALER    NO_DIV



#define INT_SRC       OVF_MOOD


#endif
