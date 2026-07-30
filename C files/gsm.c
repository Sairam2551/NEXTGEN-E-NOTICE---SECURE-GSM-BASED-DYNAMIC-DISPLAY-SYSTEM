#include "uart.h"          
#include "types.h"         
#include <string.h>        
#include <LPC21xx.H>       
#include "gsm.h"           
#include "dotmatrix.h"     
#include "delay.h"         

extern u32 index;          // UART receive buffer index

// Function to initialize the GSM module
void gsm_init(void)
{
  //while(strstr((char*)rx_buf,"+PBREADY")==0);   // Wait until GSM module is ready (optional)

   		index=0;                         // Reset receive buffer index
   		memset(rx_buf,'\0',300);         // Clear receive buffer
   		UART0_Str("AT\r\n");            // Send AT command to check GSM communication
  	 	//while(index<3);                 // Wait for response (commented)
   		delay_s(2);                     // Wait for GSM response
   		//delay_ms(500);                 // Alternative delay (commented)
   		rx_buf[index]='\0';             // Null terminate received data

   		if(strstr((char*)rx_buf,"OK"))  // Check whether GSM replied with "OK"
   		{
	  		index=0;memset(rx_buf,'\0',300); // Reset index and clear buffer
	  		UART0_Str("ATE0\r\n");           // Disable command echo

   	  		while(index<3);                 // Wait for response

	  		//delay_s(2);                    // Alternative delay (commented)

   	  		delay_ms(500);                  // Wait 500 ms

   	 		 rx_buf[index]='\0';           // Null terminate response

	  		if(strstr((s8*)rx_buf,"OK"))    // Check response
	  		{

	  			index=0;memset(rx_buf,'\0',300); // Reset buffer
	  			UART0_Str("AT+CMGF=1\r\n");      // Set SMS text mode

   	  		//	while(index<3);              // Wait for response (commented)

				delay_s(2);                    // Wait for GSM response

   	  			delay_ms(500);               // Extra delay

   	  			rx_buf[index]='\0';          // Null terminate response

				if(strstr((s8*)rx_buf,"OK")) // Check response
				{
			      	index=0;memset(rx_buf,'\0',300); // Reset buffer

	  				UART0_Str("AT+CNMI=2,1,0,0,0\r\n"); // Enable new SMS indication

   	  				while(index<4);          // Wait for response

					 // delay_s(2);           // Alternative delay (commented)

   	  				delay_ms(1100);         // Wait for response completion

   	  				rx_buf[index]='\0';     // Null terminate response

					  if(strstr((char*)rx_buf,"OK")) // Check response
			   		    Display(" GSM INIT SUCCESS ",300); // Display success message
					   else
					     Display("  GSM INIT TEXT MODE ERROR ",100); // Display text mode error
				}
				else
					Display("  GSM INIT ERROR ",100); // Display initialization error

	     }
	 	else
		    Display("  GSM INIT SMS EDRROR ERROR ",100); // Display SMS mode error

   	   }
   	    else
   	       Display("  GSM INIT ERROR NOT CONNECTED  ",100); // GSM not responding

}

// Function to send an SMS
void send_sms(u8 *num, u8 *info,u8 *msg)
{
            index=0;memset(rx_buf,'\0',300); // Reset index and clear buffer

	  		UART0_Str("AT+CMGS=\"");        // Send SMS command

    		UART0_Str(num);                // Send destination mobile number

    		UART0_Str("\"\r\n");           // End command

			delay_ms(500);               // Wait for '>' prompt

			index=0;                     // Reset receive index

			UART0_Str(info);             // Send information text

			UART0_Str(msg);              // Send message text

			UART0_Tx(0x1A);              // Send Ctrl+Z to transmit SMS

			delay_ms(5000);              // Wait for SMS transmission

   	  		while(index<3);              // Wait for response

	    	//delay_s(2);                 // Alternative delay (commented)

   	  		rx_buf[index]='\0';          // Null terminate response

			if(strstr((s8*)rx_buf,"OK")) // Check if SMS sent successfully
			{
                   //msg successfully sent
				   UART0_Str("MESSAGE SENT \r\n"); // Print confirmation

                   //delay_ms(2000);      // Optional delay
			}

}

// Function to delete SMS from SIM memory
void delete_sms(void)
{
    index=0;memset(rx_buf,0,300);    // Reset index and clear buffer

    UART0_Str("AT+CMGD=1\r\n");      // Delete SMS stored at location 1

    //delay_ms(2000);                 // Optional delay

	delay_ms(1000);                  // Wait for delete operation

    while(index<3);                  // Wait for GSM response
}

// Function to read SMS from SIM memory
void Read_sms(u8 *sms)
{

   index=0;                          // Reset receive index

   memset(rx_buf,'\0',300);          // Clear receive buffer

   UART0_Str("AT+CMGR=1\r\n");       // Read SMS from location 1

   //delay_ms(1000);                 // Optional delay

   while(index<3);                   // Wait for response

   delay_s(2);                       // Wait for complete SMS reception

   rx_buf[index]='\0';               // Null terminate received data

   if(strstr((s8*)rx_buf,"OK"))      // Check if SMS was read successfully

	strcpy((char*)sms,(char*)rx_buf); // Copy SMS into user buffer
}
