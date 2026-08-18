/*
 * LM35.h
 *
 * Created: 8/11/2025 6:10:07 PM
 *  Author: BS
 */ 


#ifndef LM35_H_
#define LM35_H_
#include "utils.h"
#include "ADC.h"
#include "stdTypes.h"
#include "memMap.h"
#include "DIO_Interface.h"
#include <math.h>
f16 Temp_Read(f16 volt);
f16 LDR_Read(f16 volt);


#endif /* LM35_H_ */