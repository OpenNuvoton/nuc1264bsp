/**************************************************************************//**
 * @file     hdiv.h
 * @version  V3.00
 * @brief    Hardware Divider(HDIV) driver header file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#ifndef __HDIV_H__
#define __HDIV_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif


/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup HDIV_Driver HDIV Driver
  @{
*/

/** @addtogroup HDIV_EXPORTED_FUNCTIONS HDIV Exported Functions
  @{
*/

int32_t HDIV_Div(int32_t x, int16_t y);
int16_t HDIV_Mod(int32_t x, int16_t y);

/*@}*/ /* end of group HDIV_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group HDIV_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */

#ifdef __cplusplus
}
#endif

#endif  /* __HDIV_H__ */
