/*
 * touch_xpt2046.c
 *
 *  Created on: 20-Sept-2026
 *      Author: gmail
 */
#include <stdbool.h>
#include "touch_xpt2046.h"
#include "main.h"
#include <stm32f1xx_hal.h>

// <start bit> <A2> <A1> <A0><12bit(L)/8bit(H)> <SIG(H)/DIF(L)> <PD1> <PD0>
#define CMD_X_READ  0b10010000	//actual Y pos
#define CMD_Y_READ  0b11010000 //actual X pos
#define CMD_Z1_READ 0b10110000
#define CMD_Z2_READ 0b11000000

static void Scale2DispRes(uint16_t *x, uint16_t *y);

static inline uint8_t SPIReadWrite(uint8_t data)
{
	uint8_t buff_send[1], buff_recv[1];

	buff_send[0]=data;

	HAL_SPI_TransmitReceive(&TSC_SPI, buff_send, buff_recv, 1, 10);

	return buff_recv[0];
}

static inline void SPICSHigh()
{
	HAL_GPIO_WritePin(TSC_nCS_GPIO_Port, TSC_nCS_Pin, GPIO_PIN_SET);
}

static inline void SPICSLow()
{
	HAL_GPIO_WritePin(TSC_nCS_GPIO_Port, TSC_nCS_Pin, GPIO_PIN_RESET);
}

/*
 * Rtouch will give resistance of the touch. The lower the better.
 * Max 10,000 no touch. Less than 2,000 is ok to register as touch
 */

void XPT2046Read(uint16_t *x, uint16_t *y, uint16_t *r_touch)
{
	float _r_touch=0;

	*x=0;
	*y=0;

	uint16_t z1,z2;//cross measurement for touch pressure sensing

	z1=z2=0;

	uint8_t temp;

	SPICSLow();

	//X
	SPIReadWrite(CMD_X_READ);

	temp=SPIReadWrite(0x00);

	*x=temp<<8;//msb

	temp=SPIReadWrite(0x00);

	*x+=temp;//lsb
	//End X

	//Y
	SPIReadWrite(CMD_Y_READ);
	temp=SPIReadWrite(0x00);//Read Y MSB
	*y = temp << 8;

	temp=SPIReadWrite(0x00);//Read Y LSB
	*y+=temp;

	//End Y


	//Start Z1
	SPIReadWrite(CMD_Z1_READ);
	temp=SPIReadWrite(0x00);//Read MSB of Z1
	z1=temp<<8;//msb of z1

	temp = SPIReadWrite(0x00);//Read LSB of Z1
	z1|=temp;//lsb of z1
	//End Z1

	//Start Z2
	SPIReadWrite(CMD_Z2_READ);
	temp = SPIReadWrite(0x00);
	z2=temp<<8;

	temp= SPIReadWrite(0x00);
	z2|=temp;
	//End Z2
	SPICSHigh();

	/*Normalize Data*/
    *x = *x >> 3;
    *y = *y >> 3;
    z1=z1>>3;
    z2=z2>>3;

	if(z1!=0)
	{
		_r_touch = 1000*(((float)*y/4096)*(((float)z2/z1)-1));
	}
	else
	{
		_r_touch=10000;
	}

	*r_touch = (uint16_t) _r_touch;

    Scale2DispRes(x, y);
}

bool XPT2046IsTouched()
{
	uint16_t x,y,r_touch;

	XPT2046Read(&x, &y, &r_touch);

	/*
	if(x > TSC_X_RES-4 && y>TSC_Y_RES-4)
	{
		return false;
	}
	*/

	if(r_touch>2000)
	{
		return false;
	}

	return true;
}

static void Scale2DispRes(uint16_t *x, uint16_t *y)
{
#if TSC_INVERT_X
	*x = 4095-*x;
#endif

#if TSC_INVERT_Y
	*y = 4095-*y;
#endif

	*x = (((float) *x)/4095) * TSC_X_RES;

	*y = (((float) *y)/4095) * TSC_Y_RES;
}



