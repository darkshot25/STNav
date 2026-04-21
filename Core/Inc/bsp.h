/*
 * bsp.h
 *
 *  Created on: Apr 20, 2026
 *      Author: luqma
 */

#ifndef INC_BSP_H_
#define INC_BSP_H_

#include <stdint.h>  // Required for uint8_t

/* Function Prototypes -------------------------------------------------------*/

/**
  * @brief  Writes 1 byte of data to a specific register on an I2C device.
  * @param  dev_addr: The 7-bit I2C address of the device.
  * @param  reg_addr: The internal register address to write to.
  * @param  data: The 8-bit value to write into the register.
  */
void BSP_I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);

/**
  * @brief  Reads 1 byte of data from a specific register on an I2C device.
  * @param  dev_addr: The 7-bit I2C address of the device.
  * @param  reg_addr: The internal register address to read from.
  * @retval The 8-bit data read from the sensor.
  */
uint8_t BSP_I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr);


#endif /* INC_BSP_H_ */
