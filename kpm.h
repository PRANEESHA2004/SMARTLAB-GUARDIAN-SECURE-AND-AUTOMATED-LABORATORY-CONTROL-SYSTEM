
/*
 * File Name  : kpm.h
 * Description: Header file containing function declarations
 *              for keypad interfacing and password verification.
 */

#include "types.h"    // Includes user-defined data types such as u8 and u32.

// Initializes the keypad by configuring the required GPIO pins.
void InitKPM(void);

// Scans the keypad columns to identify the pressed column.
u8 ColScan(void);

// Checks the keypad rows to identify the pressed row.
u8 RowCheck(void);

// Checks the keypad column corresponding to the pressed key.
u8 ColCheck(void);

// Scans the keypad and returns the detected key value.
u8 KeyScan(void);

// Reads a numeric value entered through the keypad and returns it.
u32 ReadNum(void);

// Reads numeric input from the keypad and stores the entered data
// and last key information in the provided pointers.
void ReadNum2(u8 *,u8 *);

// Checks whether the entered password matches the predefined password.
// Returns 1 if the password is correct; otherwise, returns 0.
int CheckPassword(void);
