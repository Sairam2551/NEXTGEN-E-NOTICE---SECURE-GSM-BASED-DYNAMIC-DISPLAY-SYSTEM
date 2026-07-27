#include "types.h"           
#include "dotmatrix.h"       
#include "i2c_defines.h"    

#include <LPC21xx.h>         

int count = 50000;           // Counter used for EEPROM connection timeout

// Function to initialize the I2C peripheral
void init_i2c(void)
{
  PINSEL0 |= SCL_0_2 | SDA_0_3;    // Configure P0.2 as SCL and P0.3 as SDA

  I2SCLH = I2C_DIVIDER;            // Set SCL high time

  I2SCLL = I2C_DIVIDER;            // Set SCL low time

  I2CONSET = 1 << I2EN_BIT;        // Enable the I2C peripheral
}

// Function to generate the I2C START condition
void i2c_start(void)
{
   I2CONSET = 1 << STA_BIT;        // Generate START condition

   while((((I2CONSET >> SI_BIT) & 1) == 0) && count) // Wait until SI flag is set or timeout occurs
   {
       //Display("eeprom connected ",100); // Optional debug message
       //Display("eeprom connected ",100); // Optional debug message
       count--;                          // Decrement timeout counter
   }

   if(count == 0)                        // If timeout occurs
   {
       Display("eeprom not connected ",100); // Display EEPROM connection error
   }

   I2CONCLR = 1 << STAC_BIT;             // Clear START condition bit
}

// Function to generate the I2C REPEATED START condition
void i2c_restart(void)
{
   I2CONSET = 1 << STA_BIT;              // Generate repeated START

   I2CONCLR = 1 << SIC_BIT;              // Clear SI flag

   while (((I2CONSET >> SI_BIT) & 1) == 0); // Wait until SI flag is set

   I2CONCLR = 1 << STAC_BIT;             // Clear START bit
}

// Function to generate the I2C STOP condition
void i2c_stop(void)
{
   I2CONSET = 1 << STO_BIT;              // Generate STOP condition

   I2CONCLR = 1 << SIC_BIT;              // Clear SI flag
}

// Function to transmit one byte over I2C
void i2c_write(u8 dat)
{
  I2DAT = dat;                           // Load data into I2C data register

  I2CONCLR = 1 << SIC_BIT;               // Clear SI flag to start transmission

  while (((I2CONSET >> SI_BIT) & 1) == 0); // Wait until transmission completes
}

// Function to receive one byte and send NACK
u8 i2c_nack(void)
{
  I2CONCLR = 1 << SIC_BIT;               // Clear SI flag

  while (((I2CONSET >> SI_BIT) & 1) == 0); // Wait until data is received

  return I2DAT;                          // Return received data
}

// Function to receive one byte and send ACK
u8 i2c_mack(void)
{
  I2CONSET = 1 << AA_BIT;                // Enable ACK generation

  I2CONCLR = 1 << SIC_BIT;               // Clear SI flag

  while (((I2CONSET >> SI_BIT) & 1) == 0); // Wait until data is received

  I2CONCLR = 1 << AA_BIT;                // Clear ACK bit after receiving data

  return I2DAT;                          // Return received data
}
