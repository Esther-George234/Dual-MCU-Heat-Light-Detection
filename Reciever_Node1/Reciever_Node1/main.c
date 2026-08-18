/*
 * Reciever_Node1.c
 *
 * Created: 8/16/2025 4:06:58 PM
 * Author : BS
 */ 
#include "LCD.h"
#include "EX_Interrupt.h"
#include "UART.h"
#include "SENSORS.h"
#include "DIO_Interface.h"
#define F_CPU	8000000UL
volatile u8 button_flag=1;
 volatile u8 overheat_flag = 0;
int main(void)
{
	LCD_Init();
	UART_Init();
	f16 t=0, ldr=0;
	interrupt_Init(IPD,INT_0,FALLING);
	while (1) {

		t= UART_Receivefloat();
		ldr= UART_Receivefloat();
		if (button_flag==1)
		{
	            if (t >= 29.0 && overheat_flag == 0) {
		            overheat_flag = 1; 
		            LCD_CLEAR();
		            LCD_Print_String("OVERHEAT!");
		            _delay_ms(200);
		            LCD_CLEAR();
		            LCD_Print_String("Fan: ON");
		            digitalWrite(PB,3,HIGH);
		            _delay_ms(200);

		            LCD_CLEAR(); 
	            }
	            else if (t < 29.0 && overheat_flag==1) {
		            overheat_flag = 0;   
		            LCD_CLEAR();
		            LCD_Print_String("No overheat");
		            _delay_ms(200);
		            LCD_CLEAR();
		            LCD_Print_String("Fan: OFF");
		            digitalWrite(PB,3,LOW);
					_delay_ms(200);
					LCD_CLEAR();
	            }

			LCD_GOTO(0,0);
			LCD_Print_String("Temp=");
			LCD_Printfloat(t);
			LCD_GOTO(1,0);
			LCD_Print_String("LDR=");
			LCD_Printfloat(ldr);
			
		}


	}
	}
ISR(INT0_vect){
	button_flag=!button_flag;
}


