// Unsigned integer data type
typedef unsigned int u32;

// Signed integer data type
typedef int s32;

// Constant string character data type
typedef const char CS8;

// Signed 8-bit character data type
typedef char s8;

// Unsigned 8-bit integer data type
typedef unsigned char u8;

// 32-bit floating-point data type
typedef float f32;

/* Defines vu8 as an alias for volatile unsigned char.
   volatile prevents the compiler from assuming that the value
   remains unchanged, which is useful when accessing hardware
   registers or variables modified by interrupts. */
typedef volatile unsigned char vu8;
