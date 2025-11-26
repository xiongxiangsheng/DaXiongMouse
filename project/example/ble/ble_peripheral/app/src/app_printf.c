/*----------------------------------------------------------------------------------------------------
    INCLUDE HEADE FILES
----------------------------------------------------------------------------------------------------*/
//#include "Includes.h"
#include "xc6xxx.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "xc_drv_uart.h"

void printf_string(char *strings)
{
	while(*strings != '\0')
	{
		xc_uart_send_byte(UART0_IDX, *strings);
		strings ++;
	}
}

void printf_int(uint32_t input_data)
{
	uint8_t temp[96];
	uint8_t i = 0;
    
	while(input_data > 0)
	{
    temp[i]=(input_data % 10) + '0';  
		input_data = input_data / 10;
		i ++;
	}
    
	for( ; i>0; i --)
	{
		xc_uart_send_byte(UART0_IDX, temp[i-1]);
	}
}
 
__RAM_CODE void printf_hex(uint32_t input_data)
{
	uint8_t temp[96];
	uint8_t i = 0;
    
	while(input_data > 0)
	{
        if((input_data % 16) > 9)
            temp[i]=(input_data % 16) - 10 + 'a';
        else
            temp[i]=(input_data % 16) + '0';   
		
		input_data = input_data / 16;
		i ++;
	}
    
	for( ; i>0; i --)
	{
		xc_uart_send_byte(UART0_IDX, temp[i-1]);
	}
}
int uart_printf(const char *fmt,...)
{
	char chr;
	int argint;
    char temp;

	char *argstr;
	va_list va;				
	va_start(va,fmt);		
	
	while((chr= *fmt++) != '\0')
	{
		if(chr != '%')
		{
			xc_uart_send_byte(UART0_IDX, chr);
			continue;
		}
        if(*fmt != '\0')
            temp=*fmt++;
        else
            temp='\0';
		
		switch(temp)
		{
			case '\0':
				xc_uart_send_byte(UART0_IDX, '%');
                break;
			case 'c':
				xc_uart_send_byte(UART0_IDX, va_arg(va,int));
                break;
			case 's':
				argstr = va_arg(va,char *);
				printf_string(argstr);				
			    break;
			case 'x':
			case 'X':
				argint = va_arg(va,int);
				printf_hex(argint);
		        break;
			case 'd':
				argint = va_arg(va,int);
				printf_int(argint);
		        break;
			default :		
				xc_uart_send_byte(UART0_IDX, '%');
				fmt --;
				break;
			
		}
	}
	va_end(va);		
    return 0;
}
