#ifndef AQUAGUARDIAN_H
#define AQUAGUARDIAN_H

#include "types.h"

// Initial Boot Date & Time
#define START_HOUR                 10
#define START_MINUTE               00
#define START_SECOND               00

#define START_DATE                 26
#define START_MONTH                9
#define START_YEAR                 2026
#define START_DAY                  6    // Saturday

// Default Hydration Parameters
#define DEFAULT_DAILY_TARGET       8
#define DEFAULT_REMINDER_INTERVAL  30   // 30s for Proteus testing; set 3600 for 1 hr

// Hardware Pin Definitions
#define GREEN_LED                  24   // P1.24 Goal Achieved
#define YELLOW_LED                 25   // P1.25 Active Reminder (Blinking)
#define RED_LED                    26   // P1.26 Multiple Missed Reminders (>= 3)
#define BUZZER                     27   // P1.27 Audible Alert (Pulsed)
#define DRINK_BTN                  2    // P0.2 Active-Low Drink Increment Button

// Public APIs
void AquaGuardian_WelcomeScreen(void);
void AquaGuardian_Init(void);
void AquaGuardian_StartTimer(void);
void ConfigureProject(void);
void ProcessDrinkKey(void);
void CheckReminder(void);
void UpdateDisplay(void);
void NormalOperation(void);

#endif
