/**************************************************/
/******** SWC : MPU6050 Configuration Settings **********/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#ifndef MPU6050_CONFIG_H_
#define MPU6050_CONFIG_H_

// Sample rate divider setting (default: 0x07 for 1 kHz)
#define MPU6050_SAMPLE_RATE_DIVIDER    0x07

// Gyroscope full-scale range (default: ±2000°/s)
//	 #define MPU6050_GYRO_FS           	0x00  // ±250°/s
// 	#define MPU6050_GYRO_FS            	0x08  // ±500°/s
// 	#define MPU6050_GYRO_FS            	0x10  // ±1000°/s
//	#define MPU6050_GYRO_FS    			0x18  // Full-scale range = ±2000°/s
#define MPU6050_GYRO_FS    			0x18  // Full-scale range = ±2000°/s

// Accelerometer full-scale range (default: ±2g)
// 	#define MPU6050_ACCEL_FS          	0x08  // ±4g
// 	#define MPU6050_ACCEL_FS          	0x10  // ±8g
// 	#define MPU6050_ACCEL_FS          	0x18  // ±16g
//	#define MPU6050_ACCEL_FS       	0x00  // Accelerometer full-scale range = ±2g
#define MPU6050_ACCEL_FS       0x00  // Accelerometer full-scale range = ±2g

// Clock source setting (default: X-axis gyroscope as clock source)
#define MPU6050_CLOCK_SOURCE  0x01  // Set X-axis gyroscope as the clock source

#define ADC_PORT PORT_u8A

#endif /* MPU6050_CONFIG_H_ */
