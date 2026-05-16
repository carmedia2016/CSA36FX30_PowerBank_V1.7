    /* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __csa36fx30_HDIV_H
#define __csa36fx30_HDIV_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "csa36fx30.h"

/** @addtogroup Hdiv
  * @{
  */

/*******************  SYST_CSR register Bit definition ********************/
#define HDIV_DIVSYS_DIV0              ((u8)0x02)

FlagStatus HDIV_Int(int32_t dividend, int16_t divisor,int32_t *QuoDate,int32_t *RemDate);
#endif

