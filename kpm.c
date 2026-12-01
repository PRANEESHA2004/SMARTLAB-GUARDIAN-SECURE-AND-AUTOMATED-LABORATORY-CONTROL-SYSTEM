
/*
 * File Name  : KPM2.c
 * Description: Contains keypad initialization, row and column scanning,
 *              key detection, numeric input and password input functions.
 *              The keypad is interfaced with the LPC2129 microcontroller.
 */

#include <LPC21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include "types.h"         // Includes user-defined data types such as u8 and u32.
#include "defines.h"       // Includes bit manipulation macros.
#include "kpm_defines.h"   // Includes keypad row and column pin definitions.
#include "lcd.h"           // Includes LCD function declarations.
#include "lcd_defines.h"   // Includes LCD command definitions.

// Keypad Lookup Table (LUT) containing numeric values for each key position.
/*
u8 kpmLUT[4][4]=
{
    {0,1,2,3},
    {4,5,6,7},
    {8,9,10,11},
    {12,13,14,15}
};
*/

// Keypad lookup table containing the actual characters assigned to each key.
u8 kpmLUT[4][4]=
{
    {'7','8','9','/'},  // First row of keypad.
    {'4','5','6','X'},  // Second row of keypad.
    {'1','2','3','-'},  // Third row of keypad.
    {'C','0','=','B'}   // Fourth row: Clear, zero, Enter and Backspace.
};

// Initializes the keypad GPIO pins.
void InitKPM(void)
{
    // Configures all four keypad row pins as GPIO output pins.
    SETBIT(IODIR1,ROW0);
    SETBIT(IODIR1,ROW1);
    SETBIT(IODIR1,ROW2);
    SETBIT(IODIR1,ROW3);

    // Configures all four keypad column pins as input pins.
    // Column pins are maintained HIGH in the default condition.
}

// Scans all keypad columns to check whether any key is pressed.
u8 ColScan(void)
{
    u8 t;    // Stores the combined status of all keypad column pins.

    // Reads all four column pins and performs bitwise AND operation.
    // Returns zero when any column is detected LOW.
    t=READBIT(IOPIN1,COL0)&
      READBIT(IOPIN1,COL1)&
      READBIT(IOPIN1,COL2)&
      READBIT(IOPIN1,COL3);

    return t;   // Returns the column scan result.
}

// Identifies the row in which the keypad button is pressed.
u8 RowCheck(void)
{
    u8 r;    // Stores the row number of the pressed key.

    // Grounds only the first row and keeps the remaining rows HIGH.
    CLRBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Checks whether any key in the first row is pressed.
    if(ColScan()==0)
    {
        r=0; goto last;   // Stores row number 0 and jumps to cleanup.
    }

    // Grounds only the second row and keeps the remaining rows HIGH.
    SETBIT(IOPIN1,ROW0);
    CLRBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Checks whether any key in the second row is pressed.
    if(ColScan()==0)
    {
        r=1; goto last;   // Stores row number 1 and jumps to cleanup.
    }

    // Grounds only the third row and keeps the remaining rows HIGH.
    SETBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    CLRBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Checks whether any key in the third row is pressed.
    if(ColScan()==0)
    {
        r=2; goto last;   // Stores row number 2 and jumps to cleanup.
    }

    // Grounds only the fourth row and keeps the remaining rows HIGH.
    SETBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    CLRBIT(IOPIN1,ROW3);

    // Checks whether any key in the fourth row is pressed.
    if(ColScan()==0)
    {
        r=3;   // Stores row number 3.
    }

    // Common cleanup section for resetting all keypad row outputs.
    last:
    CLRBIT(IOPIN1,ROW0);
    CLRBIT(IOPIN1,ROW1);
    CLRBIT(IOPIN1,ROW2);
    CLRBIT(IOPIN1,ROW3);

    return r;   // Returns the identified row number.
}

// Identifies the column in which the keypad button is pressed.
u8 ColCheck(void)
{
    u8 c;    // Stores the column number of the pressed key.

    // Checks whether the first column is LOW.
    if(READBIT(IOPIN1,COL0)==0)
        c=0;

    // Checks whether the second column is LOW.
    else if(READBIT(IOPIN1,COL1)==0)
        c=1;

    // Checks whether the third column is LOW.
    else if(READBIT(IOPIN1,COL2)==0)
        c=2;

    // Checks whether the fourth column is LOW.
    else if(READBIT(IOPIN1,COL3)==0)
        c=3;

    return c;   // Returns the identified column number.
}

// Scans the keypad and returns the character corresponding to the pressed key.
u8 KeyScan(void)
{
    u8 r,c,keyV;   // r stores row, c stores column and keyV stores the detected key.

    // Waits until any keypad button is pressed.
    while(ColScan());

    // Identifies the row containing the pressed key.
    r=RowCheck();

    // Identifies the column containing the pressed key.
    c=ColCheck();

    // Extracts the actual key character from the lookup table.
    keyV=kpmLUT[r][c];

    // Waits until the pressed key is released.
    while(ColScan()==0);

    return keyV;   // Returns the detected keypad character.
}

// Reads a numeric value entered through the keypad.
u32 ReadNum(void)
{
    u32 keyV,sum=0,count=0;   // keyV stores the pressed key, sum stores the number and count tracks entered digits.

    while(1)
    {
        // Reads a key from the keypad.
        keyV=KeyScan();

        // Checks whether the pressed key is a numeric digit from 0 to 9.
        if((keyV>='0') && (keyV<='9'))
        {
            // Converts the entered digit into a number and appends it to the existing value.
            sum=(sum*10)+(keyV-'0');

            // Moves the LCD cursor to the second line (display positioning is handled by U32LCD).
            //CmdLCD(GOTO_LINE2_POS0);

            // Displays the numeric value of the pressed digit on the LCD.
            U32LCD(keyV-'0');

            count++;   // Increments the number of digits entered.

            // Waits until the pressed key is released.
            while(ColScan()==0);
        }
        else
        {
            // Checks whether the Backspace key is pressed.
            if(keyV=='B')
            {
                // Performs backspace only if at least one digit has been entered.
                if(count>0)
                {
                    sum/=10;   // Removes the last entered digit from the stored number.
                    count--;   // Decreases the digit count.

                    // Moves the cursor to the position of the last entered digit.
                    CmdLCD(GOTO_LINE2_POS0+count);

                    // Clears the last displayed digit from the LCD.
                    CharLCD(' ');

                    // Places the cursor again at the deleted digit position.
                    CmdLCD(GOTO_LINE2_POS0+count);
                }

                // Waits until the Backspace key is released.
                while(ColScan()==0);

                continue;   // Continues reading keypad input.
            }

            // Checks whether the Clear key is pressed.
            if(keyV=='C')
            {
                sum=0;       // Resets the stored numeric value.
                count=0;     // Resets the digit count.

                // Clears the entire LCD display.
                CmdLCD(CLEAR_LCD);

                // Waits until the Clear key is released.
                while(ColScan()==0);

                continue;   // Continues reading keypad input.
            }

            // Waits until the pressed key is released before terminating input.
            while(ColScan()==0);

            break;   // Exits the loop when a non-numeric control key is pressed.
        }
    }

    return sum;   // Returns the final numeric value entered through the keypad.
}

// Reads password digits from the keypad and stores them in the provided array.
void ReadNum2(u8 *num,u8 *lastKey)
{
    u32 count=0;   // Tracks the number of password digits entered.

    while(1)
    {
        // Reads a keypad character and stores it through the lastKey pointer.
        *lastKey=KeyScan();

        // Accepts only numeric digits and limits the password length to four digits.
        if(((*lastKey>='0')&&(*lastKey<='9'))
              && (count<4))
        {
            // Stores the entered password digit in the password array.
            num[count]=*lastKey;

            // Moves the LCD cursor to the current password position.
            CmdLCD(GOTO_LINE2_POS0+count++);

            // Displays an asterisk instead of the actual password digit.
            CharLCD('*');

            // Waits until the pressed key is released.
            while(ColScan()==0);
        }
        else
        {
            // Checks whether the Clear key is pressed.
            if(*lastKey=='C')
            {
                count=0;           // Resets the password digit count.
                num[0]='\0';       // Clears the password string.

                // Clears the LCD display.
                CmdLCD(CLEAR_LCD);

                // Displays the password entry message again.
                StrLCD("ENTER PASSWORD");

                // Moves the cursor to the beginning of the second LCD line.
                CmdLCD(GOTO_LINE2_POS0);

                // Waits until the Clear key is released.
                while(ColScan()==0);

                continue;   // Continues accepting password input.
            }

            // Checks whether the Backspace key is pressed.
            if(*lastKey=='B')
            {
                // Performs backspace only if at least one digit has been entered.
                if(count>0)
                {
                    count--;             // Moves back to the previous password position.
                    num[count]='\0';     // Removes the last entered password character.

                    // Moves the LCD cursor to the deleted character position.
                    CmdLCD(GOTO_LINE2_POS0+count);

                    // Removes the previously displayed asterisk.
                    CharLCD(' ');

                    // Places the cursor at the same position for the next input.
                    CmdLCD(GOTO_LINE2_POS0+count);
                }

                // Waits until the Backspace key is released.
                while(ColScan()==0);

                continue;   // Continues accepting password input.
            }

            // Waits until the pressed key is released.
            while(ColScan()==0);

            break;   // Exits the loop when the Enter or another control key is pressed.
        }
    }
}
