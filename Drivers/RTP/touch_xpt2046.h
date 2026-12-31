/*
 * touch_xpt2046.h
 *
 *  Created on: 20-Sept-2026
 *      Author: gmail
 */

#ifndef SRC_TOUCH_XPT2046_H_
#define SRC_TOUCH_XPT2046_H_

#include <stdbool.h>
#include "main.h"
#include <stm32f1xx_hal.h>

#define TSC_X_RES 	480
#define TSC_Y_RES	320
#define TSC_INVERT_X 0
#define TSC_INVERT_Y 1

extern SPI_HandleTypeDef TSC_SPI;

bool XPT2046IsTouched();
void XPT2046Read(uint16_t *x, uint16_t *y, uint16_t *r_touch);


#endif /* SRC_TOUCH_XPT2046_H_ */
