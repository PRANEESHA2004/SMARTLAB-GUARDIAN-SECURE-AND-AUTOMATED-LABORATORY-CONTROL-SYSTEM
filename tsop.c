
/*
 * File Name  : tsop.c
 * Description: Contains functions for receiving and decoding RC5
 *              infrared remote control signals using a TSOP IR receiver.
 *              Includes edge detection, idle detection, duplicate filtering
 *              variables and RC5 frame decoding.
 */

#include "tsop.h"       // Includes TSOP receiver pin definitions and RC5 timing configurations.
#include<lpc214x.h>     // Includes LPC2148 microcontroller register definitions.
#include "type.h"       // Includes user-defined data types.
#include "delay.h"      // Includes software delay function declarations.

// Detects a change in the TSOP output signal within the specified time limit.
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us)
{
    unsigned int t = 0;   // Stores the elapsed waiting time in microseconds.

    // Continuously checks for an edge until the maximum waiting time is reached.
    while(t < max_us)
    {
        // Checks whether the TSOP output has changed from its initial level.
        if(RC5_PIN != lvl)
            return 1;   // Returns 1 when a signal transition is detected.

        // Waits for one polling interval before checking the signal again.
        delay_us(STEP_US);

        // Updates the elapsed time by adding one polling interval.
        t += STEP_US;
    }

    // Returns 0 if no signal transition is detected within the specified time.
    return 0;
}

/*
 * Waits until the TSOP output remains HIGH continuously for 4 milliseconds.
 * This indicates that the previous IR frame transmission has ended.
 */
static void WaitIdle(void)
{
    unsigned int t = 0;   // Stores the duration for which the TSOP output remains HIGH.

    // Continues checking until the HIGH idle duration reaches 4000 microseconds.
    while(t < 4000)
    {
        // Checks whether the TSOP output is LOW, indicating an active IR signal.
        if(RC5_PIN == 0)
            t = 0;   // Resets the idle timer whenever a LOW signal is detected.
        else
            // Increments the idle duration when the TSOP output remains HIGH.
            t += STEP_US;

        // Waits for one polling interval before checking the signal again.
        delay_us(STEP_US);
    }
}

/*================ DUPLICATE FILTER =================*/

// Stores the address of the previously accepted IR frame.
unsigned int last_address = 0;

// Stores the command of the previously accepted IR frame.
unsigned int last_command = 0;

// Stores the toggle bit of the previously accepted IR frame.
unsigned int last_toggle = 0;

// Indicates whether a previous IR frame has been stored.
unsigned char previous_key_valid = 0;

/*================ RC5 RECEIVE =================*/

/*
 * Function Name : RC5_Receive()
 * Description   : Receives and decodes the 14-bit RC5 infrared frame
 *                 from the TSOP receiver.
 * Parameters    : address - Stores the received 5-bit address.
 *                 command - Stores the received 6-bit command.
 *                 toggle  - Stores the received toggle bit.
 * Return Value  : Returns 1 when a valid RC5 frame is received.
 *                 Returns 0 when the received frame is invalid.
 *
 * Note          : This function is called immediately after detecting
 *                 the first falling edge at the middle of start bit S1.
 */
unsigned char RC5_Receive(unsigned int *address,
                          unsigned int *command,
                          unsigned int *toggle)
{
    unsigned int data = 1;   // Initializes the received frame data with the first start bit S1 = 1.
    unsigned int i,lvl;      // i counts the received bits and lvl stores the current TSOP pin level.

    // Waits until 0.75T to position the sampling point for the next bit.
    delay_us(RC5_T - RC5_Q);

    // Receives the remaining 13 bits of the RC5 frame.
    // These include S2, toggle bit, 5 address bits and 6 command bits.
    for(i = 0; i < 13; i++)
    {
        // Reads and stores the current TSOP output level.
        lvl = RC5_PIN;

        // Waits for the next mid-bit signal transition within one bit period.
        if(!WaitEdge(lvl, RC5_T))
            return 0;   // Rejects the frame if no transition is detected.

        // Waits for a quarter bit period to reach the stable sampling region.
        delay_us(RC5_Q);

        // Checks the TSOP output level to determine the received data bit.
        // TSOP output is inverted, so LOW represents binary 1.
        if(RC5_PIN == 0)
            data = (data << 1) | 1;   // Shifts existing data left and appends binary 1.
        else
            data = (data << 1);      // Shifts existing data left and appends binary 0.

        // Waits half a bit period to reach the sampling position for the next bit.
        delay_us(RC5_H);
    }

    // Checks whether the second start bit S2 is equal to 1.
    if(((data >> 12) & 1) != 1)
        return 0;   // Rejects the frame if the second start bit is invalid.

    // Extracts the toggle bit from bit position 11.
    *toggle = (data >> 11) & 1;

    // Extracts the 5-bit address from bit positions 10 to 6.
    *address = (data >> 6) & 0x1F;

    // Extracts the 6-bit command from bit positions 5 to 0.
    *command = data & 0x3F;

    // Returns 1 to indicate that a valid RC5 frame has been received.
    return 1;
}
