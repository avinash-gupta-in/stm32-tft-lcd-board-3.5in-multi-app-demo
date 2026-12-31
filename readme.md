Use this template to create projects for the board. It has everything preinstalled and preconfigured ready to run out of the box. You can open and build the project in latest version of STM32CubeIDE.

![STM32 TFT LCD Board](./images/STM32-TFT-LCD-Board.jpg)

The preconfigured sample project provides:

* **Drivers:** TFT LCD driver (ILI9488) and touchscreen controller driver(XPT2046).
* **Middleware:** Pre-integrated LVGL graphics library and FreeRTOS.
* **Peripherals:** FSMC configured for the LCD bus and SPI configured for the touchscreen controller.

Developers can start building applications on this board with minimal effort using ST's free software ecosystem. Install STM32CubeIDE (v2.1 or later), import the sample project from this GitHub repository, and build and flash it to the target.
STM32CubeIDE includes an integrated GNU C/C++ toolchain, on-chip debugger, and project configuration utilities.

With board bring-up handled, developers can implement UI screens directly using LVGL widgets-either by writing C code or by exporting code from EEZ Studio or SquareLine Studio.

Gerber files for the Board

![eXtreme Logo](images/logo_extreme.png)

> [!NOTE]
> Gerber files are included in the project. You can ZIP the Gerber folder and upload to sites like JLCPCB for instant fabrication.

[https://github.com/avinash-gupta-in/stm32-tft-lcd-board-3.5in-ili9488](https://github.com/avinash-gupta-in/stm32-tft-lcd-board-3.5in-ili9488)



![Squareline Studio Logo](images/logo_square_line.webp)

[https://squareline.io/](https://squareline.io/)



EEZ Studio (Freeware!)

![EEZ Studio Logo](/images/EEZ-web-logo-new.png)

[https://www.envox.eu/studio/studio-introduction](https://www.envox.eu/studio/studio-introduction)
