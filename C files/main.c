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

u8 Invalid[300] = "";                           // Buffer to store invalid SMS or number
u8 stored_msg[400] = "    MESSAGE WAITING  ";   // Default message displayed on dot matrix
u8 new_msg[512];                               // Buffer to store newly received SMS
u8 auth_number[] = "9347062370";               // Authorized mobile number
extern u8 sms_flag;                            // Flag set when a new SMS is received
extern u32 index;                              // UART receive buffer index

// Function to initialize all peripherals
void init_sym()
{
    UART0_Init();                              // Initialize UART0 for GSM communication

    init_i2c();                                // Initialize I2C interface

    Init_dm_rows();                            // Initialize Dot Matrix display

    gsm_init();                                // Initialize GSM module

    send_sms(auth_number,                      // Send startup SMS to authorized user
             "PLEASE ENSURE THE TRANSMITTED DATA DOES NOT EXCEED 140 CHARACTERS.\r\n",
             Invalid);
}

int main(void)
{
    s32 N_Bytes = 100;                         // Variable to store message length

    init_sym();                                // Initialize all peripherals

    // Check if a message is already stored in EEPROM
    if((i2c_eeprom_randomread(I2C_EEPROM_SA1, EE_MSGI)) == '1')
        EEPROM_Read(I2C_EEPROM_SA1, EE_MSG, stored_msg, N_Bytes);

    // Check if an authorized mobile number is stored in EEPROM
    if((i2c_eeprom_randomread(I2C_EEPROM_SA1, EE_MOBI)) == '2')
        EEPROM_Read(I2C_EEPROM_SA1, EE_MOB, auth_number, 11);

    while(1)                                   // Infinite loop
    {
        index = 0;                             // Reset UART receive index

        memset(rx_buf, '\0', 512);             // Clear UART receive buffer

        do
        {
            Display(stored_msg, 500);          // Continuously display stored message
        }
        while(sms_flag == 0);                  // Continue until a new SMS arrives

        sms_flag = 0;                          // Clear SMS received flag

        Read_sms(new_msg);                     // Read the received SMS

        // Verify the received SMS format
        switch(verify_format(new_msg, auth_number))
        {
            // Valid Display Message Command
            case 1:

                extract_content(new_msg, stored_msg);     // Extract display message

                N_Bytes = mystrlen(stored_msg);           // Find message length

                i2c_eeprom_bytewrite(I2C_EEPROM_SA1,
                                     EE_MSGI,
                                     '1');                // Store message indicator

                EEPROM_write(I2C_EEPROM_SA1,
                             EE_MSG,
                             stored_msg,
                             N_Bytes);                    // Store message in EEPROM

                delete_sms();                             // Delete processed SMS

                break;

            // Valid Mobile Number Update Command
            case 2:

                extract_num(new_msg, auth_number);        // Extract new mobile number

                i2c_eeprom_bytewrite(I2C_EEPROM_SA1,
                                     EE_MOBI,
                                     '2');                // Store number indicator

                EEPROM_write(I2C_EEPROM_SA1,
                             EE_MOB,
                             auth_number,
                             11);                         // Store new number in EEPROM

                delete_sms();                             // Delete processed SMS

                break;

            // Authorized sender but invalid command format
            case 3:

                Invalid_msg(new_msg, Invalid);            // Extract invalid message

                send_sms(auth_number,
                         "Not a valid format",
                         "\r\ncorrect format is 1212Dmsg(.)");

                delete_sms();                             // Delete processed SMS

                break;

            // Unauthorized sender
            case 4:

                Invalid_num(new_msg, Invalid);            // Extract sender's number

                send_sms(auth_number,
                         "Invalid access number\r\n",
                         Invalid);                        // Notify authorized user

                //}

                delete_sms();                             // Delete processed SMS
                break;
        }
    }
}
