#include "uart_def.h"      
#include <LPC21xx.H>       
#include "types.h"         
#include <string.h>        
#include "delay.h"         
#include "fun.h"           

u8 rx_buf[400],new_var;    // UART receive buffer and interrupt identification register value
u32 index;                 // Index for storing received UART data
u8 sms_flag=0,t_flag,ch;   // sms_flag: New SMS flag, t_flag: Transmission complete flag, ch: Received character

// UART0 Interrupt Service Routine
void UART0_interrupt(void) __irq
{
	new_var=U0IIR;                         // Read UART Interrupt Identification Register

	if((new_var & 0x04))                   // Check if Receive Data Available interrupt occurred
	{
		ch=U0RBR;                          // Read received character from UART Receive Buffer Register

		if(index<300)                      // Ensure buffer does not overflow
		{
			rx_buf[index++]=ch;            // Store received character into receive buffer

			if(strstr((s8*)rx_buf,"+CMTI")) // Check if GSM indicates a new SMS
			{
			   sms_flag=1;                // Set SMS received flag
			}

			/*if(strcmp((s8*)rx_buf,"+CLIP")) // Check for incoming call (optional)
			{
			    UART0_Str("ATH\r\n");       // Send command to reject call
				memset(rx_buf,'\0',300);    // Clear receive buffer
			}*/
	
		}
	}
	else if(new_var &0x02)                // Check if THRE (Transmit Holding Register Empty) interrupt occurred
	{
		t_flag=1;                         // Set transmission complete flag
	}

	VICVectAddr=0;                        // Inform VIC that interrupt servicing is complete
}

// Function to initialize UART0
void UART0_Init()
{
	PINSEL0 |= (TXD0_EN | RXD0_EN);       // Configure TXD0 and RXD0 pins

	U0LCR = (WORD_LEN_SEL | (1<<DLAB_BIT)); // Enable DLAB and set word length (8-bit)

	U0DLL = 97;                           // Set baud rate divisor low byte (9600 bps)

	U0DLM = 0;                            // Set baud rate divisor high byte

	U0LCR &= ~(1<<DLAB_BIT);              // Disable DLAB to access normal UART registers

	VICVectAddr0 = (unsigned)UART0_interrupt; // Assign UART ISR address to VIC

	VICVectCntl0 = 0x20 | UART0_CHNO;     // Enable UART interrupt slot and assign channel number

	VICIntEnable = 1<<UART0_CHNO;         // Enable UART interrupt in VIC

	U0IER = RBR_INTERRUPT_EN|THRE_INTERRUPT_EN; // Enable Receive and Transmit interrupts
}

// Function to transmit one character through UART
void UART0_Tx(u8 ch)
{
	t_flag = 0;                           // Clear transmission flag

	U0THR = ch;                           // Load character into Transmit Holding Register

	while(t_flag == 0);	                  // Wait until transmission completes
}

// Function to transmit a string through UART
void UART0_Str(u8 *str)
{
	while(*str)                           // Repeat until NULL character

	UART0_Tx(*str++);	                  // Transmit one character and move to next
}

// Function to receive one character through UART (Polling Method)
char UART0_Rx(void)
{
	while (!(U0LSR & 0x01));              // Wait until data is available in Receive Buffer

	return (U0RBR);                       // Return received character
}
