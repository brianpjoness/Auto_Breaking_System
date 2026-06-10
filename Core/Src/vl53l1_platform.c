/**
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include "vl53l1_platform.h"
#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <time.h>
#include <math.h>

extern I2C_HandleTypeDef hi2c1;

int8_t VL53L1_WriteMulti( uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count) {
	

	

	// function writes count bytes from the buffer pdata inot the device dev, starting at device register address index, using i2c
	HAL_StatusTypeDef status = HAL_I2C_Mem_Write(&hi2c1, dev, index, I2C_MEMADD_SIZE_16BIT, pdata, count, HAL_MAX_DELAY);

	if (status != HAL_OK) {
	        // Output exactly which register index failed and the HAL error code
	        printf("[Platform Error] Write Failed! Reg: 0x%04X | HAL Status: %d\r\n", index, status);
	    }


	return (status == HAL_OK) ? 0 : -1;
}

int8_t VL53L1_ReadMulti(uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count){
	HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, dev, index, I2C_MEMADD_SIZE_16BIT, pdata, count, HAL_MAX_DELAY);


	if (status != HAL_OK) {
	        printf("[Platform Error] Read Failed! Reg: 0x%04X | HAL Status: %d\r\n", index, status);
	    }

	return (status == HAL_OK) ? 0 : -1;
	


}

int8_t VL53L1_WrByte(uint16_t dev, uint16_t index, uint8_t data) {
	
	
	return VL53L1_WriteMulti(dev, index, &data, 1);    // writes single byte "data" into 16 bit register "index" on :device: over i2c
}

int8_t VL53L1_WrWord(uint16_t dev, uint16_t index, uint16_t data) {
	// splits 16 bit value "data" into two bytes and writes them to consecutive registers starting at index over i2c
	uint8_t buffer[2];
	buffer[0] = (uint8_t)(data >> 8);
	buffer[1] = (uint8_t)(data & 0x00FF);
	return VL53L1_WriteMulti(dev, index, buffer, 2);

}

int8_t VL53L1_WrDWord(uint16_t dev, uint16_t index, uint32_t data) {
	uint8_t buffer[4];
	buffer[0] = (uint8_t)(data >> 24);    // temporary array that holds the bytes in the order they should be sent to the sensor
	buffer[1] = (uint8_t)((data >> 16) & 0xFF);
	buffer[2] = (uint8_t)((data >> 8) & 0xFF);
	buffer[3] = (uint8_t)(data & 0xFF);
	return VL53L1_WriteMulti(dev, index, buffer, 4);
}

int8_t VL53L1_RdByte(uint16_t dev, uint16_t index, uint8_t *data) {
	return VL53L1_ReadMulti(dev, index, data, 1);  // reads single 8 bit byte from specified register "index" on device and stores it at location pointed to by pdata
}

int8_t VL53L1_RdWord(uint16_t dev, uint16_t index, uint16_t *data) {  // reads two bytes from consecutive registers at index, combines them and puts at pdata
	uint8_t buffer[2];
	int8_t status = VL53L1_ReadMulti(dev, index, buffer, 2);
	if (status == 0) {
		*data = ((uint16_t)buffer[0] << 8) | (uint16_t)buffer[1];
	}
	return status;
}

int8_t VL53L1_RdDWord(uint16_t dev, uint16_t index, uint32_t *data) {
	uint8_t buffer[4];
	int8_t status = VL53L1_ReadMulti(dev, index, buffer, 4);
	if (status == 0) {
		*data = ((uint32_t)buffer[0] << 24) |
				((uint32_t)buffer[1] << 16) |
				((uint32_t)buffer[2] << 8)  |
				(uint32_t)buffer[3];
	    }
	    return status;
}

int8_t VL53L1_WaitMs(uint16_t dev, int32_t wait_ms){
	HAL_Delay(wait_ms);
	    return 0;
}
