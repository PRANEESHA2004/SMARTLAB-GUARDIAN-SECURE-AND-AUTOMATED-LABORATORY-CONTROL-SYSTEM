
/*
 * File Name  : set_time.c
 * Description: Initializes the RTC and LCD and sets the initial
 *              time, date and day for the SmartLab Guardian project.
 */

#include<LPC21xx.h>     // Includes LPC2129 microcontroller register definitions.
#include "types.h"      // Includes user-defined data types such as s32.
#include "RTC.h"        // Includes RTC initialization and time/date function declarations.
#include "lcd.h"        // Includes LCD function declarations.
#include "lcd_defines.h" // Includes LCD commands and pin definitions.

// Global variables used to store RTC time and date information.
s32 hour,min,sec,date,month,year,day;

// Defines the days of the week with corresponding integer values.
// SUN = 0, MON = 1, TUE = 2, WED = 3, THU = 4, FRI = 5, SAT = 6.
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

// Initializes the RTC, LCD and sets the initial date and time.
void set_time(void)
{
    // Initializes the Real-Time Clock peripheral.
    RTC_Init();

    // Initializes the LCD display for displaying messages and information.
    InitLCD();

    // Sets the initial RTC time to 9 hours, 44 minutes and 0 seconds.
    SetRTCTimeInfo(9,44,0);

    // Sets the initial RTC date to 7 November 2026.
    SetRTCDateInfo(7,11,2026);

    // Sets the initial day of the week to Tuesday.
    SetRTCDay(TUE);
}
