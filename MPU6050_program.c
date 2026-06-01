/**************************************************/
/******** SWC : MPU6050 Program Implementation **********/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_interface.h"
#include "MPU6050_interface.h"
#include "MPU6050_config.h"
#include "MPU6050_private.h"
#include "I2C_interface.h"
#include <util/delay.h>

// Global variables to hold raw and mapped sensor values
int Acc_x, Acc_y, Acc_z;
u8 Acc_x_mapped, Acc_y_mapped, Acc_z_mapped;

void MPU6050_voidInit(void)
{
	//set port directions for scl and sca
	DIO_voidSetPinDir(PORT_u8C, PIN0, PIN_IN);
	DIO_voidSetPinDir(PORT_u8C, PIN1, PIN_IN);
	DIO_voidSetPinVal(PORT_u8C, PIN0, PIN_HIGH);
	DIO_voidSetPinVal(PORT_u8C, PIN1, PIN_HIGH);

	_delay_ms(150);  // Power up delay

	// Set sample rate divider
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(SMPLRT_DIV);
	I2C_u8Write(MPU6050_SAMPLE_RATE_DIVIDER);
	I2C_voidStop();

	// Set power management 1 (clock source)
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(PWR_MGMT_1);
	I2C_u8Write(MPU6050_CLOCK_SOURCE);
	I2C_voidStop();

	// Configure accelerometer sensitivity
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(ACCEL_CONFIG);
	I2C_u8Write(MPU6050_ACCEL_FS);
	I2C_voidStop();

	// Configure gyroscope sensitivity
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(GYRO_CONFIG);
	I2C_u8Write(MPU6050_GYRO_FS);
	I2C_voidStop();

	// Enable interrupt
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(INT_ENABLE);
	I2C_u8Write(0x01);  // Enable Data Ready interrupt
	I2C_voidStop();
}

void MPU6050_voidReadAccel(int* AccX, int* AccY, int* AccZ)
{
	I2C_u8Start(MPU6050_ADDR);
	I2C_u8Write(ACCEL_XOUT_H);
	I2C_u8RepeatedStart(MPU6050_ADDR | 1); // Switch to read mode

	*AccX = ((int)I2C_u8ReadAck() << 8) | I2C_u8ReadAck();
	*AccY = ((int)I2C_u8ReadAck() << 8) | I2C_u8ReadAck();
	*AccZ = ((int)I2C_u8ReadAck() << 8) | I2C_u8ReadNack();

	I2C_voidStop();
}

u8 MPU6050_u8MapValue(int x, int in_min, int in_max, int out_min, int out_max)
{
	// Ensure the input value is within the input range
	if (x < in_min) x = in_min;
	if (x > in_max) x = in_max;

	// Calculate the mapped value
	return (u8)(((long)(x - in_min) * (out_max - out_min)) / (in_max - in_min) + out_min);
}
