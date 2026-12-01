
/*
 * File Name  : main_menu.c
 * Description: Provides the main menu for RTC configuration and device
 *              timing modification in the SmartLab Guardian project.
 *              Allows the user to edit RTC time, date, day and
 *              laboratory opening and closing times through the keypad.
 */

#include "types.h"         // Includes user-defined data types such as u8, u32, s8 and s32.
#include "RTC.h"           // Includes RTC function declarations for reading and setting time and date.
#include "KPM.h"           // Includes keypad function declarations.
#include "LCD.h"           // Includes LCD function declarations.
#include "lcd_defines.h"   // Includes LCD commands and pin definitions.
#include "delay.h"         // Includes software delay function declarations.

// Global variables used for menu selection and device timing.
s8 ch;                     // Stores the character entered through the keypad.
s32 opentime=9;             // Stores the default laboratory opening time as 9:00 AM.
s32 closetime=17;           // Stores the default laboratory closing time as 5:00 PM.
u8 choice;                  // Stores the user's main menu selection.

// Allows the user to modify RTC time, date and day information.
void Edit_RTC(void)
{
    // Variables used to store RTC time and date information.
    u32 hour,min,sec,date,month,year,day;

    // Continuously displays the RTC editing menu until the user exits.
    while(1)
    {
        // Clears the LCD display before showing the RTC menu.
        CmdLCD(CLEAR_LCD);

        // Moves the cursor to the beginning of the first LCD line.
        CmdLCD(GOTO_LINE1_POS0);

        // Displays the options for editing RTC time.
        StrLCD("1.H2.M3.S4.Dt");

        // Moves the cursor to the beginning of the second LCD line.
        CmdLCD(GOTO_LINE2_POS0);

        // Displays the options for editing RTC date and day or exiting.
        StrLCD("5.Mon6.Y7.Dy8.E");

        // Reads the user's selection from the keypad.
        ch=KeyScan();

        // Edit Hour
        if(ch=='1')
        {
            // Reads the current hour, minute and second from the RTC.
            GetRTCTimeInfo((s32 *)&hour,
                           (s32 *)&min,
                           (s32 *)&sec);

            // Clears the LCD and asks the user to enter a new hour.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter hour:");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);

            // Reads the new hour entered through the keypad.
            hour=ReadNum();

            // Checks whether the entered hour is within the valid 24-hour range.
            if(hour<=23)
            {
                // Updates the RTC with the new hour and previously stored minute and second.
                SetRTCTimeInfo(hour,min,sec);

                // Displays a confirmation message after successfully updating the hour.
                CmdLCD(CLEAR_LCD);
                StrLCD("Hour Saved");
            }
            else
            {
                // Displays an error message if the entered hour is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Hour");
            }
        }

        // Edit Minute
        else if(ch=='2')
        {
            // Reads the current hour, minute and second from the RTC.
            GetRTCTimeInfo((s32 *)&hour,
                           (s32 *)&min,
                           (s32 *)&sec);

            // Clears the LCD and requests a new minute value.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter minute:");

            // Reads the new minute entered through the keypad.
            min=ReadNum();

            // Checks whether the entered minute is within the valid range of 0 to 59.
            if(min<=59)
            {
                // Updates the RTC with the new minute while preserving hour and second.
                SetRTCTimeInfo(hour,min,sec);

                // Displays a confirmation message after successfully updating the minute.
                CmdLCD(CLEAR_LCD);
                StrLCD("Minute Saved");
            }
            else
            {
                // Displays an error message if the entered minute is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Minute");
            }
        }

        // Edit Second
        else if(ch=='3')
        {
            // Reads the current hour, minute and second from the RTC.
            GetRTCTimeInfo((s32 *)&hour,
                           (s32 *)&min,
                           (s32 *)&sec);

            // Clears the LCD and requests a new second value.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter second:");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);

            // Reads the new second entered through the keypad.
            sec=ReadNum();

            // Checks whether the entered second is within the valid range of 0 to 59.
            if(sec<=59)
            {
                // Updates the RTC with the new second while preserving hour and minute.
                SetRTCTimeInfo(hour,min,sec);

                // Displays a confirmation message after successfully updating the second.
                CmdLCD(CLEAR_LCD);
                StrLCD("Second Saved");
            }
            else
            {
                // Displays an error message if the entered second is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Second");
            }
        }

        // Edit Date
        else if(ch=='4')
        {
            // Reads the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,
                           (s32 *)&month,
                           (s32 *)&year);

            // Clears the LCD and requests a new date.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter date:");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);

            // Reads the new date entered through the keypad.
            date=ReadNum();

            // Checks whether the entered date is within the range of 1 to 31.
            if(date>=1 && date<=31)
            {
                // Updates the RTC with the new date while preserving month and year.
                SetRTCDateInfo(date,month,year);

                // Displays a confirmation message after successfully updating the date.
                CmdLCD(CLEAR_LCD);
                StrLCD("Date Saved");
            }
            else
            {
                // Displays an error message if the entered date is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Date");
            }
        }

        // Edit Month
        else if(ch=='5')
        {
            // Reads the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,
                           (s32 *)&month,
                           (s32 *)&year);

            // Clears the LCD and requests a new month.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter month:");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);

            // Reads the new month entered through the keypad.
            month=ReadNum();

            // Checks whether the entered month is between 1 and 12.
            if(month>=1 && month<=12)
            {
                // Updates the RTC with the new month while preserving date and year.
                SetRTCDateInfo(date,month,year);

                // Displays a confirmation message after successfully updating the month.
                CmdLCD(CLEAR_LCD);
                StrLCD("Month Saved");
            }
            else
            {
                // Displays an error message if the entered month is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Month");
            }
        }

        // Edit Year
        else if(ch=='6')
        {
            // Reads the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,
                           (s32 *)&month,
                           (s32 *)&year);

            // Clears the LCD and requests a new year.
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter year:");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);

            // Reads the new year entered through the keypad.
            year=ReadNum();

            // Checks whether the entered year is between 2000 and 2099.
            if(year>=2000 && year<=2099)
            {
                // Updates the RTC with the new year while preserving date and month.
                SetRTCDateInfo(date,month,year);

                // Displays a confirmation message after successfully updating the year.
                CmdLCD(CLEAR_LCD);
                StrLCD("Year Saved");
            }
            else
            {
                // Displays an error message if the entered year is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Year");
            }
        }

        // Edit Day of Week
        else if(ch=='7')
        {
            // Clears the LCD and displays the day numbering convention.
            CmdLCD(CLEAR_LCD);
            StrLCD("0=SUN 6=SAT");

            // Moves the cursor to the second LCD line.
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("Enter day:");

            // Positions the cursor after the day entry message.
            CmdLCD(GOTO_LINE2_POS0+10);

            // Reads the day number entered through the keypad.
            day=ReadNum();

            // Checks whether the entered day is within the range of 0 to 6.
            if(day<=6)
            {
                // Updates the RTC day-of-week register.
                SetRTCDay(day);

                // Displays a confirmation message after successfully updating the day.
                CmdLCD(CLEAR_LCD);
                StrLCD("Day Saved");
            }
            else
            {
                // Displays an error message if the entered day is invalid.
                CmdLCD(CLEAR_LCD);
                StrLCD("Invalid Day");
            }
        }

        // Exit RTC Menu
        else if(ch=='8')
        {
            // Clears the LCD display.
            CmdLCD(CLEAR_LCD);

            // Displays a message before returning from the RTC editing function.
            StrLCD("Returning...");

            // Exits the RTC menu and returns control to the calling function.
            return;
        }
    }
}

/*
 * Device editing section
 * Allows the user to modify the laboratory opening and closing times.
 */

// Allows the user to change the laboratory opening and closing times.
void Edit_Device(s32 *opentime,s32 *closetime)
{
    // Clears the LCD and displays the device timing menu.
    CmdLCD(CLEAR_LCD);

    // Moves the cursor to the first LCD line.
    CmdLCD(GOTO_LINE1_POS0);

    // Displays the opening time and exit options.
    StrLCD("1.opentime 3.Exit");

    // Moves the cursor to the second LCD line.
    CmdLCD(GOTO_LINE2_POS0);

    // Displays the closing time option.
    StrLCD("2.closetime");

    // Reads the user's selection from the keypad.
    ch=KeyScan();

    // Checks whether the user selected the opening time option.
    if(ch=='1')
    {
        // Clears the LCD and requests the new opening time.
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter opentime:");

        // Reads the new opening time and stores it at the address pointed to by opentime.
        *opentime=ReadNum();

        // Clears the LCD and displays a confirmation message.
        CmdLCD(CLEAR_LCD);
        StrLCD("opentime Saved");
    }

    // Checks whether the user selected the closing time option.
    else if(ch=='2')
    {
        // Clears the LCD and requests the new closing time.
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter closetime:");

        // Reads the new closing time and stores it at the address pointed to by closetime.
        *closetime=ReadNum();

        // Clears the LCD and displays a confirmation message.
        CmdLCD(CLEAR_LCD);
        StrLCD("closetime Saved");
    }
    else
    {
        // Clears the LCD and displays a message when another option is selected.
        CmdLCD(CLEAR_LCD);
        StrLCD("Return to main");
    }
}

/*
 * Main Menu section
 * Provides options to configure RTC, edit device timings or exit.
 */

// Displays the main menu and handles the user's selection.
void Main_Menu(void)
{
    // Continuously displays the main menu until a valid selection is processed.
    while(1)
    {
        // Clears the LCD before displaying the main menu.
        CmdLCD(CLEAR_LCD);

        // Moves the cursor to the first LCD line.
        CmdLCD(GOTO_LINE1_POS0);

        // Displays RTC and device configuration options.
        StrLCD("1.RTC 2.DEVICE");

        // Moves the cursor to the second LCD line.
        CmdLCD(GOTO_LINE2_POS0);

        // Displays the exit option.
        StrLCD("3.EXIT");

        // Reads the user's menu selection through the keypad.
        choice=KeyScan();

        // Waits until the pressed keypad key is released.
        while(ColScan()==0);

        // Executes the operation corresponding to the selected menu option.
        switch(choice)
        {
            case '1':
                // Opens the RTC editing menu.
                Edit_RTC();

                // Returns from the main menu function after RTC editing.
                return;

            case '2':
                // Opens the device timing menu and passes the addresses of opening and closing times.
                Edit_Device(&opentime,&closetime);

                // Returns from the main menu function after device editing.
                return;

            case '3':
                // Exits the main menu and returns to the calling function.
                return;

            default:
                // Clears the LCD when an invalid menu option is selected.
                CmdLCD(CLEAR_LCD);

                // Displays an invalid selection message.
                StrLCD("Invalid Choice");

                // Provides a delay of approximately one second before displaying the menu again.
                delay_s(1);

                // Returns to the beginning of the while loop to display the main menu again.
                break;
        }
    }
}
