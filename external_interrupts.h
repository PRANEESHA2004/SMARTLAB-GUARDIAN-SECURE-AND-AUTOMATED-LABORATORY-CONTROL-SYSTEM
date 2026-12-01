/*
 * File Name: ext_interrupts.h
 * Description: Header file for external interrupt configuration.
 *              Contains function declarations for enabling external
 *              interrupts, interrupt service routines and interrupt
 *              status flags.
 */

#include "types.h"              // Includes user-defined data types such as vu32.

/* Configures and enables External Interrupt 0 (EINT0). */
void eint0_enable(void);

/* Configures and enables External Interrupt 1 (EINT1). */
void enable_eint1(void);

/* Interrupt Service Routine for External Interrupt 0.
   Executes automatically when EINT0 is triggered.
   __irq indicates that this function is an interrupt handler. */
void eint0_isr(void) __irq;

/* Interrupt Service Routine for External Interrupt 1.
   Executes automatically when EINT1 is triggered.
   __irq indicates that this function is an interrupt handler. */
void eint1_isr(void) __irq;

/* External declaration of the menu flag.
   Used to indicate that the menu interrupt has occurred.
   vu32 indicates a volatile unsigned 32-bit integer. */
extern vu32 menu_flag;

/* External declaration of the emergency flag.
   Used to indicate that the emergency interrupt has occurred.
   vu32 indicates a volatile unsigned 32-bit integer. */
extern vu32 emer_flag;
