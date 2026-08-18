/*
 * UART.h
 *
 * Created: 8/15/2025 3:11:04 PM
 *  Author: BS
 */ 


#ifndef UART_H_
#define UART_H_
#define F_CPU	8000000UL
#include <avr/io.h>
#include "utils.h"
#include "stdTypes.h"
void UART_Init(void);
void UART_Send(uint8_t data);
uint8_t UART_REC();
f16 UART_Receivefloat(void);
void UART_Sendfloat(f16 data);
#endif /* UART_H_ */