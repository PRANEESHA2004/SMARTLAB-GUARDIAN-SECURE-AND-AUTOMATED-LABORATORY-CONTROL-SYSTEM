/*
 * File Name: tsop.h
 * Description: Header file for the TSOP IR receiver and RC5
 *              communication. It defines the TSOP input pin,
 *              RC5 timing constants, and function declarations.
 */

#include <lpc214x.h>              // Includes LPC214x microcontroller register definitions.

/*================ RC5 SETTINGS ================*/

#define TSOP_PIN 20               // Defines P0.20 as the TSOP receiver output pin.

/* Reads the TSOP output from P0.20.
   Shifts bit 20 to bit 0 and masks the remaining bits.
   Returns either 0 or 1 depending on the pin state. */
#define RC5_PIN  ((IO0PIN >> TSOP_PIN) & 1)

#define RC5_T   1778              // Defines the complete RC5 bit duration in microseconds.
#define RC5_H   889               // Defines half of the RC5 bit duration (T/2).
#define RC5_Q   444               // Defines one-quarter of the RC5 bit duration (T/4).
#define STEP_US 20                // Defines the polling interval used while detecting signal transitions.

/* Function declaration to detect a change in the TSOP signal level.
   lvl    - Initial signal level.
   max_us - Maximum time allowed to detect the edge.
   Returns 1 if an edge is detected, otherwise returns 0. */
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us);

/* Function declaration to wait until the TSOP output remains HIGH
   for the required idle duration, indicating the end of an RC5 frame. */
static void WaitIdle(void);

/* Function declaration to receive and decode an RC5 frame.
   address - Stores the received 5-bit device address.
   command - Stores the received 6-bit command.
   toggle  - Stores the received toggle bit.
   Returns 1 if a valid RC5 frame is received, otherwise returns 0. */
unsigned char RC5_Receive(unsigned int *address,
                          unsigned int *command,
                          unsigned int *toggle);
