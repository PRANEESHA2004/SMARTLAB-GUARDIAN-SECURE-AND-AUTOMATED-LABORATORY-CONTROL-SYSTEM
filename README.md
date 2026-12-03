# SmartLab Guardian: Secure and Automated Laboratory Control System

## 1. Project Overview

**SmartLab Guardian** is an embedded systems project developed using the
**LPC2148 ARM7 microcontroller**. The system provides secure laboratory
access through password authentication, monitors laboratory operating
hours using the Real-Time Clock (RTC), and allows remote control of
connected devices through a TV remote.

A 4×4 keypad is used to enter the password and navigate the
configuration menu. The TSOP1738 IR receiver receives signals from the
TV remote, and the controller decodes RC5 commands to operate two device
outputs. A 16×2 LCD displays system messages, while external interrupts
provide quick access to RTC editing and emergency handling.

## 2. Objectives

-   Provide password-based laboratory access.
-   Monitor laboratory operating hours using the RTC.
-   Display whether the laboratory is open or closed.
-   Control two device outputs using a TV remote.
-   Allow RTC date and time configuration through a keypad menu.
-   Allow laboratory opening and closing time configuration.
-   Provide emergency handling using an external interrupt.
-   Display system status and messages on an LCD.

## 3. Hardware Requirements

-   LPC2148 ARM7 Microcontroller
-   16×2 LCD Display
-   4×4 Matrix Keypad
-   On-chip RTC
-   TSOP1738 IR Receiver
-   TV Remote
-   Two LEDs (Device 1 and Device 2 indicators)
-   RTC Edit Switch
-   Emergency Switch
-   Buzzer
-   Connecting Wires
-   Power Supply

## 4. Software Requirements

-   Embedded C
-   Keil µVision IDE / Keil C Compiler
-   Flash Magic
-   Proteus Design Suite (for simulation)

## 5. Pin Configuration

The following table lists the pin assignments identified from the
supplied source-code definitions. Verify every connection against the
actual circuit and header files before building or powering the
hardware.

  Peripheral         LPC2148 Pin    Function
  ------------------ -------------- ----------------------------------------
  LCD Data Lines     P0.8--P0.15    D0--D7
  LCD RS             P0.6           Register Select
  LCD RW             P0.17          Read/Write
  LCD EN             P0.7           Enable
  TSOP1738           P0.20          IR input
  RTC Edit Switch    P0.1 (EINT0)   RTC/menu interrupt
  Emergency Switch   P0.3 (EINT1)   Emergency interrupt
  Device 1           P0.6           Device 1 output (as defined in source)
  Device 2           P0.7           Device 2 output (as defined in source)
  Buzzer             P0.5           Buzzer output (as defined in source)
  RTC                Internal RTC   Time and date

> **Important pin-conflict warning:** The current definitions assign
> P0.6 and P0.7 to both LCD control signals (RS/EN) and Device 1/Device
> 2 outputs. These assignments conflict. Resolve the pin mapping in the
> source definitions and circuit before hardware operation. Do not use
> the conflicting assignments simultaneously.

The keypad row and column pins are defined in `kpm_defines.h`; use that
file as the source of truth when documenting keypad connections.

The LPC2148 uses an on-chip RTC peripheral, so separate GPIO connections
are not required for its time/date registers.

## 6. Working Principle

1.  The LPC2148 initializes the LCD, keypad, RTC, and external
    interrupts.
2.  The user enters the password through the 4×4 keypad.
3.  The password is checked by the authentication function.
4.  After successful authentication, the controller reads the current
    time from the RTC.
5.  The current time is compared with the configured laboratory opening
    and closing times.
6.  The LCD displays **"LAB IS OPEN"** or **"LAB IS CLOSED"** according
    to the time check.
7.  The TV remote sends an infrared signal to the TSOP1738 receiver.
8.  The controller decodes the RC5 command and switches Device 1 or
    Device 2 ON or OFF.
9.  When EINT0 is triggered, the RTC Edit switch activates the main
    menu. The user can edit RTC settings and device opening/closing
    times using the keypad.
10. When EINT1 is triggered, the Emergency switch activates the
    emergency routine, switches the device outputs OFF, operates the
    buzzer indication, and displays an emergency message.

## 7. Features

-   Password-based laboratory access.
-   RTC-based laboratory scheduling.
-   LCD display for time and laboratory status.
-   4×4 keypad-based password entry and menu navigation.
-   TV remote control using RC5 decoding.
-   Independent control of two device outputs.
-   RTC date and time configuration.
-   Configurable device opening and closing times.
-   EINT0-based RTC editing/menu access.
-   EINT1-based emergency handling.
-   Buzzer-based emergency indication.

## 8. Project Modules

  -----------------------------------------------------------------------
  File                                Description
  ----------------------------------- -----------------------------------
  `smartLabGuardian.c`                Main application, password
                                      verification, lab-time checking,
                                      remote command handling, and
                                      interrupt flag processing

  `check_password.c`                  Password input and verification

  `RTC.c` / `RTC.h`                   RTC initialization and
                                      time/date/day operations

  `set_time.c` / `set_time.h`         Initial RTC time/date setup and
                                      time display support

  `kpm2.c` / `kpm.h`                  Keypad scanning and
                                      numeric/password input

  `kpm_defines.h`                     Keypad-related macro definitions

  `lcd.c` / `lcd.h`                   LCD initialization and display
                                      functions

  `lcd_defines.h`                     LCD command and pin definitions

  `tsop.c` / `tsop.h`                 TSOP input handling and RC5 frame
                                      decoding

  `ext_interrupts_2.c` /              EINT0 and EINT1 configuration and
  `ext_interrupts.h`                  interrupt service routines

  `emergency_mode.c`                  Emergency output and LCD indication

  `main_menu.c` / `main_menu.h`       RTC and device-time configuration
                                      menu

  `delay.c` / `delay.h`               Software delay functions

  `defines.h`                         GPIO bit and byte manipulation
                                      macros

  `types.h`                           User-defined data type definitions
  -----------------------------------------------------------------------

Make sure the filenames and capitalization in this table exactly match
the files added to the Keil project and GitHub repository.

## 9. How to Run

1.  Connect the LPC2148 and external components according to the
    verified circuit connections.
2.  Open the project in Keil µVision.
3.  Select the LPC2148 microcontroller.
4.  Add the required source (`.c`) files and include the corresponding
    header (`.h`) files.
5.  Check the GPIO pin definitions and resolve any pin conflicts.
6.  Build the project.
7.  Generate the HEX file.
8.  Load the HEX file into the LPC2148 using Flash Magic, or load the
    program into the Proteus simulation.
9.  Power the system and test password authentication, RTC status,
    remote commands, RTC editing, and emergency operation.

## 10. Project Diagrams and Hardware Outputs

Add your project images to the repository and update the image paths
below to match your folder names.

1.  **System Block Diagram** --- `images/block_diagram.png`
2.  **Proteus Simulation** --- `images/proteus.png`
3.  **LCD / RTC Display** --- `images/rtc_display.jpg`
4.  **Keypad Password Authentication** --- `images/password_display.jpg`
5.  **IR Remote Device Control** --- `images/ir_device_control.jpg`
6.  **RTC Edit Menu (EINT0)** --- `images/rtc_edit.jpg`
7.  **Emergency Operation (EINT1)** --- `images/emergency.jpg`

Display an image directly in the GitHub README using Markdown image
syntax:

``` markdown
![SmartLab Guardian Block Diagram](images/block_diagram.png)
```

## 11. Applications

-   Educational laboratory access control.
-   Research laboratory equipment supervision.
-   Embedded-system training laboratories.
-   Time-restricted equipment operation.
-   Laboratory safety and emergency indication.

## 12. Future Enhancements

-   Store passwords and laboratory timings in non-volatile memory.
-   Add multiple user authentication levels.
-   Add access and activity logging.
-   Interface relay drivers for properly isolated equipment control.
-   Add wireless or IoT-based monitoring.
-   Add fault detection and notification.
-   Improve scheduling for different days and holidays.

## 13. Conclusion

SmartLab Guardian demonstrates the use of the LPC2148 ARM7
microcontroller in a secure and automated laboratory control
application. By integrating keypad-based password authentication,
RTC-based scheduling, RC5 infrared remote control, LCD interfacing, and
external interrupt handling, the system provides a practical approach to
laboratory access management and equipment supervision.

**Technologies Used:** Embedded C \| ARM7 LPC2148 \| Keil µVision \|
Proteus \| RTC \| Keypad \| LCD \| TSOP1738 / RC5

**Interrupt Mapping:** EINT0 --- RTC Edit \| EINT1 --- Emergency
