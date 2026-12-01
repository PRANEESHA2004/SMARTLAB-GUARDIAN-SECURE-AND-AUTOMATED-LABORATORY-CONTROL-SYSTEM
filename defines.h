/*
 * File Name: defines.h
 * Description: Header file containing macros for bit-level and
 *              byte-level operations on microcontroller registers.
 */

/* Writes an 8-bit BYTE value into WORD starting from STARTBIT.
   First clears the existing 8 bits, then places the new BYTE value. */
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xFF<<STARTBIT))|(BYTE<<STARTBIT))

/* Reads the bit at the specified BIT position from WORD.
   Returns either 0 or 1. */
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

/* Sets the specified BIT position in WORD to 1.
   Other bits remain unchanged. */
#define SETBIT(WORD,BIT) WORD=(WORD|(1<<BIT))

/* Reads a single bit at the position specified by NIBBLE.
   Note: This macro reads only one bit, not a 4-bit nibble. */
#define READNIBBLE(WORD,NIBBLE) ((WORD>>NIBBLE)&1)

/* Writes a 4-bit NIBBLE value into WORD starting from STARTBIT.
   Clears the existing 8 bits at that position before writing. */
#define WRITENIBBLE(WORD,STARTBIT,NIBBLE) \
        WORD=((WORD&~(0xFF<<STARTBIT))|(NIBBLE<<STARTBIT))

/* Clears the specified BIT position in WORD by making it 0.
   Other bits remain unchanged. */
#define CLRBIT(WORD,BIT) WORD=(WORD&~(1<<BIT))
