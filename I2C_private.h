/**************************************************/
/******** SWC : I2C                  **************/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#ifndef I2C_PRIVATE_H_
#define I2C_PRIVATE_H_

#include <avr/io.h>

// TWI Control Register
#define TWCR   *((volatile u8*)0x56)
#define TWCR_TWINT  7  // TWI Interrupt Flag
#define TWCR_TWSTA  5  // TWI Start Condition Bit
#define TWCR_TWSTO  4  // TWI Stop Condition Bit
#define TWCR_TWEN   2  // TWI Enable Bit
#define TWCR_TWEA   6  // TWI Enable Acknowledge Bit

// TWI Status Register
#define TWSR   *((volatile u8*)0x21)
#define TWSR_TWPS1  1  // TWI Prescaler Bit 1
#define TWSR_TWPS0  0  // TWI Prescaler Bit 0

// TWI Data Register
#define TWDR   *((volatile u8*)0x23)

// TWI Bit Rate Register
#define TWBR   *((volatile u8*)0x20)

#endif
