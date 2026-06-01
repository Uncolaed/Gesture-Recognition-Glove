/**************************************************/
/******** SWC : MPU6050 Private Definitions **********/
/******** Date : 24 October 2024     **************/
/******** Version : 1.0              **************/
/******** Author : Mazen Belal       **************/
/**************************************************/

#ifndef MPU6050_PRIVATE_H_
#define MPU6050_PRIVATE_H_

/* MPU6050 I2C Address */
#define MPU6050_ADDR        0xD0  // Device address when AD0 = 0

/* MPU6050 Register Addresses */
#define SMPLRT_DIV          0x19  // Sample Rate Divider
#define CONFIG              0x1A  // Configuration register
#define GYRO_CONFIG         0x1B  // Gyroscope Configuration register
#define ACCEL_CONFIG        0x1C  // Accelerometer Configuration register
#define ACCEL_XOUT_H        0x3B  // Accelerometer X-axis High Byte
#define ACCEL_XOUT_L        0x3C  // Accelerometer X-axis Low Byte
#define ACCEL_YOUT_H        0x3D  // Accelerometer Y-axis High Byte
#define ACCEL_YOUT_L        0x3E  // Accelerometer Y-axis Low Byte
#define ACCEL_ZOUT_H        0x3F  // Accelerometer Z-axis High Byte
#define ACCEL_ZOUT_L        0x40  // Accelerometer Z-axis Low Byte
#define TEMP_OUT_H          0x41  // Temperature High Byte
#define TEMP_OUT_L          0x42  // Temperature Low Byte
#define GYRO_XOUT_H         0x43  // Gyroscope X-axis High Byte
#define GYRO_XOUT_L         0x44  // Gyroscope X-axis Low Byte
#define GYRO_YOUT_H         0x45  // Gyroscope Y-axis High Byte
#define GYRO_YOUT_L         0x46  // Gyroscope Y-axis Low Byte
#define GYRO_ZOUT_H         0x47  // Gyroscope Z-axis High Byte
#define GYRO_ZOUT_L         0x48  // Gyroscope Z-axis Low Byte
#define PWR_MGMT_1          0x6B  // Power Management 1
#define PWR_MGMT_2          0x6C  // Power Management 2
#define INT_ENABLE          0x38  // Interrupt Enable

#endif /* MPU6050_PRIVATE_H_ */
