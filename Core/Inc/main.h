#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f7xx_hal.h"

#define FB0_ADDRESS 0xC0000000
#define FB1_ADDRESS 0xC0C00000

void Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
