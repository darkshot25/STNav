/*
 * lsm303.c
 *
 *  Created on: Apr 22, 2026
 *      Author: luqma
 */

#include "bsp.h"
#include "lsm303.h"

#define LSM303_ACCEL_ADDR 0x19
#define ACCEL_WHO_AM_I    0x0F
#define ACCEL_CTRL_REG1_A 0x20
#define ACCEL_CTRL_REG4_A 0x23
#define STATUS_REG 0x27
#define X_Out_L_A 0x28


LSM303_Status_t LSM303_Accel_Init(LSM303_ODR_t odr, LSM303_SCALE_t scale){

	uint8_t id = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, 0x0F);

	//check whether it return the correct id
	if(id != 0x33 ){
		return LSM303_ERROR;
	}

	// 2. Configure CTRL_REG1_A: Set ODR and Hardcode X, Y, Z axes to ON (0x07)
	// Bitwise OR (|) merges the user's ODR enum with our hardcoded axis bits.
	uint8_t reg1_A_config = odr | 0x07;
	BSP_I2C_WriteReg(LSM303_ACCEL_ADDR, ACCEL_CTRL_REG1_A, reg1_A_config);

	// 3. Configure CTRL_REG4_A: Set Scale, Hardcode High-Resolution ON (0x08), and Block Data Update ON (0x80)
	// BDU prevents reading half-updated data if the sensor updates while we are reading.
	uint8_t reg4_A_config = scale | 0x80 | 0x08;
	BSP_I2C_WriteReg(LSM303_ACCEL_ADDR, ACCEL_CTRL_REG4_A, reg4_A_config);

	return LSM303_OK;

}

LSM303_Status_t LSM303_Accel_Read(LSM303_Accel_Data *data){

	uint8_t status = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, STATUS_REG);

	if((status & 0x08) == 0){
		return LSM303_NO_DATA;
	}

	uint8_t x_l = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A);
	uint8_t x_h = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A + 1);
	uint8_t y_l = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A + 2);
	uint8_t y_h = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A + 3);
	uint8_t z_l = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A + 4);
	uint8_t z_h = BSP_I2C_ReadReg(LSM303_ACCEL_ADDR, X_Out_L_A + 5);

	//change data to signed number as acceleration can be negative
	int16_t raw_x = (int16_t)((x_h << 8) | x_l);
	int16_t raw_y = (int16_t)((y_h << 8) | y_l);
	int16_t raw_z = (int16_t)((z_h << 8) | z_l);

	// Note: The LSM303 in High-Res mode stores the 12-bit data in the UPPER bits.
   // So we must shift the garbage 4 bits off the bottom.
	raw_x = raw_x >> 4;
	raw_y = raw_y >> 4;
	raw_z = raw_z >> 4;

	// 4. Convert to Engineering Units (G's)
	// Assuming +/- 2G scale, the sensitivity is ~1mg per bit (0.001 G)
	data->x_g = raw_x*0.001f;
	data->y_g = raw_y*0.001f;
	data->z_g = raw_z*0.001f;

	if(status & 0x80){
		return LSM303_OVERRUN; // Data is valid, but we missed a previous frame
	}

	return LSM303_OK;

}



