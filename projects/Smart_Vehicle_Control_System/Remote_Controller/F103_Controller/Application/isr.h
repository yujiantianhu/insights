//#############################################################################
//
//! \file    isr.h
//!
//! \brief   Interrupt Service Routine
//!
#ifndef _ISR_H_
#define _ISR_H_

// **************************************************************************
// the includes
#include <stdint.h>

// driver
#include "System.h"
#include "GPIO.h"
#include "USART.h"
#include "Zigbee.h"
#include "Extern_Key.h"
#include "rtthread.h"

#ifdef __cplusplus
extern "C" {
#endif

// isr API
//! \brief     isr
//! \param[in] None
//! \param[out] None
//extern interrupt void isr(void);

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None


#ifdef __cplusplus
}
#endif // extern "C"


#endif  // end of _EXAMPLE_H_ definition

