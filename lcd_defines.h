
/*
 * File Name  : lcd_defines.h
 * Description: Header file containing HD44780 LCD command definitions
 *              and LPC2129 microcontroller LCD pin configurations.
 */

// HD44780 LCD command definitions

#define CLEAR_LCD            0x01  // Clears the entire LCD display and returns the cursor to the home position.
#define RET_CUR_HOME         0x02  // Returns the cursor to the first position of the LCD.
#define SHIFT_CUR_RIGHT      0x06  // Automatically moves the cursor to the right after writing a character.
#define SHIFT_CUR_LEFT       0x07  // Automatically moves the cursor to the left after writing a character.
#define DSP_OFF              0x08  // Turns OFF the LCD display.
#define DSP_ON_CUR_OFF       0x0c  // Turns ON the LCD display and turns OFF the cursor.
#define DSP_ON_CUR_ON        0x0E  // Turns ON the LCD display and displays the cursor.
#define DSP_ON_CUR_BLINK     0x0F  // Turns ON the LCD display with a blinking cursor.
#define SHIFT_DISP_LEFT      0x10  // Shifts the entire LCD display one position to the left.
#define SHIFT_DISP_RIGHT     0x14  // Shifts the entire LCD display one position to the right.
#define MODE_8BIT_1LINE      0x30  // Configures the LCD to operate in 8-bit mode with one display line.
#define MODE_4BIT_1LINE      0x20  // Configures the LCD to operate in 4-bit mode with one display line.
#define MODE_8BIT_2LINE      0x38  // Configures the LCD to operate in 8-bit mode with two display lines.
#define MODE_4BIT_2LINE      0x28  // Configures the LCD to operate in 4-bit mode with two display lines.
#define GOTO_LINE1_POS0      0x80  // Moves the cursor to the first position of the first LCD line.
#define GOTO_LINE2_POS0      0xC0  // Moves the cursor to the first position of the second LCD line.
#define GOTO_LINE3_POS0      0x94  // Moves the cursor to the first position of the third LCD line.
#define GOTO_LINE4_POS0      0xD4  // Moves the cursor to the first position of the fourth LCD line.
#define GOTO_CGRAM_START     0x40  // Selects the starting address of CGRAM for creating custom characters.

// LCD connection pin definitions

#define LCD_DATA 8   // Defines P0.8 to P0.15 as the 8-bit LCD data pins (D0-D7).
#define LCD_RS   16   // Defines the LCD Register Select control pin as P0.16.
#define LCD_RW   18  // Defines the LCD Read/Write control pin as P0.18.
#define LCD_EN   17   // Defines the LCD Enable control pin as P0.17.
