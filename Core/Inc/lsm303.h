/*
 * lsm303.h
 *
 *  Created on: Apr 22, 2026
 *      Author: luqma
 */

#ifndef INC_LSM303_H_
#define INC_LSM303_H_

typedef enum{
	LSM303_OK = 0,
	LSM303_ERROR = 1,
	LSM303_NO_DATA = 2,
	LSM303_OVERRUN = 3
}LSM303_Status_t;

typedef enum{
	LSM303_ODR_POWERDOWN= 0x00,
	LSM303_ODR_50HZ = 0x40,
	LSM303_ODR_100HZ = 0x50,
	LSM303_ODR_200HZ = 0x60
}LSM303_ODR_t;

typedef enum{
	LSM303_SCALE_2g = 0x00,
	LSM30_SCALE_4g = 0x10,
	LSM303_SCALE_8g = 0x20,
	LSM303_SCALE_16g = 0x30
}LSM303_SCALE_t;

typedef struct{
	float x_g;
	float y_g;
	float z_g;
}LSM303_Accel_Data;

//function prototype
LSM303_Status_t LSM303_Accel_Init(LSM303_ODR_t odr, LSM303_SCALE_t scale);
LSM303_Status_t LSM303_Accel_Read(LSM303_Accel_Data *data);



#endif /* INC_LSM303_H_ */
