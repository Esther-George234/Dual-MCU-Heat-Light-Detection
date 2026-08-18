/*
 * UART.c
 *
 * Created: 8/15/2025 3:10:49 PM
 *  Author: BS
 */ 
#include "UART.h"
void UART_Init(void)
{
	//1- Set Baud Rate 51 ---> 9600 BaudRate
	UBRRL = 51;
	//2- enable normal mode
	CLR_BIT(UCSRA,U2X);
	//3- set Frame default (data (8) stop (1) no parity)
 UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
	//4- Enable Sending   - Rec
	SET_BIT(UCSRB,TXEN);
	SET_BIT(UCSRB,RXEN);
}
void UART_Send(uint8_t data)
{
	//Busy wait until UDRE Flag = 1
	while(! GET_BIT(UCSRA,UDRE));  //UDRE= 1 when UDR is Empty
	UDR = data;
}

uint8_t UART_REC()
{
	// wait until UDR is Empty (RXC = 1 when data is received)
	while(! GET_BIT(UCSRA,RXC));
	return UDR;
}
static u8 floatBuf[4];

void UART_Sendfloat(f16 data)
{
	u8 i;
	memcpy(floatBuf,&data,4);
	for(i=0;i<4;i++)
	{
		UART_Send(floatBuf[i]);
	}
}

f16 UART_Receivefloat(void)
{
	u8 i;
	f16 data;
	for(i=0;i<4;i++)
	{
		floatBuf[i]=UART_REC();
	}
	memcpy(&data,floatBuf,4);
	return data;
}

