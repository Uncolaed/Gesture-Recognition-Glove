/**************************************************/
/******** SWC : MPU6050 Interface Header **********/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#ifndef MPU6050_INTERFACE_H_
#define MPU6050_INTERFACE_H_

#include "STD_TYPES.h"  // Include standard data types

void MPU6050_voidInit(void);                           // Initialize MPU6050
void MPU6050_voidReadAccel(int* AccX, int* AccY, int* AccZ);  // Read accelerometer values
u8 MPU6050_u8MapValue(int x, int in_min, int in_max, int out_min, int out_max); // Map value function

#endif /* MPU6050_INTERFACE_H_ */
