/**************************************************************************//**
 * @file     hdiv.c
 * @version  V3.00
 * @brief    Hardware Divider(HDIV) driver source file
 *
 * @copyright SPDX-License-Identifier: Apache-2.0
 * @copyright Copyright (c) 2026 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include <stdlib.h>
#include "hdiv.h"

/** @addtogroup LLSI_Y_Cable_Library_Driver LLSI Y-cable Library Driver
  @{
*/

/** @addtogroup HDIV_Driver HDIV Driver
  @{
*/

/** @addtogroup HDIV_EXPORTED_FUNCTIONS HDIV Exported Functions
  @{
*/

/**
  * @brief  Perform hardware division (quotient).
  * @param[in]  x The dividend.
  * @param[in]  y The divisor.
  * @return The quotient of x divided by y.
  * @details This function returns the quotient of the division x / y.
  */
int32_t HDIV_Div(int32_t x, int16_t y)
{
    return (x / y);
}

/**
  * @brief  Perform hardware division (remainder).
  * @param[in]  x The dividend.
  * @param[in]  y The divisor.
  * @return The remainder of x divided by y.
  * @details This function returns the remainder of the division x % y.
  */
int16_t HDIV_Mod(int32_t x, int16_t y)
{
    return (x % y);
}

/*@}*/ /* end of group HDIV_EXPORTED_FUNCTIONS */

/*@}*/ /* end of group HDIV_Driver */

/*@}*/ /* end of group LLSI_Y_Cable_Library_Driver */
