
/*
 * File Name  : SMARTLABGAURDIAN.c
 * Description: Main program of SmartLab Guardian – Secure and Automated
 *              Laboratory Control System.
 *              Provides password-based lab access, RTC-based lab timing,
 *              external interrupt handling, IR remote device control,
 *              emergency mode and menu-based configuration.
 */

#include<LPC21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include<string.h>        // Includes string handling functions.
#include "types.h"        // Includes user-defined data types such as u32 and s32.
#include "defines.h"      // Includes bit manipulation and hardware configuration macros.
#include "kpm.h"           // Includes keypad function declarations.
#include "lcd.h"           // Includes LCD function declarations.
#include "lcd_defines.h"  // Includes LCD commands and pin definitions.
#include "RTC.h"           // Includes RTC function declarations.
#include "delay.h"         // Includes software delay function declarations.
#include "set_time.h"      // Includes RTC initialization and time display declarations.
#include "ext_interrupts.h" // Includes external interrupt configuration declarations.
#include "Main_Menu.h"     // Includes main menu and configuration function declarations.
#include "tsop.h"          // Includes IR receiver function declarations.

// GPIO pin definitions for connected devices and buzzer.
#define DEVICE1 6           // Defines P0.6 as the control pin for device 1.
#define DEVICE2 7           // Defines P0.7 as the control pin for device 2.
#define BUZZER  5           // Defines P0.5 as the buzzer control pin.

// Accesses global RTC variables declared in another source file.
extern s32 hour,min,sec,date,day,year,month;

// Accesses external interrupt flags declared in another source file.
extern u32 menu_flag,emer_flag;

// Accesses the flag variable used by another module.
extern volatile int flag;

// Stores the laboratory opening and closing time in hours.
s32 opentime=9,closetime=17;

// Stores the opening and closing hour and minute values.
s32 open_hr,open_min,close_hr,close_min;

// Variables used for IR remote data and RTC control.
u32 address,command,toggle,rtc_stop,back_rtc;

// Main function: controls the complete SmartLab Guardian application.
main()
{
    // Initializes the LCD display.
    InitLCD();

    // Initializes the keypad GPIO configuration.
    InitKPM();

    // Initializes the Real-Time Clock peripheral.
    RTC_Init();

    // Sets the initial RTC time, date and day.
    set_time();

    // Configures and enables external interrupt EINT0.
    enable_eint0();

    // Configures and enables external interrupt EINT1.
    enable_eint1();

    // Password verification section.

    // Repeatedly asks for the password until the correct password is entered.
    while(CheckPassword()==0)
    {
        // Clears the LCD display.
        CmdLCD(CLEAR_LCD);

        // Displays a message indicating that the password is incorrect.
        StrLCD("WRONG PASSWORD");

        // Provides a delay of approximately one second.
        delay_ms(1000);

        // Moves the cursor to the first LCD line.
        CmdLCD(GOTO_LINE1_POS0);

        // Displays the laboratory access message.
        StrLCD("LAB ACCESS ");

        // Moves the cursor to the second LCD line.
        CmdLCD(GOTO_LINE2_POS0);

        // Displays the access denied message.
        StrLCD("DENIED");

        // Provides a delay before requesting the password again.
        delay_s(1);
    }

    // Password verification successful.

    // Clears the LCD display.
    CmdLCD(CLEAR_LCD);

    // Displays a message indicating that the entered password is correct.
    StrLCD("CORRECT PASSWORD");

    // Provides a delay of approximately one second.
    delay_ms(1000);

    // Clears the LCD display.
    CmdLCD(CLEAR_LCD);

    // Moves the cursor to the first LCD line.
    CmdLCD(GOTO_LINE1_POS0);

    // Displays the laboratory access message.
    StrLCD("LAB ACCESS ");

    // Moves the cursor to the second LCD line.
    CmdLCD(GOTO_LINE2_POS0);

    // Displays the access granted message.
    StrLCD("GRANTED");

    // Provides a delay before checking laboratory timings.
    delay_s(1);

    // Checks whether the current RTC time satisfies the configured opening condition.
    if(((hour>=open_hr) && (min>=open_min)) || ((hour>=close_hr) && (min>=close_min)))
    {
        // Clears the LCD display.
        CmdLCD(CLEAR_LCD);

        // Displays the laboratory open message.
        StrLCD("LAB IS OPEN");

        // Provides a delay before entering the main monitoring loop.
        delay_s(1);

        // INITIAL label: provides a common entry point for restarting the lab monitoring section.
        INITIAL:rtc_stop=0;

        // Continuously monitors RTC time, IR remote commands and external interrupts.
        while(1)
        {
            // Checks whether the current RTC time satisfies the configured opening condition.
            if(((hour>=open_hr) && (min>=open_min)) || ((hour>=close_hr) && (min>=close_min)))
            {
                // Clears the LCD display.
                CmdLCD(CLEAR_LCD);

                // Displays the current RTC time on the LCD.
                Display_Time();

                // Moves the cursor to the second LCD line.
                CmdLCD(GOTO_LINE2_POS0);

                // Displays the laboratory open status.
                StrLCD("LAB IS OPEN");
            }
            else
            {
                // Clears the LCD display.
                CmdLCD(CLEAR_LCD);

                // Displays the laboratory closed status.
                StrLCD("LAB IS CLOSED");

                // Provides a delay of approximately one second.
                delay_ms(1000);

                // Clears the LCD display before the next operation.
                CmdLCD(CLEAR_LCD);
            }

            // Continues monitoring until either the menu interrupt or emergency interrupt occurs.
            while((menu_flag!=1)&&(emer_flag!=1))
            {
                // Displays RTC time only when rtc_stop is zero.
                if(rtc_stop==0)
                {
                    // Reads and displays the current RTC time.
                    Display_Time();
                }

                // Checks whether a valid IR remote command has been received.
                if(RC5_Receive(&address,&command,&toggle))
                {
                    // Stops the normal RTC display update while processing the IR command.
                    rtc_stop=1;

                    // Executes the operation corresponding to the received IR command.
                    switch(command)
                    {
                        case 1:
                            // Switches ON device 1 by setting its GPIO output pin HIGH.
                            IOSET0=1<<DEVICE1;
                            break;

                        case 2:
                            // Switches OFF device 1 by clearing its GPIO output pin LOW.
                            IOCLR0=1<<DEVICE1;
                            break;

                        case 3:
                            // Switches ON device 2 by setting its GPIO output pin HIGH.
                            IOSET0=1<<DEVICE2;
                            break;

                        case 4:
                            // Switches OFF device 2 by clearing its GPIO output pin LOW.
                            IOCLR0=1<<DEVICE2;
                            break;

                        default:
                            // Clears the LCD display for an invalid IR command.
                            CmdLCD(CLEAR_LCD);

                            // Moves the cursor to the first LCD line.
                            CmdLCD(GOTO_LINE1_POS0);

                            // Displays an invalid command message.
                            StrLCD("INVALID COMMAND");

                            // Sets the flag to indicate that the normal RTC display should resume.
                            back_rtc=1;

                            // Provides a delay of approximately one second.
                            delay_s(1);

                            // Clears the LCD display.
                            CmdLCD(CLEAR_LCD);

                            break;
                    }

                    // Checks whether an invalid IR command was received.
                    if(back_rtc==1)
                    {
                        // Resets the invalid command handling flag.
                        back_rtc=0;

                        // Restarts the monitoring loop.
                        continue;
                    }
                }
            }

            // Emergency interrupt handling section.
            if(emer_flag==1)
            {
                // Resets the emergency interrupt flag.
                emer_flag=0;

                // Clears the LCD display.
                CmdLCD(CLEAR_LCD);

                // Executes the emergency mode function.
                emergency_mode();

                // Clears the LCD display after emergency mode execution.
                CmdLCD(CLEAR_LCD);

                // Jumps back to INITIAL to restart the laboratory monitoring section.
                goto INITIAL;
            }

            // Main menu interrupt handling section.
            else if(menu_flag==1)
            {
                // Resets the menu interrupt flag.
                menu_flag=0;

                // Clears the LCD display.
                CmdLCD(CLEAR_LCD);

                // Checks whether an emergency interrupt has occurred.
                if(emer_flag==1)
                    continue;

                // Opens the main menu for RTC and device timing configuration.
                Main_Menu();

                // Checks whether an emergency interrupt occurred during menu execution.
                if(emer_flag==1)
                    continue;

                // Clears the LCD display after returning from the main menu.
                CmdLCD(CLEAR_LCD);

                // Restarts the laboratory monitoring section.
                goto INITIAL;
            }
        }
    }
    else
    {
        // Clears the LCD display when laboratory access is outside the configured timing condition.
        CmdLCD(CLEAR_LCD);

        // Moves the cursor to the first LCD line.
        CmdLCD(GOTO_LINE1_POS0);

        // Displays the laboratory closed message.
        StrLCD("LAB IS CLOSED");

        // Provides a delay of approximately 1000 seconds.
        delay_s(1000);
    }
}
