# AquaGuardian – Smart Water Drinking Reminder System

## 1. Project Overview

AquaGuardian is an LPC2148 ARM7-based Smart Water Drinking Reminder System developed using Embedded C. The system reminds users to drink water at regular intervals and monitors daily water consumption.

## 2. Objectives

- Display real-time date and time using RTC.
- Generate automatic hourly drinking reminders.
- Record water consumption using a push button.
- Maintain a configurable daily hydration goal.
- Display consumed and remaining glasses on the LCD.
- Indicate hydration status using LEDs.
- Generate audible reminders using a buzzer.
- Automatically reset daily consumption records at midnight.

## 3. Hardware Requirements

- LPC2148 ARM7 Microcontroller
- 16×2 LCD
- 4×4 Matrix Keypad
- RTC
- LEDs
- Push Buttons / Switches
- Buzzer
- USB-UART Converter / DB-9 Cable

## 4. Software Requirements

- Embedded C
- Keil uVision4
- Flash Magic

## 5. Repository Structure

- `01_Source/` – Embedded C source and header files.
- `02_Keil_Project/` – Keil project files.
- `03_Hardware/` – Circuit diagrams and pin configuration.
- `04_Documentation/` – Project report and test cases.
- `05_Media/` – Hardware photographs and demonstration videos.

## 6. Working Principle

The RTC maintains the current date and time. The LPC2148 monitors the scheduled drinking interval and activates the buzzer, yellow LED and LCD reminder when required.

When the user drinks water and presses the Drink button, the consumption counter is incremented. The LCD updates the hydration progress and remaining daily target.

The system provides a keypad-based configuration interface for updating the daily hydration goal and RTC settings. At midnight, the daily consumption counter is reset while the configured goal is retained.

## 7. Testing and Validation

Functional test cases and actual hardware verification results are documented in `04_Documentation/`.

## 8. Project Implementation

Target Controller: LPC2148 ARM7

Programming Language: Embedded C

Development Environment: Keil uVision4

Programming Tool: Flash Magic

## 9. Author

J Arun Kumar

Embedded Systems Project
