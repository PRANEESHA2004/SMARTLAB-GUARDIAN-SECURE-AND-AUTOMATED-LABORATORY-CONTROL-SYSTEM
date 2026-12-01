
/*
 * File Name  : lcd.h
 * Description: Header file containing function declarations
 *              for LCD interfacing with the LPC2129 microcontroller.
 */

#include "types.h"    // Includes user-defined data types such as u8, u32, s8 and s32.

// Sends a command or data byte to the LCD.
void WriteLCD(u8 byte);

// Sends an instruction or command to the LCD.
void CmdLCD(u8 cmd);

// Initializes the LCD and configures its operating mode.
void InitLCD(void);

// Displays a single ASCII character on the LCD.
void CharLCD(u8 asciiVal);

// Displays a string of characters on the LCD.
void StrLCD(s8 *);

// Displays an unsigned 32-bit integer on the LCD.
void U32LCD(u32);

// Displays a signed 32-bit integer on the LCD.
void S32LCD(s32);

// Displays a floating-point number with the specified number of decimal places.
void F32LCD(f32,u8 nDP);

// Creates custom characters by writing character pattern data into CGRAM.
void BuildCGRAM(const u8 *p,u8 nBytes);
