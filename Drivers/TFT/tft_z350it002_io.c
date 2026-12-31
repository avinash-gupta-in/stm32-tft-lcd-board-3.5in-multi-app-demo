#include "stm32f1xx_hal.h"
#include "main.h"
#include "tft_z350it002_io.h"
#include <lvgl/lvgl.h>

static lv_display_t * display;
LV_ATTRIBUTE_MEM_ALIGN static uint8_t buf[LV_HOR_RES_MAX * LV_VER_RES_MAX *2/ 20];

static inline void FSMCSendCommand(uint16_t cmd);
static inline void FSMCSendData(uint16_t data);
static void MIPIDBISoftResetLCD();

void my_disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_buf)
{
    /* Show the rendered image on the display */
    uint32_t pixel_count=((area->x2)-(area->x1)+1)*((area->y2)-(area->y1)+1);

	TFTZ350SetWindow(area->x1, area->y1, area->x2, area->y2);
	FSMCSendCommand(0x2C);//memory write

	for(uint32_t i=0;i<pixel_count;i++)
	{
		FSMCSendData(*(uint16_t*)px_buf);
		px_buf+=2;
	}

    /* Indicate that the buffer is available.
     * If DMA were used, call in the DMA complete interrupt. */
    lv_display_flush_ready(disp);
}

void __TFTZ350Reset(void)
{
	HAL_GPIO_WritePin(LCD_RESET_GPIO_Port,LCD_RESET_Pin, GPIO_PIN_RESET);//low
	HAL_Delay(1);

	HAL_GPIO_WritePin(LCD_RESET_GPIO_Port,LCD_RESET_Pin, GPIO_PIN_SET);//high
	HAL_Delay(150);//allow reset
}

static inline void FSMCSendCommand(uint16_t cmd)
{
	LCD_CMD_PORT=cmd;
}

static inline void FSMCSendData(uint16_t data)
{
	LCD_DATA_PORT=data;
}

uint16_t rgb(uint8_t r,uint8_t g, uint8_t b)
{
	r=r>>3;
	g=g>>2;
	b=b>>3;

	return ((r<<11) | (g<<5) | b);
}

static void MIPIDBISoftResetLCD()
{
	FSMCSendCommand(0X0001);
}

void __TFTZ350InitializationSequence(void)
{
	// 2. Software Reset & Sleep Out
	FSMCSendCommand(0x01);       // Software Reset
	HAL_Delay(200);

	FSMCSendCommand(0x11);       // Sleep Out
	HAL_Delay(200);

	FSMCSendCommand(0xE9);       // Set Image Function
	FSMCSendData(0x00);          // Disable 24-bit data bus mode

	// 5. Display Timing, Inversion & Interface Mode
	FSMCSendCommand(0xB0);       // Interface Mode Control
	FSMCSendData(0x00);          // SDO/SDI separate, default polarity

	FSMCSendCommand(0xB1);       // Frame Rate Control (Normal Mode)
	FSMCSendData(0xA0);          // ~60 Hz frame rate

	FSMCSendCommand(0xB4);       // Display Inversion Control
	FSMCSendData(0x02);          // 2-dot inversion (reduces TN flicker)

	FSMCSendCommand(0xB6);       // Display Function Control
	FSMCSendData(0x02);          // MCU interface (non-RGB/DPI)
	FSMCSendData(0x62);          // Normal scan direction
	FSMCSendData(0x3B);          // 480 lines

	// 3. Interface & Pixel Format
	FSMCSendCommand(0x3A);       // Interface Pixel Format
	FSMCSendData(0x55);          // 16-bit/pixel (RGB565) for 8080 parallel DBI

	// 4. Power & VCOM Control (ILI9488 Specific)
	FSMCSendCommand(0xC0);       // Power Control 1
	FSMCSendData(0x17);          // VREG1OUT = +5.0V
	FSMCSendData(0x15);          // VREG2OUT = -4.8V

	FSMCSendCommand(0xC1);       // Power Control 2
	FSMCSendData(0x41);          // VGH/VGL step-up factor

	FSMCSendCommand(0xC5);       // VCOM Control (3 parameters on ILI9488)
	FSMCSendData(0x00);          // nVM = 0 (use VCOM_REG, ignore NV memory)
	FSMCSendData(0x0A);          // VCOM voltage (~ -1.72V; tune 0x10-0x30 for TN contrast)
	FSMCSendData(0x80);          // VCOM_REG_EN = 1 (required to apply the VCOM value above)

	FSMCSendCommand(0xB6);       // Display Function Control
	FSMCSendData(0x02);          // MCU interface (non-RGB/DPI)
	FSMCSendData(0x62);          // Normal scan direction
	FSMCSendData(0x3B);          // 480 lines



	// 6. ILI9488 Undocumented Adjust Control Registers (Required for charge-pump & glass stability)
	FSMCSendCommand(0xF7);       // Adjust Control 3 (ILI9488 specific)
	FSMCSendData(0xA9);
	FSMCSendData(0x51);
	FSMCSendData(0x2C);
	FSMCSendData(0x82);          // DSI/DBI stream packet & internal clock ratio



	FSMCSendCommand(0xE0);
	FSMCSendData(0x00);
	FSMCSendData(0x07);
	FSMCSendData(0x10);
	FSMCSendData(0x09);
	FSMCSendData(0x17);
	FSMCSendData(0x0B);
	FSMCSendData(0x40);
	FSMCSendData(0x8A);
	FSMCSendData(0x4B);
	FSMCSendData(0x0A);
	FSMCSendData(0x0D);
	FSMCSendData(0x0F);
	FSMCSendData(0x15);
	FSMCSendData(0x16);
	FSMCSendData(0x0F);

	FSMCSendCommand(0xE1);
	FSMCSendData(0x00);
	FSMCSendData(0x1A);
	FSMCSendData(0x1B);
	FSMCSendData(0x02);
	FSMCSendData(0x0D);
	FSMCSendData(0x05);
	FSMCSendData(0x30);
	FSMCSendData(0x35);
	FSMCSendData(0x43);
	FSMCSendData(0x02);
	FSMCSendData(0x0A);
	FSMCSendData(0x09);
	FSMCSendData(0x32);
	FSMCSendData(0x36);
	FSMCSendData(0x0F);

	// 8. Display On
	FSMCSendCommand(0x20);       // Display Inversion OFF (use 0x21 if colors are inverted)
	//FSMCSendCommand(0x11);       // Ensure Sleep Out
	//HAL_Delay(120);

	FSMCSendCommand(0x36);//memory access control
	FSMCSendData(TFTZ350_MAC_MX|TFTZ350_MAC_MY|TFTZ350_MAC_MV|TFTZ350_MAC_BGR);

	FSMCSendCommand(0x29);       // Display On

	FSMCSendCommand(0x13);//Leave partial mode to full mode (normal mode)

	// 3. Interface & Pixel Format
	FSMCSendCommand(0x3A);       // Interface Pixel Format
	FSMCSendData(0x55);          // 16-bit/pixel (RGB565) for 8080 parallel DBI

	FSMCSendCommand(0x51);//Brightness
	FSMCSendData(128);


	TFTZ350SetWindow(0, 0, 479, 319);
	FSMCSendCommand(0x2C);//memory write

	for(uint32_t i=0;i<320*480;i++)
	{
		FSMCSendData(0x0000);
	}

}
void TFTZ350Init(void)
{
	TFT350BacklightOn();
	__TFTZ350Reset();
	__TFTZ350InitializationSequence();

	lv_init();

	lv_tick_set_cb(HAL_GetTick);

	display = lv_display_create(LV_HOR_RES_MAX, LV_VER_RES_MAX);

	lv_display_set_buffers(display, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

	lv_display_set_flush_cb(display, my_disp_flush);
}

uint16_t TFTZ350ReadReg(uint16_t reg_id)
{
	LCD_CMD_PORT=reg_id;
	return (LCD_DATA_PORT);
}

void TFTZ350WriteReg(uint16_t reg_id, uint16_t value)
{
	LCD_CMD_PORT=reg_id;
	LCD_DATA_PORT=value;
}


uint32_t TFT350ReadID(void)
{
	uint32_t id=0x00000000;
	uint16_t dummy;

	LCD_CMD_PORT=0x00D3;
	dummy=LCD_DATA_PORT;

	id |= (LCD_DATA_PORT);
	id |= (LCD_DATA_PORT<<8);
	id |= (LCD_DATA_PORT<<16);

	return id;
}

void TFT350BacklightOn(void)
{
	TIM4->CCR2=254;
}

void TFT350BacklightOff(void)
{
	TIM4->CCR2=0x00;
}

void TFTZ350SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
	//this assumes our orientation of landscape mode
	uint8_t sc_h,ec_h,sr_h,er_h;//start col, end col, start row, end row;
	uint8_t sc_l,ec_l,sr_l,er_l;

	//Start col
	sc_l=(y1 & 0x00FF);
	sc_h=(y1 >> 8);

	//End col
	ec_l=(y2 & 0x00FF);
	ec_h=(y2 >> 8);

	//Start Row
	sr_l=(x1 & 0x00FF);
	sr_h=(x1 >> 8);

	//End Row
	er_l=(x2 & 0x00FF);
	er_h=(x2 >> 8);

	FSMCSendCommand(0x2A);//Col Address Set
	FSMCSendData(sr_h);
	FSMCSendData(sr_l);
	FSMCSendData(er_h);
	FSMCSendData(er_l);

	FSMCSendCommand(0x2B);//Row Address Set
	FSMCSendData(sc_h);
	FSMCSendData(sc_l);
	FSMCSendData(ec_h);
	FSMCSendData(ec_l);
}




