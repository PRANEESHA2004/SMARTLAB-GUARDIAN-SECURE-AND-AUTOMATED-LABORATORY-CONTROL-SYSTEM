
/*
 * File Name  : ext_interrupts_2.c
 * Description: Configures and handles external interrupts EINT0 and EINT1
 *              using the LPC2129 Vector Interrupt Controller (VIC).
 */

#include <LPC21xx.h>       // Includes LPC2129 microcontroller register definitions.
#include "types.h"         // Includes user-defined data types such as u32 and vu8.
#include "delay.h"         // Includes software delay function declarations.

// EINT0 pin and interrupt configuration
#define EINT0_PIN_0_1    1          // Defines P0.1 as the EINT0 input pin.
#define EINT0_VIC_CHNO   14         // Defines VIC interrupt channel number 14 for EINT0.
#define EINT0_STATUS_LED 16         // Defines P0.16 as the EINT0 status LED pin.
#define EINT0_PIN_FUNC   0x0000000c // Selects the EINT0 alternate function for P0.1.

// EINT1 pin and interrupt configuration
#define EINT1_PIN_0_3    3          // Defines P0.3 as the EINT1 input pin.
#define EINT1_VIC_CHNO   15         // Defines VIC interrupt channel number 15 for EINT1.
#define EINT1_STATUS_LED 17         // Defines P0.17 as the EINT1 status LED pin.
#define EINT1_PIN_FUNC   0x000000CC // Stores the PINSEL0 configuration value used for EINT1.

// Global interrupt flags
vu8 menu_flag=0;       // Indicates whether the EINT0 interrupt has occurred.
vu8 emer_flag=0;       // Indicates whether the EINT1 emergency interrupt has occurred.

// Function declarations for external interrupt service routines
void eint0_isr(void) __irq;  // Declares the interrupt service routine for EINT0.
void eint1_isr(void) __irq;  // Declares the interrupt service routine for EINT1.

u32 count;             // Declares a 32-bit unsigned variable for counting.

// Function to configure and enable EINT0
void enable_eint0(void)
{
    // Clears the function selection bits of P0.1 in PINSEL0.
    PINSEL0 &= ~(3<<(1*2));

    // Selects the EINT0 alternate function for P0.1.
    PINSEL0 |= EINT0_PIN_FUNC;

    // Configures VIC vector slot 0 for EINT0.
    // Bit 5 enables the vector slot and the remaining bits select the interrupt channel.
    VICVectCntl0 = (1<<5)|EINT0_VIC_CHNO;

    // Assigns the EINT0 interrupt service routine address to VIC vector slot 0.
    VICVectAddr0 = (unsigned)eint0_isr;

    // Enables EINT0 in the VIC interrupt controller.
    VICIntEnable = 1<<EINT0_VIC_CHNO;

    // Configures EINT0 as an edge-triggered interrupt.
    EXTMODE = (1<<0);

    // Selects falling-edge triggering for EINT0.
    EXTPOLAR &=~(1<<0);
}

// Function to configure and enable EINT1
void enable_eint1(void)
{
    // Clears the function selection bits of P0.3 in PINSEL0.
    PINSEL0 &= ~(3<<(3*2));

    // Selects the EINT1 alternate function for P0.3.
    PINSEL0 |= EINT1_PIN_FUNC;

    // Configures VIC vector slot 1 for EINT1.
    // Bit 5 enables the vector slot and the remaining bits select the interrupt channel.
    VICVectCntl1 = (1<<5)|EINT1_VIC_CHNO;

    // Assigns the EINT1 interrupt service routine address to VIC vector slot 1.
    VICVectAddr1 = (unsigned)eint1_isr;

    // Enables EINT1 in the VIC interrupt controller.
    VICIntEnable = 1<<EINT1_VIC_CHNO;

    // Configures EINT1 as an edge-triggered interrupt.
    EXTMODE =(1<<1);

    // Selects falling-edge triggering for EINT1.
    EXTPOLAR &=~(1<<1);
}

// Interrupt service routine for EINT0
void eint0_isr(void) __irq
{
    // Provides a delay of approximately one second after detecting the interrupt.
    delay_ms(1000);

    // Sets the menu flag to indicate that EINT0 has been triggered.
    menu_flag=1;

    // Clears the EINT0 interrupt flag in the external interrupt register.
    EXTINT = 1<<0;

    // Notifies the VIC that the interrupt service routine has completed.
    VICVectAddr = 0;
}

// Interrupt service routine for EINT1
void eint1_isr(void) __irq
{
    // Provides a delay of approximately one second after detecting the interrupt.
    delay_ms(1000);

    // Sets the emergency flag to indicate that EINT1 has been triggered.
    emer_flag=1;

    // Clears the EINT1 interrupt flag in the external interrupt register.
    EXTINT = 1<<1;

    // Notifies the VIC that the interrupt service routine has completed.
    VICVectAddr = 0;
}
