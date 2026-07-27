#include "i2c.h"             
#include "delay.h"           

// Function prototype for writing one byte into EEPROM
void i2c_eeprom_bytewrite(u8 slaveAddr,u16 wBufAddr,u8 dat);

// Function to write a complete string into EEPROM
void EEPROM_write(u8 slaveAddr,u16 wBufStartAddr,u8 *p,u8 nBytes)
{
  int i=0;                                      // Loop variable

  for(i=0;p[i];i++)                             // Write characters until NULL character
  {
      i2c_eeprom_bytewrite(slaveAddr,           // EEPROM slave address
                           wBufStartAddr++,     // EEPROM memory address
                           p[i]);               // Character to write
  }

  i2c_eeprom_bytewrite(slaveAddr,               // Write end marker '#'
                       wBufStartAddr++,
                       '#');
}


// Function to read data from EEPROM
void EEPROM_Read(u8 slaveAddr,u16 rBufStartAddr,u8 *p,u8 nBytes)
{
   u8 i;                                        // Loop variable

   i2c_start();                                 // Generate START condition

   i2c_write(slaveAddr<<1);                     // Send slave address with Write bit

   i2c_write(rBufStartAddr>>8);                 // Send high byte of EEPROM address

   i2c_write(rBufStartAddr);                    // Send low byte of EEPROM address

   i2c_restart();                               // Generate Repeated START

   i2c_write(slaveAddr<<1|1);                   // Send slave address with Read bit

   for(i=0;i<nBytes;i++)                        // Read bytes from EEPROM
   {
      p[i]=i2c_mack();                          // Read one byte and send ACK

      if(p[i]=='#')                             // Stop if end marker is found
      {
          break;
      }
   }

   p[i]='\0';                                   // Add NULL terminator

   i2c_nack();                                  // Read last byte with NACK

   i2c_stop();                                  // Generate STOP condition
}


// Function to write one byte into EEPROM
void i2c_eeprom_bytewrite(u8 slaveAddr,u16 wBufAddr,u8 dat)
{
    i2c_start();                                // Generate START condition

    i2c_write(slaveAddr<<1);                    // Send slave address with Write bit

    i2c_write(wBufAddr>>8);                     // Send high byte of memory address

    i2c_write(wBufAddr);                        // Send low byte of memory address

    i2c_write(dat);                             // Write one data byte

    i2c_stop();                                 // Generate STOP condition

    delay_ms(10);                               // Wait for EEPROM internal write cycle
}


// Function to perform random read from EEPROM
u8 i2c_eeprom_randomread(u8 slaveAddr,u8 rBufAddr)
{
    u8 dat;                                     // Variable to store received data

    i2c_start();                                // Generate START condition

    i2c_write(slaveAddr<<1);                    // Send slave address with Write bit

    i2c_write(rBufAddr>>8);                     // Send high byte of memory address

    i2c_write(rBufAddr);                        // Send low byte of memory address

    i2c_restart();                              // Generate Repeated START

    i2c_write(slaveAddr<<1|1);                  // Send slave address with Read bit

    dat=i2c_nack();                             // Read one byte and send NACK

    i2c_stop();                                 // Generate STOP condition

    return dat;                                 // Return received data
}
