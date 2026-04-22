/*
 * bsp.c
 *
 *  Created on: Apr 20, 2026
 *      Author: luqma
 */
#include <stdint.h>
#include "i2c.h"

void BSP_I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data){

    //initialize slave address, end mode, NBYTE
	LL_I2C_HandleTransfer(I2C1, (dev_addr << 1), LL_I2C_ADDRSLAVE_7BIT, 2, LL_I2C_MODE_AUTOEND, LL_I2C_GENERATE_START_WRITE);

	while(!LL_I2C_IsActiveFlag_TXIS(I2C1)) {
		if (LL_I2C_IsActiveFlag_NACK(I2C1)) {
			LL_I2C_ClearFlag_NACK(I2C1);
			return; // Sensor rejected the address! Escape the loop.
	        }
	    }

	//Transmit the reg address
	LL_I2C_TransmitData8(I2C1, reg_addr);

	while(!LL_I2C_IsActiveFlag_TXIS(I2C1)) {
		if (LL_I2C_IsActiveFlag_NACK(I2C1)) {
			LL_I2C_ClearFlag_NACK(I2C1);
			return; // Sensor rejected the register address! Escape the loop.
		}
	}

	//Transmit data
	LL_I2C_TransmitData8(I2C1, data);

	//check for stop condition
	while(!LL_I2C_IsActiveFlag_STOP(I2C1));

	//clear flag for next transmission
    LL_I2C_ClearFlag_STOP(I2C1);

}

uint8_t BSP_I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr){

	//initialize received data var
	uint8_t received_data = 0u;

	//initiate write to send reg_addr
	LL_I2C_HandleTransfer(I2C1, (dev_addr << 1), LL_I2C_ADDRSLAVE_7BIT, 1, LL_I2C_MODE_SOFTEND, LL_I2C_GENERATE_START_WRITE);

	//check for transmit line status and transmit the reg_addr once line is clear
	while(!LL_I2C_IsActiveFlag_TXIS(I2C1));
	LL_I2C_TransmitData8(I2C1, reg_addr);

	//check for complete transmission in softend (clock stretch) mode
	LL_I2C_IsActiveFlag_TC(I2C1);

	//initiate read to get received data
	LL_I2C_HandleTransfer(I2C1, (dev_addr << 1), LL_I2C_ADDRSLAVE_7BIT, 1, LL_I2C_MODE_AUTOEND, LL_I2C_GENERATE_START_READ);

	//check received line and start receiving
	while(!LL_I2C_IsActiveFlag_RXNE(I2C1)){
		// Escape Hatch: Did the sensor reject the RESTART?
		if (LL_I2C_IsActiveFlag_NACK(I2C1)) {
			LL_I2C_ClearFlag_NACK(I2C1); // Clean up the error flag
		    LL_I2C_ClearFlag_STOP(I2C1); // Hardware auto-generates STOP on NACK
		    return 0xFF;                 // Return an obvious error code
		}
	}

	received_data = LL_I2C_ReceiveData8(I2C1);

	//check for stop condition
	while(!LL_I2C_IsActiveFlag_STOP(I2C1));

	//clear flag for next transmission
	LL_I2C_ClearFlag_STOP(I2C1);

	  return received_data;

}
