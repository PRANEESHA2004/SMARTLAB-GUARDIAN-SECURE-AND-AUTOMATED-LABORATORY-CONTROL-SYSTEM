
/*
 * File Name  : lcd.c
 * Description: Contains functions to interface the HD44780 LCD
 *              with the LPC2129 microcontroller.
 *              Supports command writing, character display,
 *              string display, number display and custom characters.
 */

#include <LPC21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include "lcd_defines.h"   // Includes LCD commands and pin definitions.
#include "defines.h"       // Includes bit manipulation and data handling macros.
#include "types.h"         // Includes user-defined data types such as u8, u32 and s32.
#include "delay.h"         // Includes software delay function declarations.

// Sends a byte of data or command to the LCD.
void WriteLCD(u8 byte)
{
    // Selects the LCD write operation by making RW pin LOW.
    IOCLR0=1<<LCD_RW;

    // Places the given byte on LCD data pins D0 to D7.
    WRITEBYTE(IOPIN0,LCD_DATA,byte);

    // Generates a HIGH-to-LOW pulse on the Enable pin to latch the data.
    IOSET0=1<<LCD_EN;
    delay_us(1);
    IOCLR0=1<<LCD_EN;

    // Provides the required delay for the LCD to process the data.
    delay_ms(2);
}

// Sends a command instruction to the LCD.
void CmdLCD(u8 cmd)
{
    // Selects the LCD instruction register by making RS pin LOW.
    IOCLR0=1<<LCD_RS;

    // Sends the command byte to the LCD.
    WriteLCD(cmd);
}

// Initializes the LCD and configures its operating mode.
void InitLCD(void)
{
    // Configures LCD data pins D0-D7 and control pins RS, RW and EN as GPIO outputs.
    //WRITEBYTE(IODIR0,LCD_DATA,0xFF);
    //SETBIT(IODIR0,LCD_RS);
    //SETBIT(IODIR0,LCD_RW);
    //SETBIT(IODIR0,LCD_EN);

    IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
            (1<<LCD_RW)|(1<<LCD_EN);

    // Provides the initial power-on delay required by the LCD.
    delay_ms(15);

    // Sends the initial 8-bit interface initialization command.
    CmdLCD(0x30);
    delay_ms(4);

    // Provides additional initialization timing.
    delay_us(100);

    // Repeats the 8-bit interface initialization command.
    CmdLCD(0x30);
    delay_us(100);

    // Sends the 8-bit interface initialization command once again.
    CmdLCD(0x30);

    // Configures the LCD to operate in 8-bit mode with two display lines.
    CmdLCD(MODE_8BIT_2LINE);

    // Turns ON the LCD display and turns OFF the cursor.
    CmdLCD(DSP_ON_CUR_OFF);

    // Clears the LCD display.
    CmdLCD(CLEAR_LCD);

    // Configures the cursor to move automatically to the right after writing a character.
    CmdLCD(SHIFT_CUR_RIGHT);
}

// Displays a single character on the LCD.
void CharLCD(u8 asciiVal)
{
    // Selects the LCD data register by making RS pin HIGH.
    IOSET0=1<<LCD_RS;

    // Sends the ASCII character to the LCD data register.
    WriteLCD(asciiVal);
}

// Displays a string of characters on the LCD.
void StrLCD(s8 *s)
{
    // Continues displaying characters until the null terminator is encountered.
    while(*s)
        CharLCD(*s++);   // Displays the current character and advances the pointer.
}

// Displays an unsigned 32-bit integer on the LCD.
void U32LCD(u32 n)
{
    s32 i=0;       // Maintains the index of the digit array.
    u8 a[10];      // Stores individual digits in reverse order.

    // Checks whether the given number is zero.
    if(n==0)
    {
        // Displays zero directly on the LCD.
        CharLCD('0');
    }
    else
    {
        // Extracts each digit from the number and stores it in reverse order.
        while(n>0)
        {
            a[i++]=(n%10)+48;  // Extracts the last digit and converts it to its ASCII value.
            n/=10;             // Removes the last digit from the number.
        }

        // Displays the stored digits in reverse array order to obtain the correct number.
        for(--i;i>=0;i--)
        {
            CharLCD(a[i]);     // Displays each digit on the LCD.
        }
    }
}

// Displays a signed 32-bit integer on the LCD.
void S32LCD(s32 n)
{
    // Checks whether the given number is negative.
    if(n<0)
    {
        // Displays the negative sign on the LCD.
        CharLCD('-');

        // Converts the negative number into its positive equivalent.
        n=-n;
    }

    // Displays the integer part using the unsigned integer display function.
    U32LCD(n);
}

// Displays a floating-point number with the specified number of decimal places.
void F32LCD(f32 fn,u8 nDP)
{
    u32 n,i;

    // Checks whether the floating-point number is negative.
    if(fn<0.0)
    {
        // Displays the negative sign.
        CharLCD('-');

        // Converts the negative floating-point number into its positive equivalent.
        fn=-fn;
    }

    // Extracts the integer part of the floating-point number.
    n=fn;

    // Displays the integer part on the LCD.
    U32LCD(n);

    // Displays the decimal point.
    CharLCD('.');

    // Extracts and displays the required number of decimal digits.
    for(i=0;i<nDP;i++)
    {
        // Extracts the next decimal digit by multiplying the fractional part by 10.
        fn=(fn-n) * 10;

        // Stores the integer part of the updated fractional value.
        n=fn;

        // Converts the extracted digit into its ASCII value and displays it.
        CharLCD(n+48);
    }
}

// Creates custom characters and stores their patterns in LCD CGRAM.
void BuildCGRAM(u8 *p,u8 nBytes)
{
    u32 i;   // Loop counter used to transfer character pattern bytes.

    // Selects the starting address of CGRAM to store custom character patterns.
    CmdLCD(GOTO_CGRAM_START);

    // Selects the LCD write operation.
    IOCLR0=1<<LCD_RW;

    // Selects the LCD data register for writing character pattern data.
    IOSET0=1<<LCD_RS;

    // Transfers the specified number of pattern bytes into CGRAM.
    for(i=0;i<nBytes;i++)
    {
        // Writes each custom character pattern byte into CGRAM.
        WriteLCD(p[i]);
    }

    // Returns the LCD cursor to the beginning of DDRAM (first display line).
    CmdLCD(GOTO_LINE1_POS0);
}
