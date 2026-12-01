
/*
 * File Name  : emergency_mode.c
 * Description: Contains the emergency mode function to control
 *              connected devices and buzzer during an emergency.
 */

#include<lpc21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include "lcd.h"           // Includes LCD function declarations.
#include "lcd_defines.h"  // Includes LCD commands and pin definitions.
#include "delay.h"         // Includes software delay function declarations.

// GPIO pin definitions for connected devices and buzzer
#define DEVICE1 6           // Defines P0.6 as the control pin for device 1.
#define DEVICE2 7           // Defines P0.7 as the control pin for device 2.
#define BUZZER  5           // Defines P0.5 as the buzzer control pin.

// Function declaration for emergency mode
void emergency_mode(void);

/*
 * Function Name : emergency_mode()
 * Description   : Activates emergency mode by controlling devices,
 *                 displaying an emergency message and operating the buzzer.
 */
void emergency_mode(void)
{
    // Configures DEVICE1, DEVICE2 and BUZZER pins as GPIO output pins.
    IODIR0|=(1<<DEVICE1)|(1<<DEVICE2)|(1<<BUZZER);

    // Switches OFF device 1 by clearing P0.6.
    IOCLR0=(1<<DEVICE1);

    // Switches OFF device 2 by clearing P0.7.
    IOCLR0=(1<<DEVICE2);

    // Initially sets the buzzer output pin HIGH.
    IOSET0=(1<<BUZZER);

    // Clears the LCD display before showing the emergency message.
    CmdLCD(CLEAR_LCD);

    // Displays the emergency message on the LCD.
    StrLCD("EMERGENCY");

    // Switches OFF the buzzer by clearing its output pin.
    IOCLR0=(1<<BUZZER);

    // Generates a delay of approximately 4 seconds.
    delay_s(4);
}
