#include "uart.h"
#include "types.h"
#include <string.h>
#include <LPC21xx.H>
#include "gsm.h"
#include "dotmatrix.h"
#include "delay.h"

extern u32 index;

void gsm_init(void)
{
  //while(strstr((char*)rx_buf,"+PBREADY")==0);

   		index=0;
   		memset(rx_buf,'\0',512);
   		UART0_Str("AT\r\n");
  	 	//while(index<3);
   		delay_s(2);
   		//delay_ms(500);
   		rx_buf[index]='\0';
   		if(strstr((char*)rx_buf,"OK"))
   		{
	  		index=0;memset(rx_buf,'\0',512);
	  		UART0_Str("ATE0\r\n");
   	  		while(index<3);
	  		//delay_s(2);
   	  		delay_ms(500);
   	 		 rx_buf[index]='\0';
	  		if(strstr((s8*)rx_buf,"OK"))
	  		{
	      
	  			index=0;memset(rx_buf,'\0',512);
	  			UART0_Str("AT+CMGF=1\r\n");
   	  		//	while(index<3);
				delay_s(2);
   	  			delay_ms(500);
   	  			rx_buf[index]='\0';
				if(strstr((s8*)rx_buf,"OK"))
				{
			      	index=0;memset(rx_buf,'\0',512);
	  				UART0_Str("AT+CNMI=2,1,0,0,0\r\n");
   	  				while(index<4);
					 // delay_s(2);
   	  				delay_ms(1100);
   	  				rx_buf[index]='\0';
					  if(strstr((char*)rx_buf,"OK"))
			   		    Display(" GSM INIT SUCCESS ",300);
					   else
					     Display("  GSM INIT TEXT MODE ERROR ",100);					 
			}
			else
				 Display("  GSM INIT ERROR ",100);
			
	     }
	 	else
		    Display("  GSM INIT SMS EDRROR ERROR ",100);
		 
   	   }
   	    else
   	       Display("  GSM INIT ERROR NOT CONNECTED  ",100); 	    
	

	 
}

void send_sms(u8 *num, u8 *info,u8 *msg)
{ 
            index=0;memset(rx_buf,'\0',512);
	  		UART0_Str("AT+CMGS=\"");
    		UART0_Str(num);
    		UART0_Str("\"\r\n");
			delay_ms(500);
			index=0;
			UART0_Str(info);
			UART0_Str(msg);

			UART0_Tx(0x1A);
			delay_ms(5000);

   	  		while(index<3);
	    	//   delay_s(2);
   	  	
   	  		rx_buf[index]='\0';
			if(strstr((s8*)rx_buf,"OK"))
			{
                   //msg successfully sent
				   UART0_Str("MESSAGE SENT \r\n");
                     //delay_ms(2000);
			
			}
 
}

void delete_sms(void)
{
    index=0;memset(rx_buf,0,512);
    UART0_Str("AT+CMGD=1\r\n");
    //delay_ms(2000);
	delay_ms(1000);
    while(index<3);
}

void Read_sms(u8 *sms)
{
   
   index=0;
   memset(rx_buf,'\0',512);
   UART0_Str("AT+CMGR=1\r\n");
  // delay_ms(1000);
   while(index<3);
   delay_s(2);
   rx_buf[index]='\0';
   if(strstr((s8*)rx_buf,"OK"))
	strcpy((char*)sms,(char*)rx_buf);
}

