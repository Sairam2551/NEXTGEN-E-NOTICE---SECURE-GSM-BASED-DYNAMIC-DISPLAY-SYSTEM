#include "i2c.h"
#include "delay.h"
void i2c_eeprom_bytewrite(u8 slaveAddr,u16 wBufAddr,u8 dat);

void EEPROM_write(u8 slaveAddr,u16 wBufStartAddr,u8 *p,u8 nBytes) 
{ 
  int i=0;
  for(i=0;p[i];i++)
  {
	  i2c_eeprom_bytewrite(slaveAddr,wBufStartAddr++,p[i]);
  }
  i2c_eeprom_bytewrite(slaveAddr,wBufStartAddr++,'#');
}			  


void EEPROM_Read(u8 slaveAddr,u16 rBufStartAddr,u8 *p,u8 nBytes) 
{ 
   u8 i; 
   i2c_start();	 
   i2c_write(slaveAddr<<1); 
 
   i2c_write(rBufStartAddr>>8);

   i2c_write(rBufStartAddr); 

    i2c_restart();	 

    i2c_write(slaveAddr<<1|1);

   for(i=0;i<nBytes;i++) 
   { 

    p[i]=i2c_mack();

	 if(p[i]=='#')
	 {
	       break;	
     } 

   }

   p[i]='\0';

  i2c_nack(); 

   i2c_stop(); 

}
void i2c_eeprom_bytewrite(u8 slaveAddr,u16 wBufAddr,u8 dat)
{
    i2c_start();
    i2c_write(slaveAddr<<1);
    i2c_write(wBufAddr>>8);
    i2c_write(wBufAddr);
    i2c_write(dat);
    i2c_stop();
    delay_ms(10);
}
u8 i2c_eeprom_randomread(u8 slaveAddr,u8 rBufAddr)
{
    u8 dat;
    i2c_start();
    i2c_write(slaveAddr<<1);
    i2c_write(rBufAddr>>8);	 
    i2c_write(rBufAddr);
    i2c_restart();
    i2c_write(slaveAddr<<1|1);
    
    dat=i2c_nack();
    i2c_stop();
    return dat;
}
