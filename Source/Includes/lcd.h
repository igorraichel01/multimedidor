/*
 * lcd.h — shim header for GCC build
 *
 * Source files that include "lcd.h" (the legacy PIC LCD driver) only
 * need the LCD line/column constants, which are already defined in
 * hdsLcd.h (the STM32 LCD hardware-driver header).
 */
#ifndef LCD_SHIM_H_
#define LCD_SHIM_H_
#include "hdsLcd.h"
#endif
