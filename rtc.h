/*
 * File Name: RTC.h
 * Description: Header file for the Real-Time Clock (RTC).
 *              Contains function declarations for RTC initialization,
 *              reading, setting and displaying time, date and day.
 */

#include "types.h"             // Includes user-defined data types such as u32 and s32.

/* Initializes the RTC peripheral and configures its clock settings. */
void RTC_Init(void);

/* Sets the initial RTC time and date using predefined values. */
void set_time(void);

/* Reads the current RTC time from the hardware registers.
   First pointer  - Stores the hour.
   Second pointer - Stores the minute.
   Third pointer  - Stores the second. */
void GetRTCTimeInfo(s32 *,s32 *,s32 *);

/* Displays the given hour, minute and second values on the LCD. */
void DisplayRTCTime(u32,u32,u32);

/* Reads the current RTC date from the hardware registers.
   First pointer  - Stores the date.
   Second pointer - Stores the month.
   Third pointer  - Stores the year. */
void GetRTCDateInfo(s32 *,s32 *,s32 *);

/* Displays the given date, month and year on the LCD. */
void DisplayRTCDate(u32,u32,u32);

/* Updates the RTC time with the given hour, minute and second values. */
void SetRTCTimeInfo(u32,u32,u32);

/* Updates the RTC date with the given date, month and year values. */
void SetRTCDateInfo(u32,u32,u32);

/* Reads the current day of the week.
   Stores the result through the pointer.
   0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
void GetRTCDay(s32 *);

/* Displays the day of the week on the LCD. */
void DisplayRTCDay(u32);

/* Sets the day of the week in the RTC.
   0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
void SetRTCDay(u32);
