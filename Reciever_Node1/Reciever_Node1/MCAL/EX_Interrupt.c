/*
 * EX_Interrupt.c
 *
 * Created: 8/12/2025 10:06:51 PM
 *  Author: BS
 */ 

#include "EX_Interrupt.h"
#include "stdTypes.h"
#include "utils.h"

void interrupt_Init(INT_Port port,u8 pin,INT_Mode mode)
{
	switch(port)
	{
		case IPD:
		switch(pin)
		{
			case INT_0:
			SET_BIT(GICR,6);
			CLR_BIT(DDRD,INT_0);
			SET_BIT(PORTD,INT_0);
			switch(mode)
			{
				case RISING:
				SET_BIT(MCUCR,0);
				SET_BIT(MCUCR,1);
				break;
				
				case FALLING:
				CLR_BIT(MCUCR,0);
				SET_BIT(MCUCR,1);
				break;
			}
			
			
			break;
			
			case INT_1:
			SET_BIT(GICR,7);
			CLR_BIT(DDRD,INT_1);
			SET_BIT(PORTD,INT_1);
			switch(mode)
			{
				case RISING:
				SET_BIT(MCUCR,2);
				SET_BIT(MCUCR,3);
				break;
				
				case FALLING:
				CLR_BIT(MCUCR,2);
				SET_BIT(MCUCR,3);
				break;
			}
			break;
		}
		
		break;
		
		case IPB:
		SET_BIT(GICR,5);
		CLR_BIT(DDRB,INT_2);
		SET_BIT(PORTB,INT_2);
		switch(mode)
		{
			case RISING:
			SET_BIT(MCUCSR,6);
			break;
			
			case FALLING:
			CLR_BIT(MCUCSR,6);
			break;
		}
		
		break;
		
	}
	//3- Enable Global Interrupt
	sei();
}
