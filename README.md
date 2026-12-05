# SmartLab Guardian: Secure and Automated Laboratory Control System

## 1. Project Overview

**SmartLab Guardian** is an embedded systems project developed using the **LPC2148 ARM7 microcontroller**. The system provides secure laboratory access through password authentication, monitors laboratory operating hours using the Real-Time Clock (RTC), and allows remote control of connected devices through a TV remote.

A 4×4 matrix keypad is used to enter the password and navigate the configuration menu. The TSOP1738 IR receiver receives signals from the TV remote, and the controller decodes RC5 commands to operate two device outputs.

A 16×2 LCD displays system messages, while external interrupts provide quick access to RTC editing and emergency handling.

## 2. Objectives

- Provide password-based laboratory access.
- Monitor laboratory operating hours using the RTC.
- Display whether the laboratory is open or closed.
- Control two device outputs using a TV remote.
- Allow RTC date and time configuration through a keypad menu.
- Allow laboratory opening and closing time configuration.
- Provide emergency handling using an external interrupt.
- Display system status and messages on an LCD.

## 3. Hardware Requirements

| S.No. | Component | Purpose |
|---|---|---|
| 1 | LPC2148 ARM7 Microcontroller | Main controller |
| 2 | 16×2 LCD Display | Displays system information |
| 3 | 4×4 Matrix Keypad | Password entry and menu navigation |
| 4 | On-chip RTC | Maintains date and time |
| 5 | TSOP1738 IR Receiver | Receives infrared signals |
| 6 | TV Remote | Remote device control |
| 7 | Two LEDs | Device 1 and Device 2 indicators |
| 8 | RTC Edit Switch | Activates RTC configuration |
| 9 | Emergency Switch | Activates emergency mode |
| 10 | Buzzer | Emergency indication |
| 11 | Connecting Wires | Hardware connections |
| 12 | Power Supply | Powers the circuit |

## 4. Software Requirements

- Embedded C
- Keil µVision IDE
- Keil C Compiler
- Flash Magic
- Proteus Design Suite

## 5. Pin Configuration

The following table lists the pin assignments identified from the project source-code definitions. Verify them against the actual circuit and header files before hardware implementation.

| Peripheral | LPC2148 Pin | Function |
|---|---|---|
| LCD Data Lines | P0.8–P0.15 | D0–D7 |
| LCD RS | P0.16 | Register Select |
| LCD RW | P0.18 | Read/Write |
| LCD EN | P0.17 | Enable |
| TSOP1738 | P0.20 | IR Input |
| RTC Edit Switch | P0.1 (EINT0) | RTC/Menu Interrupt |
| Emergency Switch | P0.3 (EINT1) | Emergency Interrupt |
| Device 1 | P0.6 | Device 1 Output |
| Device 2 | P0.7 | Device 2 Output |
| Buzzer | P0.5 | Buzzer Output |
| RTC | Internal RTC | Time and Date |

## 6. Working Principle

1. The LPC2148 initializes the LCD, keypad, RTC and external interrupts.
2. The user enters the password through the 4×4 keypad.
3. The password is checked by the authentication function.
4. After successful authentication, the controller reads the current time from the RTC.
5. The current time is compared with the configured laboratory opening and closing times.
6. The LCD displays **LAB IS OPEN** or **LAB IS CLOSED** according to the time check.
7. The TV remote sends an infrared signal to the TSOP1738 receiver.
8. The controller decodes the RC5 command and switches Device 1 or Device 2 ON or OFF.
9. When EINT0 is triggered, the RTC Edit switch activates the main menu. The user can edit RTC settings and device opening and closing times using the keypad.
10. When EINT1 is triggered, the Emergency switch activates the emergency routine, switches the device outputs OFF, operates the buzzer and displays an emergency message.

## 7. Features

- Password-based laboratory access.
- RTC-based laboratory scheduling.
- LCD display for time and laboratory status.
- 4×4 keypad-based password entry.
- TV remote control using RC5 decoding.
- Independent control of two device outputs.
- RTC date and time configuration.
- Configurable device opening and closing times.
- EINT0-based RTC editing and menu access.
- EINT1-based emergency handling.
- Buzzer-based emergency indication.

## 8. Project Modules

| File Name | Description |
|---|---|
| `smartLabGuardian.c` | Main application, password verification, laboratory time checking, remote command handling and interrupt flag processing |
| `check_password.c` | Password input and verification |
| `RTC.c` / `RTC.h` | RTC initialization and time, date and day operations |
| `set_time.c` / `set_time.h` | Initial RTC time/date setup and time display support |
| `kpm2.c` / `kpm.h` | Keypad scanning and numeric/password input |
| `kpm_defines.h` | Keypad-related macro definitions |
| `lcd.c` / `lcd.h` | LCD initialization and display functions |
| `lcd_defines.h` | LCD command and pin definitions |
| `tsop.c` / `tsop.h` | TSOP input handling and RC5 frame decoding |
| `ext_interrupts_2.c` / `ext_interrupts.h` | EINT0 and EINT1 configuration and interrupt service routines |
| `emergency_mode.c` | Emergency output and LCD indication |
| `main_menu.c` / `main_menu.h` | RTC and device-time configuration menu |
| `delay.c` / `delay.h` | Software delay functions |
| `defines.h` | GPIO bit and byte manipulation macros |
| `types.h` | User-defined data type definitions |

Make sure the filenames and capitalization exactly match the files added to your Keil project and GitHub repository.

## 9. How to Run the Project

1. Connect the LPC2148 and external components according to the verified circuit connections.
2. Open the project in Keil µVision.
3. Select the LPC2148 microcontroller.
4. Add all required source (`.c`) files and their corresponding header (`.h`) files.
5. Verify GPIO pin definitions and resolve any pin conflicts.
6. Build the project.
7. Generate the HEX file.
8. Load the HEX file into the LPC2148 using Flash Magic, or load it into the Proteus simulation.
9. Power the system and test the following operations:
   - Password authentication.
   - RTC-based laboratory status.
   - TV remote device control.
   - RTC date and time editing.
   - Device opening and closing time configuration.
   - Emergency operation.

## 10. Project Diagrams and Hardware Outputs

Create an `images` folder in your GitHub repository and upload the project images.

Suggested folder structure:

```text
SmartLab-Guardian/
│
├── README.md
│
├── images/
│   ├── block_diagram.png
│   ├── proteus.png
│   ├── rtc_display.jpg
│   ├── password_display.jpg
│   ├── ir_device_control.jpg
│   ├── rtc_edit.jpg
│   └── emergency.jpg
│
├── smartLabGuardian.c
├── check_password.c
├── RTC.c
├── RTC.h
├── set_time.c
├── set_time.h
├── kpm2.c
├── kpm.h
├── kpm_defines.h
├── lcd.c
├── lcd.h
├── lcd_defines.h
├── tsop.c
├── tsop.h
├── ext_interrupts_2.c
├── ext_interrupts.h
├── emergency_mode.c
├── main_menu.c
├── main_menu.h
├── delay.c
├── delay.h
├── defines.h
└── types.h
```

### 10.1 System Block Diagram

![SmartLab Guardian Block Diagram](images/smart_lab_blockdiagram.png)

### 10.2 System Flowchart

The following flowchart illustrates the working
of the SmartLab Guardian system.

![System Flowchart](images/SmartLab_Flowchart.png)

### 10.3 Proteus Simulation

![Proteus Simulation](images/proteus.png)

### 10.4 RTC Display

![RTC Display](images/rtc_display.jpeg)

### 10.5 Password Authentication

**1. Enter Password**

![Enter Password](images/enter_pwd.jpeg)

**2. Correct Password**

![Correct Password](images/correct_pwd.jpeg)

**3. Lab Access Granted**

![Lab Access Granted](images/lab_access_granted.jpeg)

**4. Wrong Password**

![Wrong Password](images/wrong_pwd.jpeg)

**5. Lab Access Denied**

![Lab Access Denied](images/lab_access_denied.jpeg)

### 10.6 IR Remote Device Control

**1. Device 1 – OFF**

![Device 1 OFF](images/D1_off.jpeg)

**2. Device 1 – ON**

![Device 1 ON](images/D1_on.jpeg)

**3. Device 2 – OFF**

![Device 2 OFF](images/D2_off.jpeg)

**4. Device 2 – ON**

![Device 2 ON](images/D2_on.jpeg)

### 10.7 RTC Edit Menu

**1. RTC and Device Configuration Menu**

![RTC and Device Configuration Menu](images/interrupt0_rtc.jpeg)

**2. RTC Date and Time Configuration**

![RTC Date and Time Configuration](images/rtc_edit.jpeg)

**3. Device Opening and Closing Time Configuration**

![Device Opening and Closing Time Configuration](images/device_edit.jpeg)

### 10.8 Emergency Operation

![Emergency Operation](images/emergency.jpeg)

*Note: Replace the image paths with the actual filenames and folder locations in your repository. Images will appear only after the corresponding files are uploaded.*

## 11. Applications

- Educational laboratory access control.
- Research laboratory equipment supervision.
- Embedded systems training laboratories.
- Time-restricted equipment operation.
- Laboratory safety and emergency indication.

## 12. Future Enhancements

- Store passwords and laboratory timings in non-volatile memory.
- Add multiple user authentication levels.
- Add access and activity logging.
- Interface relay drivers for properly isolated equipment control.
- Add wireless or IoT-based monitoring.
- Add fault detection and notification.
- Improve scheduling for different days and holidays.

## 13. Conclusion

SmartLab Guardian demonstrates the application of the LPC2148 ARM7 microcontroller in a secure and automated laboratory control system.

By integrating keypad-based password authentication, RTC-based scheduling, RC5 infrared remote control, LCD interfacing and external interrupt handling, the system provides a practical approach to laboratory access management and equipment supervision.

The project combines multiple embedded system peripherals and concepts into a single application, demonstrating practical knowledge of Embedded C programming, microcontroller interfacing and real-time control.

## Technologies Used

- Embedded C
- ARM7 LPC2148
- Keil µVision
- Proteus
- Real-Time Clock (RTC)
- 4×4 Matrix Keypad
- 16×2 LCD
- TSOP1738 IR Receiver
- RC5 Protocol
- External Interrupts

## Interrupt Mapping

| Interrupt | Function |
|---|---|
| EINT0 | RTC Edit / Main Menu |
| EINT1 | Emergency Handling |

---

**Project:** SmartLab Guardian  
**Platform:** LPC2148 ARM7  
**Programming Language:** Embedded C  
**Development Environment:** Keil µVision  
**Simulation:** Proteus
