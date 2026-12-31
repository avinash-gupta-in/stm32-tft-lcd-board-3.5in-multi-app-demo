/*
 * tft_z350it002_io.h
 *
 *  Created on: May 7, 2021
 *      Author: Avinash
 */

#ifndef SRC_TFT_TFT_Z350IT002_IO_H_
#define SRC_TFT_TFT_Z350IT002_IO_H_

#include "stm32f1xx_hal.h"
#include <lvgl/lvgl.h>

#define LCD_CMD_PORT (*((volatile uint16_t *)0x60000000))
#define LCD_DATA_PORT (*((volatile uint16_t *)0x61000000))

#define LV_HOR_RES_MAX 480
#define LV_VER_RES_MAX 320

void TFTZ350Init(void);
uint16_t TFTZ350ReadReg(uint16_t reg_id);
uint32_t TFT350ReadID(void);
void TFT350BacklightOn(void);
void TFT350BacklightOff(void);
void TFT350FlushRect(void);
void TFTZ350SetWindow(uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2);

//Memory Access Control
#define TFTZ350_MAC_MY 	(1<<7)
#define TFTZ350_MAC_MX 	(1<<6)
#define TFTZ350_MAC_MV 	(1<<5)
#define TFTZ350_MAC_ML 	(1<<4)
#define TFTZ350_MAC_BGR (1<<3)
#define TFTZ350_MAC_MH	(1<<2)



#endif /* SRC_TFT_TFT_Z350IT002_IO_H_ */
