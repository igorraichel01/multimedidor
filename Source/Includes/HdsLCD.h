/*
 * HdsLCD.h — case-sensitivity shim for GCC build
 *
 * specialchars.c uses #include "HdsLCD.h" while the actual header is
 * named hdsLcd.h (lowercase).  This shim restores compatibility.
 */
#ifndef HDSLCD_SHIM_H_
#define HDSLCD_SHIM_H_

#include "hdsLcd.h"

#endif /* HDSLCD_SHIM_H_ */
