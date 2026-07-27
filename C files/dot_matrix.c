#include "types.h"
#include <LPC21xx.H>
#include <string.h>

#include "delay.h"
#include "defines.h"
#include "sipo_74hc164.h"
#include "dot_mat_def.h"
#include "dotmatrix.h"

extern u8 sms_flag;   // Flag set when a new SMS is received

/** 
 * Font array is connected to P0.0 to P0.6
 */

void Init_dm_rows(void)
{
    // Initialize all 74HC164 Shift Registers
    Init_SIPO_74HC164();

    // Configure dot matrix row pins as output
    WRITEBYTE(IODIR0, ROWS, 0xFF);
}

void display_str(u8 *str, u32 delay)
{
    u8 i;
    u32 d;

    // Repeat the display for the specified delay time
    for(d = 0; d < delay; d++)
    {
        // Scan all 8 rows of the dot matrix
        for(i = 0; i < 8; i++)
        {
            // Stop displaying if a new SMS has arrived
            if(sms_flag == 1)
                break;

            // Turn OFF all rows before updating columns
            WRITEBYTE(IOPIN0, ROWS, 0x00);

            // Send font data of four characters
            // to four cascaded 74HC164 shift registers
            SIPO_74HC164_1(font[str[0] - 32][i]);
            SIPO_74HC164_2(font[str[1] - 32][i]);
            SIPO_74HC164_3(font[str[2] - 32][i]);
            SIPO_74HC164_4(font[str[3] - 32][i]);

            // Enable the current row
            WRITEBYTE(IOPIN0, ROWS, (1 << i));

            // Small delay for persistence of vision
            delay_us(40);
        }
    }
}

void Display(u8 *ptr, u32 num)
{
    s32 j;
    u32 len;

    // Find the length of the string
    len = mystrlen(ptr);

    // Display four characters at a time to create scrolling effect
    for(j = 0; j < len - 3; j++)
    {
        // Stop scrolling if a new SMS has arrived
        if(sms_flag == 1)
            break;

        // Display current 4-character window
        display_str(ptr + j, 500);
    }
}

u32 mystrlen(u8 *str)
{
    u32 i, cnt = 0;

    // Count characters until NULL terminator
    for(i = 0; str[i] != '\0'; i++)
        cnt++;

    // Return total string length
    return cnt;
}
