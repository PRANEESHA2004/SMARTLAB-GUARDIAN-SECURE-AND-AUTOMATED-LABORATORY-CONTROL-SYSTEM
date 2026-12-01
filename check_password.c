
/*
 * File Name  : check_password.c
 * Description: Contains the password verification function
 *              for secure laboratory access.
 */

#include<LPC21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include<string.h>         // Provides string handling functions like strcmp().
#include "types.h"         // Includes user-defined data types such as u8.
#include "kpm.h"           // Includes keypad function declarations.
#include "lcd.h"           // Includes LCD function declarations.
#include "lcd_defines.h"   // Includes LCD command and pin definitions.

/*
 * Function Name : CheckPassword()
 * Description   : Reads the password entered through the keypad
 *                 and checks whether it matches the stored password.
 * Return Value  : Returns 1 if the password is correct.
 *                 Returns 0 if the password is incorrect.
 */
int CheckPassword(void)
{
    u8 pwd[5]={0};     // Stores the entered password as a null-terminated string.
    u8 lastkey;        // Stores the last key pressed on the keypad.

    StrLCD("ENTER PASSWORD");    // Displays the password entry message on the LCD.

    CmdLCD(GOTO_LINE2_POS0);     // Moves the LCD cursor to the beginning of the second line.

    ReadNum2(pwd,&lastkey);      // Reads the password entered through the keypad and stores it in pwd.

    if(strcmp((char*)pwd,"0520")==0)  // Compares the entered password with the predefined password "0520".
    {
        return 1;    // Returns 1 when the entered password matches.
    }
    else
    {
        return 0;    // Returns 0 when the entered password does not match.
    }
}
