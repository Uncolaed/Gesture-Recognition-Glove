/**************************************************/
/******** SWC : I2C                  **************/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#include "BIT_MATH.h"
#include "STD_TYPES.h"
#include "I2C_config.h"
#include "I2C_interface.h"
#include "I2C_private.h"


void I2C_voidInit(void)
{
    // Set bit rate
    TWBR = (F_CPU / I2C_CLOCK_SPEED - 16) / (2 * I2C_PRESCALER);

    // Set prescaler to 1
    TWSR &= ~((1 << TWSR_TWPS1) | (1 << TWSR_TWPS0));

    // Enable TWI
    SET_BIT(TWCR, TWCR_TWEN);
}

u8 I2C_u8Start(u8 Copy_u8WriteAddress)
{
    u8 Local_u8Status;

    // Generate start condition
    TWCR = (1 << TWCR_TWSTA) | (1 << TWCR_TWEN) | (1 << TWCR_TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Check if start condition transmitted
    Local_u8Status = TWSR & 0xF8;
    if (Local_u8Status != 0x08) return 0;

    // Load SLA+W into data register
    TWDR = Copy_u8WriteAddress;
    TWCR = (1 << TWCR_TWEN) | (1 << TWCR_TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Check SLA+W status
    Local_u8Status = TWSR & 0xF8;
    if (Local_u8Status == 0x18) return 1;  // ACK received
    if (Local_u8Status == 0x20) return 2;  // NACK received
    return 3;  // SLA+W failed
}

u8 I2C_u8RepeatedStart(u8 Copy_u8ReadAddress)
{
    u8 Local_u8Status;

    // Generate repeated start condition
    TWCR = (1 << TWCR_TWSTA) | (1 << TWCR_TWEN) | (1 << TWCR_TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Check if repeated start transmitted
    Local_u8Status = TWSR & 0xF8;
    if (Local_u8Status != 0x10) return 0;

    // Load SLA+R into data register
    TWDR = Copy_u8ReadAddress;
    TWCR = (1 << TWCR_TWEN) | (1 << TWCR_TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Check SLA+R status
    Local_u8Status = TWSR & 0xF8;
    if (Local_u8Status == 0x40) return 1;  // ACK received
    if (Local_u8Status == 0x48) return 2;  // NACK received
    return 3;  // SLA+R failed
}

u8 I2C_u8Write(u8 Copy_u8Data)
{
    u8 Local_u8Status;

    // Load data into data register
    TWDR = Copy_u8Data;
    TWCR = (1 << TWCR_TWEN) | (1 << TWCR_TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Check data transmission status
    Local_u8Status = TWSR & 0xF8;
    if (Local_u8Status == 0x28) return 0;  // Data ACK received
    if (Local_u8Status == 0x30) return 1;  // Data NACK received
    return 2;  // Data transmission failed
}

u8 I2C_u8ReadAck(void)
{
    // Enable TWI and generate ACK
    TWCR = (1 << TWEN) | (1 << TWINT) | (1 << TWEA);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Return received data
    return TWDR;
}

u8 I2C_u8ReadNack(void)
{
    // Enable TWI without generating ACK
    TWCR = (1 << TWEN) | (1 << TWINT);
    while (!(TWCR & (1 << TWCR_TWINT)));

    // Return received data
    return TWDR;
}

void I2C_voidStop(void)
{
    // Generate stop condition
    TWCR = (1 << TWSTO) | (1 << TWEN) | (1 << TWINT);
    while (TWCR & (1 << TWSTO));  // Wait for stop condition to finish
}
