#include <LPC21xx.H>
#include "delay.h"
#include "defines.h"
#include "types.h"
//74HC164 SPO shift register1 connections
#define SIN_1 8
#define CP_1  9

//74HC164 SPO shift register2 connections
#define SIN_2 10
#define CP_2  11

//74HC164 SPO shift register3 connections
#define SIN_3 12
#define CP_3  13

//74HC164 SPO shift register4 connections
#define SIN_4 14
#define CP_4  15

void Init_SIPO_74HC164(void)
{
	SETBIT(IODIR0,SIN_1);
	SETBIT(IODIR0,CP_1);
	SETBIT(IODIR0,SIN_2);
	SETBIT(IODIR0,CP_2);
	SETBIT(IODIR0,SIN_3);
	SETBIT(IODIR0,CP_3);
	SETBIT(IODIR0,SIN_4);
	SETBIT(IODIR0,CP_4);
}

void SIPO_74HC164_1(u8 sDat)
{
	u8 i;
	
	for(i=0;i<8;i++)
	{
	  WRITEBIT(IOPIN0,SIN_1,((sDat>>(7-i))&1));
	  IOCLR0 = 1<<CP_1;
	  delay_us(1);
	  IOSET0 = 1<<CP_1;
	  delay_us(1);
	}
}

void SIPO_74HC164_2(u8 sDat)
{
        u8 i;
	
	for(i=0;i<8;i++)
	{
	  WRITEBIT(IOPIN0,SIN_2,((sDat>>(7-i))&1));
	  IOCLR0 = 1<<CP_2;
	  delay_us(1);
	  IOSET0 = 1<<CP_2;
	  delay_us(1);
	}	
}

void SIPO_74HC164_3(u8 sDat)
{
	u8 i;
	
	for(i=0;i<8;i++)
	{
	 WRITEBIT(IOPIN0,SIN_3,((sDat>>(7-i))&1));
	 IOCLR0 = 1<<CP_3;
	 delay_us(1);
	 IOSET0 = 1<<CP_3;
	 delay_us(1);
	}	
}

void SIPO_74HC164_4(u8 sDat)
{
	u8 i;
	
	for(i=0;i<8;i++)
	{
	 WRITEBIT(IOPIN0,SIN_4,((sDat>>(7-i))&1));
	 IOCLR0 = 1<<CP_4;
	 delay_us(1);
	 IOSET0 = 1<<CP_4;
	 delay_us(1);
	}	
}
