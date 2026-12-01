/*
 * File Name: main_menu.h
 * Description: Header file for the main menu and its sub-menu functions.
 *              Contains function declarations for RTC settings and
 *              device timing configuration.
 */

#include "types.h"             // Includes user-defined data types such as s32.

/* Displays the main menu and handles user selection. */
void Main_Menu(void);

/* Displays the RTC menu and allows the user to modify
   time, date, month, year and day settings. */
void Edit_RTC(void);

/* Allows the user to modify the device opening and closing times.
   First pointer  - Stores the lab opening time.
   Second pointer - Stores the lab closing time. */
void Edit_Device(s32 *,s32 *);
