#include <LPC21xx.H>          
#include "delay.h"            
#include "defines.h"          
#include "types.h"           

// 74HC164 SIPO Shift Register 1 connections
#define SIN_1 8               // Serial Data Input pin for Shift Register 1
#define CP_1  9               // Clock Pulse pin for Shift Register 1

// 74HC164 SIPO Shift Register 2 connections
#define SIN_2 10              // Serial Data Input pin for Shift Register 2
#define CP_2  11              // Clock Pulse pin for Shift Register 2

// 74HC164 SIPO Shift Register 3 connections
#define SIN_3 12              // Serial Data Input pin for Shift Register 3
#define CP_3  13              // Clock Pulse pin for Shift Register 3

// 74HC164 SIPO Shift Register 4 connections
#define SIN_4 14              // Serial Data Input pin for Shift Register 4
#define CP_4  15              // Clock Pulse pin for Shift Register 4

// Function to initialize all Shift Register pins as output
void Init_SIPO_74HC164(void)
{
	SETBIT(IODIR0,SIN_1);      // Configure SIN_1 as output
	SETBIT(IODIR0,CP_1);       // Configure CP_1 as output

	SETBIT(IODIR0,SIN_2);      // Configure SIN_2 as output
	SETBIT(IODIR0,CP_2);       // Configure CP_2 as output

	SETBIT(IODIR0,SIN_3);      // Configure SIN_3 as output
	SETBIT(IODIR0,CP_3);       // Configure CP_3 as output

	SETBIT(IODIR0,SIN_4);      // Configure SIN_4 as output
	SETBIT(IODIR0,CP_4);       // Configure CP_4 as output
}

// Function to send one byte of data to Shift Register 1
void SIPO_74HC164_1(u8 sDat)
{
	u8 i;                      // Loop variable

	for(i=0;i<8;i++)           // Send all 8 bits
	{
	  WRITEBIT(IOPIN0,SIN_1,((sDat>>(7-i))&1)); // Send one bit (MSB first)

	  IOCLR0 = 1<<CP_1;        // Make clock LOW

	  delay_us(1);             // Small delay

	  IOSET0 = 1<<CP_1;        // Make clock HIGH to shift data

	  delay_us(1);             // Small delay
	}
}

// Function to send one byte of data to Shift Register 2
void SIPO_74HC164_2(u8 sDat)
{
	u8 i;                      // Loop variable

	for(i=0;i<8;i++)           // Send all 8 bits
	{
	  WRITEBIT(IOPIN0,SIN_2,((sDat>>(7-i))&1)); // Send one bit (MSB first)

	  IOCLR0 = 1<<CP_2;        // Make clock LOW

	  delay_us(1);             // Small delay

	  IOSET0 = 1<<CP_2;        // Make clock HIGH

	  delay_us(1);             // Small delay
	}
}

// Function to send one byte of data to Shift Register 3
void SIPO_74HC164_3(u8 sDat)
{
	u8 i;                      // Loop variable

	for(i=0;i<8;i++)           // Send all 8 bits
	{
	 WRITEBIT(IOPIN0,SIN_3,((sDat>>(7-i))&1)); // Send one bit (MSB first)

	 IOCLR0 = 1<<CP_3;         // Make clock LOW

	 delay_us(1);              // Small delay

	 IOSET0 = 1<<CP_3;         // Make clock HIGH

	 delay_us(1);              // Small delay
	}
}

// Function to send one byte of data to Shift Register 4
void SIPO_74HC164_4(u8 sDat)
{
	u8 i;                      // Loop variable

	for(i=0;i<8;i++)           // Send all 8 bits
	{
	 WRITEBIT(IOPIN0,SIN_4,((sDat>>(7-i))&1)); // Send one bit (MSB first)

	 IOCLR0 = 1<<CP_4;         // Make clock LOW

	 delay_us(1);              // Small delay

	 IOSET0 = 1<<CP_4;         // Make clock HIGH

	 delay_us(1);              // Small delay
	}
}
