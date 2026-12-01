
/*
 * File Name  : delay.c
 * Description: Provides software delay functions to generate delays
 *              in microseconds, milliseconds and seconds.
 */

#include "types.h"  // Includes the header file containing the u32 data type.

/*
 * Function Name : delay_us()
 * Description   : Generates a delay in microseconds.
 * Parameter     : dlyUS - Specifies the delay duration in microseconds.
 * Assumption    : Processor clock frequency is 12 MHz.
 */
void delay_us(u32 dlyUS)
{
    // Multiplies the delay value by 12 to calculate loop iterations.
    // The loop executes until dlyUS becomes zero.
    for(dlyUS *= 12; dlyUS > 0; dlyUS--);
}

/*
 * Function Name : delay_ms()
 * Description   : Generates a delay in milliseconds.
 * Parameter     : dlyMS - Specifies the delay duration in milliseconds.
 */
void delay_ms(u32 dlyMS)
{
    // Multiplies the delay value by 12000 to calculate loop iterations.
    // The loop executes until dlyMS becomes zero.
    for(dlyMS *= 12000; dlyMS > 0; dlyMS--);
}

/*
 * Function Name : delay_s()
 * Description   : Generates a delay in seconds.
 * Parameter     : dlyS - Specifies the delay duration in seconds.
 */
void delay_s(u32 dlyS)
{
    // Multiplies the delay value by 12000000 to calculate loop iterations.
    // The loop executes until dlyS becomes zero.
    for(dlyS *= 12000000; dlyS > 0; dlyS--);
}
