#include <string.h>
#include "fun.h"

// Verifies whether the received SMS is from the authorized number
// and checks whether it contains a valid command.
int verify_format(u8 *msg, u8 *Author_num)
{
    // Check if the SMS contains the authorized mobile number
    if(strstr((s8*)msg, (s8*)Author_num))
    {
        // Check for Display command (1212D) ending with '.'
        if((strstr((s8*)msg, "1212D")) && (strstr((s8*)msg, ".")))
        {
            return 1;
        }
        // Check for Mobile Number command (1212M) ending with '.'
        else if((strstr((s8*)msg, "1212M")) && (strstr((s8*)msg, ".")))
        {
            return 2;
        }
        // Authorized sender, but invalid command format
        else
        {
            return 3;
        }
    }
    // SMS is not from the authorized number
    else
        return 4;
}

// Extracts the display message after the "1212D" command
void extract_content(u8 *msg1, u8 *output)
{
    u32 i, j = 0;
    s8 *msg = NULL;

    // Clear the output buffer
    memset(output, '\0', 400);

    // Find the "1212D" command in the SMS
    msg = strstr((s8*)msg1, "1212D");

    // Copy characters until '.' is encountered
    for(i = 3; msg[i] != '.'; i++)
    {
        // Add leading spaces for better display alignment
        if(i < 5)
            output[j++] = ' ';

        // Replace special characters with space
        else if(msg[i] == '\f' || msg[i] == '\n' ||
                msg[i] == '\r' || msg[i] == '\t' ||
                msg[i] == ' ')
        {
            output[j++] = ' ';
        }
        // Copy normal characters
        else
            output[j++] = msg[i];
    }

    // Append extra spaces for smooth scrolling
    output[j++] = ' ';
    output[j++] = ' ';
    output[j++] = ' ';
    output[j++] = ' ';

    // Null terminate the string
    output[j] = '\0';
}

// Extracts the mobile number after the "1212M" command
void extract_num(u8 *msg1, u8 *num)
{
    u32 i, j = 0;
    s8 *msg = (s8*)msg1;

    // Find the "1212M" command
    msg = strstr((s8*)msg1, "1212M");

    // Copy digits until '.' is encountered
    for(i = 5; msg[i] != '.'; i++)
    {
        num[j++] = msg[i];
    }

    // Null terminate the extracted number
    num[j] = '\0';
}

// Extracts the invalid message content from the received SMS
void Invalid_msg(u8 *msg, u8 *invalid_msg)
{
    u32 newline = 0, i = 0, j = 0;
    s8 *ptr = NULL;

    ptr = (s8*)msg;

    // Find the second newline character
    while(1)
    {
        ptr = strchr(ptr, '\n');
        ptr++;
        newline++;

        if(newline == 2)
            break;
    }

    // Calculate the starting index of the actual message
    i = ptr - (s8*)msg;

    // Copy message until carriage return (0x0D)
    for(; msg[i] != 0x0D; i++)
    {
        invalid_msg[j++] = msg[i];
    }

    // Null terminate the string
    invalid_msg[j] = '\0';
}

// Extracts the sender's mobile number from an invalid SMS
void Invalid_num(u8 *msg, u8 *invalid_msg)
{
    s8 *ptr = NULL;
    u32 i;

    ptr = (s8*)msg;

    // Find the "UNREAD" keyword
    ptr = strstr((s8*)msg, "UNREAD");

    // Move pointer to the beginning of the mobile number
    ptr = ptr + 11;

    // Copy the 10-digit mobile number
    for(i = 0; i < 10; i++)
    {
        invalid_msg[i] = ptr[i];
    }

    // Null terminate the number
    invalid_msg[i] = '\0';
}

// Checks whether the message length exceeds 150 characters
int check(char *a)
{
    int c = 0;

    // Count the number of characters
    while(*a)
    {
        a = a + 1;
        c++;
    }

    // Return 0 if length is within limit
    if(c <= 150)
        return 0;

    // Return 1 if message exceeds the limit
    else
        return 1;
}
