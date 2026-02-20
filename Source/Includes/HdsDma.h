#ifndef __HDSDMA
#define __HDSDMA

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

const float CTE_ALPHA_DIGITAL=1.0f;
const float CTE_ALPHA_ANALOGICO=0.001f;

void DmaStartAD();
void DmaStopAdReading();
void DmaStartAdReading(float fcte);
uint32_t DmaGetReading (uint8_t index);
void DmaEndconversion();

#ifdef __cplusplus
}
#endif

#endif


