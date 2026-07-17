#include <string.h>
#include "uart.h"
#include "types.h"
#include "delay.h"
#include "i2c_eeprom.h"
#include "gsm.h"
#include "fun.h"
#include "i2c_eeprom_defines.h"
#include "dotmatrix.h"
#include "i2c.h"

u8 Invalid[300]="";
u8 stored_msg[400]="    MESSAGE WAITING  ";
u8 new_msg[512];
u8 auth_number[] ="9347062370";
extern u8 sms_flag;
extern u32 index;

void init_sym()
{
    UART0_Init();
    init_i2c();
    Init_dm_rows();
    gsm_init();
	 send_sms(auth_number,"PLEASE ENSURE THE TRANSMITTED DATA DOES NOT EXCEED 140 CHARACTERS.\r\n",Invalid);
}
				 
int main(void)
{
    s32 N_Bytes=100;

    init_sym();

	if((i2c_eeprom_randomread(I2C_EEPROM_SA1,EE_MSGI))=='1')
        	EEPROM_Read(I2C_EEPROM_SA1,EE_MSG,stored_msg,N_Bytes);

	if((i2c_eeprom_randomread(I2C_EEPROM_SA1,EE_MOBI))=='2')
       	EEPROM_Read(I2C_EEPROM_SA1,EE_MOB,auth_number,11);

   while(1)
   {
    index=0;
	memset(rx_buf,'\0',512);
    do
    {
       Display(stored_msg,500);
	}while(sms_flag==0);
			sms_flag=0;
		    Read_sms(new_msg);
	 		
           switch(verify_format(new_msg,auth_number))
           {
              case 1:extract_content(new_msg,stored_msg);
		       N_Bytes=mystrlen(stored_msg);
		       i2c_eeprom_bytewrite(I2C_EEPROM_SA1, EE_MSGI, '1');
		       EEPROM_write(I2C_EEPROM_SA1,EE_MSG,stored_msg,N_Bytes);
		       delete_sms();			 
		       break;
		      case 2:extract_num(new_msg,auth_number);
		       i2c_eeprom_bytewrite(I2C_EEPROM_SA1, EE_MOBI, '2');
		       EEPROM_write(I2C_EEPROM_SA1, EE_MOB, auth_number,11);
		       delete_sms();
		       break;
		      case 3: Invalid_msg(new_msg,Invalid);
	           send_sms(auth_number,"Not a valid format","\r\ncorrect format is 1212Dmsg(.)" );
           	   delete_sms();
	        	break;
		      case 4:Invalid_num(new_msg,Invalid);
			           //if(check(new_msg)){
				       //send_sms(auth_number,"PLEASE ENSURE THE TRANSMITTED DATA DOES NOT EXCEED 140 CHARACTERS.\r\n",Invalid);     
				//}else{
		       send_sms(auth_number,"Invalid access number\r\n",Invalid);
             // }
			   delete_sms();
       	       break;
			  // default:
			  		     
                     //delete_sms();

        	}
    }
}
