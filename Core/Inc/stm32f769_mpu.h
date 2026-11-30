/**
  ******************************************************************************
  * @file    stm32f769_mpu.h
  * @brief   MPU configuration for STM32F769I-DISCO (SDRAM and framebuffers).
  ******************************************************************************
  * Region 0: default memory map, no access; sub-regions are masked so that the
  *           code/stack area stays reachable.
  * Region 1: SDRAM at 0xC0000000, 16 MB, cacheable and bufferable.
  * Region 2: framebuffer 0 at 0xC0000000, 4 MB, non-cacheable (DMA2D/LTDC read
  *           the pixels directly).
  * Region 3: framebuffer 1 at 0xC0C00000, 4 MB, non-cacheable.
  *
  * Must run before the D-cache is enabled and before any SDRAM access.
  ******************************************************************************
  */

#ifndef STM32F769_MPU_H
#define STM32F769_MPU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f7xx_hal.h"

void MPU_Config(void); /* Program the four regions and enable the MPU. */

#ifdef __cplusplus
}
#endif

#endif /* STM32F769_MPU_H */
