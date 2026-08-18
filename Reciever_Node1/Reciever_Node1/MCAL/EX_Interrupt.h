/*
 * EX_Interrupt.h
 *
 * Created: 8/12/2025 10:07:46 PM
 *  Author: BS
 */ 


#ifndef EX_INTERRUPT_H_
#define EX_INTERRUPT_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#define  F_CPU		8000000UL
#include <util/delay.h>


typedef enum
{
	IPB,
	IPD
	
}INT_Port;
typedef enum
{
	RISING,
	FALLING
	
}INT_Mode;

#define INT_0	2
#define INT_1	3
#define INT_2	2



void interrupt_Init(INT_Port port,uint8_t pin,INT_Mode mode);


#endif /* EX_INTERRUPT_H_ */ 