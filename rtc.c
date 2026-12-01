/*
 * File Name: RTC.c
 * Description: This file contains functions to initialize the Real-Time
 *              Clock (RTC), read and set time and date, and display
 *              RTC information on the LCD.
 */

#include <lpc214x.h>              // Includes LPC214x microcontroller register definitions.

// Includes LCD function declarations.
#include "lcd.h"

// Includes LCD command and display position macros.
#include "lcd_defines.h"

// Defines the system clock and peripheral clock values.
#define FOSC 12000000             // External crystal frequency = 12 MHz.
#define CCLK (FOSC*5)             // CPU clock frequency = 60 MHz.
#define PCLK (CCLK/4)             // Peripheral clock frequency = 15 MHz.

/*================ RTC PRESCALER CALCULATION ================*/

/* RTC requires a 32.768 kHz clock to increment the time every second.
   PREINT and PREFRAC divide the peripheral clock to generate this frequency. */

// Calculates the integer part of the RTC prescaler value.
#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))

// Calculates the fractional part of the RTC prescaler value.
#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))

/*================ RTC CONTROL REGISTER BITS ================*/

// Bit 0: Enables or disables the RTC counters.
#define RTC_ENABLE (1<<0)

// Bit 1: Resets the RTC counters when set.
#define RTC_RESET (1<<1)

// Bit 4: Selects the RTC clock source (used for LPC2148).
#define RTC_CLKSRC  (1<<4)

// Identifies the LPC2129 microcontroller.
#define LPC2129 0

// Identifies the LPC2148 microcontroller.
#define LPC2148 1

// Selects the microcontroller used in this project.
#define CPU LPC2148

// Stores the names of the seven days of the week.
char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

/*================ RTC INITIALIZATION ================*/

/* Initializes the Real-Time Clock.
   Configures the RTC power, resets the counters,
   sets the prescaler values, and enables the RTC. */
void RTC_Init(void)
{
    // The following section contains the earlier RTC initialization method.

    /*CCR = RTC_RESET;

    #if (CPU == LPC2129)

    // Sets the integer and fractional prescaler values.
    PREINT = PREINT_VAL;
    PREFRAC = PREFRAC_VAL;

    // Enables the RTC counters.
    CCR = RTC_ENABLE;

    #elif (CPU == LPC2148)

    // Enables the RTC using the external 32.768 kHz clock source.
    CCR = RTC_ENABLE | RTC_CLKSRC;

    #endif*/

    // Enables power to the RTC peripheral through the PCONP register.
    PCONP |= (1<<9);

    // Resets the RTC counters.
    CCR = RTC_RESET;

    // Clears the RTC control register to disable the RTC temporarily.
    CCR = 0x00;

    // Loads the integer prescaler value.
    PREINT = 456;

    // Loads the fractional prescaler value.
    PREFRAC = 25024;

    // Enables the RTC counters.
    CCR = RTC_ENABLE;
}

/*================ GET RTC TIME ================*/

/* Reads the current time from the RTC registers.
   hour   - Pointer to store the current hour.
   minute - Pointer to store the current minute.
   second - Pointer to store the current second. */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    // Copies the RTC hour register value into the variable pointed to by hour.
    *hour = HOUR;

    // Copies the RTC minute register value into the variable pointed to by minute.
    *minute = MIN;

    // Copies the RTC second register value into the variable pointed to by second.
    *second = SEC;
}

/*================ DISPLAY RTC TIME ================*/

/* Displays the current time on the first LCD line.
   Time format: HH:MM:SS */
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    // Moves the LCD cursor to the first line, first position.
    CmdLCD(GOTO_LINE1_POS0);

    // Displays the tens digit of the hour.
    CharLCD((hour/10)+48);

    // Displays the units digit of the hour.
    CharLCD((hour%10)+48);

    // Displays the colon separator.
    CharLCD(':');

    // Displays the tens digit of the minute.
    CharLCD((minute/10)+0x30);

    // Displays the units digit of the minute.
    CharLCD((minute%10)+0x30);

    // Displays the colon separator.
    CharLCD(':');

    // Displays the tens digit of the second.
    CharLCD((second/10)+'0');

    // Displays the units digit of the second.
    CharLCD((second%10)+'0');
}

/*================ GET RTC DATE ================*/

/* Reads the current date from the RTC registers.
   date  - Pointer to store the day of the month.
   month - Pointer to store the month.
   year  - Pointer to store the year. */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    // Reads the day of the month from the DOM register.
    *date = DOM;

    // Reads the month from the MONTH register.
    *month = MONTH;

    // Reads the year from the YEAR register.
    *year = YEAR;
}

/*================ DISPLAY RTC DATE ================*/

/* Displays the date on the second LCD line.
   Date format: DD/MM/YYYY */
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    // Moves the LCD cursor to the second line, first position.
    CmdLCD(GOTO_LINE2_POS0);

    // Displays the tens digit of the date.
    CharLCD((date/10)+48);

    // Displays the units digit of the date.
    CharLCD((date%10)+48);

    // Displays the slash separator.
    CharLCD('/');

    // Displays the tens digit of the month.
    CharLCD((month/10)+0x30);

    // Displays the units digit of the month.
    CharLCD((month%10)+0x30);

    // Displays the slash separator.
    CharLCD('/');

    // Displays the complete year value.
    U32LCD(year);
}

/*================ SET RTC TIME ================*/

/* Updates the RTC time registers.
   hour   - Hour value to set.
   minute - Minute value to set.
   second - Second value to set. */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    // Temporarily disables the RTC counters.
    CCR = 0x00;

    // Writes the new hour value into the RTC register.
    HOUR = hour;

    // Writes the new minute value into the RTC register.
    MIN = minute;

    // Writes the new second value into the RTC register.
    SEC = second;

    // Enables the RTC counters again.
    CCR = RTC_ENABLE;
}

/*================ SET RTC DATE ================*/

/* Updates the RTC date registers.
   date  - Day of the month.
   month - Month value.
   year  - Year value. */
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    // Sets the day of the month.
    DOM = date;

    // Sets the month.
    MONTH = month;

    // Sets the year.
    YEAR = year;
}

/*================ GET RTC DAY ================*/

/* Reads the current day of the week.
   day - Pointer to store the day number.
   0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
void GetRTCDay(s32 *day)
{
    // Reads the day-of-week value from the DOW register.
    *day = DOW;
}

/*================ DISPLAY RTC DAY ================*/

/* Displays the day name on the first LCD line,
   starting from position 11. */
void DisplayRTCDay(u32 day)
{
    // Moves the cursor to the required position on the first LCD line.
    CmdLCD(GOTO_LINE1_POS0+11);

    // Displays the corresponding day name from the week array.
    StrLCD(week[day]);
}

/*================ SET RTC DAY ================*/

/* Sets the day of the week in the RTC.
   0 = Sunday, 1 = Monday, ..., 6 = Saturday. */
void SetRTCDay(u32 day)
{
    // Writes the selected day value into the DOW register.
    DOW = day;
}
