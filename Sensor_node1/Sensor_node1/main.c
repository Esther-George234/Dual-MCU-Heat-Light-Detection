/*
 * Sensor_node1.c
 *
 * Created: 8/16/2025 3:59:45 PM
 * Author : BS
 */ 
#include "ADC.h"
#include "EX_Interrupt.h"
#include "UART.h"
#include "SENSORS.h"
#include "LCD.h"
#define F_CPU	8000000UL
volatile f16 LM_Read=0;
volatile f16 LDR_val=0;
volatile u8 read_flag = 0;
ISR(TIMER0_OVF_vect){
	static u32 c1 = 0;
	c1++;
	if (c1 >= 31250) {
		c1 = 0;
		read_flag = 1;
	}
}
int main(void)
{
		ADC_Init();
		UART_Init();
			sei();         //set prescaler -->  no prescaling  working with 8MHz to get ovfs for 1 sec --> 31250 ovf
			TCCR0=0x01;
			//set tcnt to start timer
			TCNT0=0;
			TIMSK=0x01;

	while (1)
	{
			   if (read_flag)
			   {
				   read_flag = 0; 
				   LM_Read=Temp_Read(ADC_VOLT(ADC_READ(0)));
				   LDR_val=LDR_Read(ADC_VOLT(ADC_READ(1)));
				   		UART_Sendfloat(LM_Read);
				   		UART_Sendfloat(LDR_val);
			   }

		
	}
}




