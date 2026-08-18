/*
 * LM35.c
 *
 * Created: 8/11/2025 6:09:50 PM
 *  Author: BS
 */ 
#include "SENSORS.h"
f16 Temp_Read(f16 volt){

	// we need voltage value to get temperature 10mV=0.01v ---> 1 celsius (datasheet info)
	f16 temp= (f16) (volt/0.01) ;
	return temp;
	
}



f16 LDR_Read(f16 volt) {
				//ldr k=r1 * L1^0.7=82.595K Lux=(Rf?Vout?K(Vcc??Vout?)?)?1?  , K from calculations=80700 , Rf: fixed resistor
		const f16 R_FIXED = 1000.0f;      
		const f16 VCC     = 5.0f;        
		const f16 K_LDR   = 127029.355f;
		const f16 GAMMA   = 0.855f;


		if (volt <= 0.0001f) return 0.0f;
		if (volt >= (VCC - 0.0001f)) return 0.0f;

		f16 Rldr = R_FIXED * (volt / (VCC - volt));
		if (Rldr <= 0.0f) return 0.0f;

		f16 lux = powf((K_LDR / Rldr), (1.0f / GAMMA));
		return lux;
	}
	


