#include <LPC214x.h>
#include "types.h"
#include "defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"
#include "key_pad.h"
#include "delay.h"
#include "eint0.h"
#include "aquaguardian.h"

// Global Variables
u32 gGlassCount       = 0;
u32 gDailyTarget      = DEFAULT_DAILY_TARGET;
u32 gReminderInterval = DEFAULT_REMINDER_INTERVAL;

// Internal State Variables
static u32 gLastReminderTime    = 0;
static u32 gLastDisplaySecond   = 99;
static u32 gMissedReminderCount = 0;
static u32 gReminderActive      = 0;
static u8  gAlertPulseState     = 0;

static u32 gPreviousDate  = 0;
static u32 gPreviousMonth = 0;
static u32 gPreviousYear  = 0;

// Output Control Macros
#define GREEN_ON()       (IOSET1 = (1U << GREEN_LED))
#define GREEN_OFF()      (IOCLR1 = (1U << GREEN_LED))

#define YELLOW_ON()      (IOSET1 = (1U << YELLOW_LED))
#define YELLOW_OFF()     (IOCLR1 = (1U << YELLOW_LED))

#define RED_ON()         (IOSET1 = (1U << RED_LED))
#define RED_OFF()        (IOCLR1 = (1U << RED_LED))

#define BUZZER_ON()      (IOSET1 = (1U << BUZZER))
#define BUZZER_OFF()     (IOCLR1 = (1U << BUZZER))

// Internal Helper Functions
static u32 GetCurrentTimeInSeconds(void)
{
    s32 hour, min, sec;
    GetRTCTimeInfo(&hour, &min, &sec);
    return ((u32)hour * 3600U) + ((u32)min * 60U) + (u32)sec;
}

static u32 GetElapsedSeconds(u32 previous, u32 current)
{
    if (current >= previous)
        return current - previous;

    // Handle midnight rollover
    return (86400U - previous) + current;
}

static void EditTimeSubMenu(void)
{
    u32 hour, min, sec;

    CmdLCD(CLEAR_LCD);
    StrLCD("HOUR (0-23) #:");
    hour = ReadNum(2);
    if (hour > 23) hour = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("MIN (0-59) #:");
    min = ReadNum(2);
    if (min > 59) min = 0;

    CmdLCD(CLEAR_LCD);
    StrLCD("SEC (0-59) #:");
    sec = ReadNum(2);
    if (sec > 59) sec = 0;

    SetRTCTimeInfo(hour, min, sec);

    CmdLCD(CLEAR_LCD);
    StrLCD("TIME UPDATED!");
    delay_ms(800);
}

static void EditDateSubMenu(void)
{
    u32 date, month, year, day;

    CmdLCD(CLEAR_LCD);
    StrLCD("DATE (1-31) #:");
    date = ReadNum(2);
    if (date < 1 || date > 31) date = 1;

    CmdLCD(CLEAR_LCD);
    StrLCD("MONTH (1-12) #:");
    month = ReadNum(2);
    if (month < 1 || month > 12) month = 1;

    CmdLCD(CLEAR_LCD);
    StrLCD("YEAR (YYYY) #:");
    year = ReadNum(4);
    if (year < 2000 || year > 2099) year = 2026;

    CmdLCD(CLEAR_LCD);
    StrLCD("DAY (0=SUN-6) #:");
    day = ReadNum(1);
    if (day > 6) day = 0;

    SetRTCDateInfo(date, month, year);
    SetRTCDay(day);

    gPreviousDate  = date;
    gPreviousMonth = month;
    gPreviousYear  = year;

    CmdLCD(CLEAR_LCD);
    StrLCD("DATE UPDATED!");
    delay_ms(800);
}

static void EditGoalSubMenu(void)
{
    u32 target;

    CmdLCD(CLEAR_LCD);
    StrLCD("DAILY TARGET #:");
    target = ReadNum(2);
    if (target == 0) target = DEFAULT_DAILY_TARGET;

    gDailyTarget         = target;
    gGlassCount          = 0;
    gMissedReminderCount = 0;

    GREEN_OFF();
    RED_OFF();

    CmdLCD(CLEAR_LCD);
    StrLCD("GOAL UPDATED!");
    delay_ms(800);
}

static void EditIntervalSubMenu(void)
{
    u32 interval;

    CmdLCD(CLEAR_LCD);
    StrLCD("INTERVAL SEC #:");
    interval = ReadNum(4);
    if (interval == 0) interval = DEFAULT_REMINDER_INTERVAL;

    gReminderInterval = interval;

    CmdLCD(CLEAR_LCD);
    StrLCD("INTVL UPDATED!");
    delay_ms(800);
}

// Startup Scrolling Splash Screen
void AquaGuardian_WelcomeScreen(void)
{
    // Padded title so "AQUAGUARDIAN" scrolls smoothly from right to left
    const s8 titleBanner[] = "                AQUAGUARDIAN                ";
    u32 i, j;

    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("SMART HYDRATION ");

    // Scroll 28 steps across Line 1 (~3.3 seconds total)
    for (i = 0; i < 28; i++)
    {
        CmdLCD(GOTO_LINE1_POS0);
        for (j = 0; j < 16; j++)
        {
            CharLCD((u8)titleBanner[i + j]);
        }
        delay_ms(120);
    }

    CmdLCD(CLEAR_LCD);
}

// Initialization
void AquaGuardian_Init(void)
{
	  // Configure P0.2 as GPIO input for Drink Increment Button
    PINSEL0 &= ~(3U << (DRINK_BTN * 2));
    IODIR0  &= ~(1U << DRINK_BTN);
    // Configure P1.24-P1.27 as outputs for LEDs and Buzzer
    IODIR1 |= (1U << GREEN_LED) | (1U << YELLOW_LED) |
              (1U << RED_LED)   | (1U << BUZZER);

    GREEN_OFF();
    YELLOW_OFF();
    RED_OFF();
    BUZZER_OFF();

    gGlassCount          = 0;
    gDailyTarget         = DEFAULT_DAILY_TARGET;
    gReminderInterval    = DEFAULT_REMINDER_INTERVAL;
    gMissedReminderCount = 0;
    gReminderActive      = 0;
    gAlertPulseState     = 0;
}

void AquaGuardian_StartTimer(void)
{
    s32 date, month, year;

    GetRTCDateInfo(&date, &month, &year);
    gPreviousDate  = (u32)date;
    gPreviousMonth = (u32)month;
    gPreviousYear  = (u32)year;

    gLastReminderTime    = GetCurrentTimeInSeconds();
    gLastDisplaySecond   = 99;
    gMissedReminderCount = 0;
    gReminderActive      = 0;
    gAlertPulseState     = 0;
}

// Menu-Driven Configuration (EINT0)
void ConfigureProject(void)
{
    u32 choice;

    // Pause alerts while in configuration menu
    YELLOW_OFF();
    BUZZER_OFF();

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1:TIME 2:DT 3:GL");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("4:INTVL   5:EXIT");

        choice = keyscan();

        if (choice == '1')
        {
            EditTimeSubMenu();
        }
        else if (choice == '2')
        {
            EditDateSubMenu();
        }
        else if (choice == '3')
        {
            EditGoalSubMenu();
        }
        else if (choice == '4')
        {
            EditIntervalSubMenu();
        }
        else if (choice == '5' || choice == '#')
        {
            break;
        }
        else
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("INVALID OPTION!");
            delay_ms(600);
        }
    }

    // Re-evaluate status LEDs and restart reminder timer after config
    gReminderActive    = 0;
    gAlertPulseState   = 0;
    gLastReminderTime  = GetCurrentTimeInSeconds();
    gLastDisplaySecond = 99;

    if (gGlassCount >= gDailyTarget)
    {
        GREEN_ON();
        RED_OFF();
    }
    else
    {
        GREEN_OFF();
    }

    CmdLCD(CLEAR_LCD);
}

// Process Drink Acknowledgment
void ProcessDrinkKey(void)
{
    u32 percent;

    gGlassCount++;

    // Clear active reminder and missed count
    gReminderActive      = 0;
    gMissedReminderCount = 0;
    gAlertPulseState     = 0;

    YELLOW_OFF();
    RED_OFF();
    BUZZER_OFF();

    // Schedule next reminder interval from now
    gLastReminderTime = GetCurrentTimeInSeconds();

    // Calculate progress percentage
    percent = (gGlassCount * 100U) / gDailyTarget;
    if (percent > 100U) percent = 100U;

    // Brief confirmation feedback on LCD
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("WATER LOGGED!");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("DONE:");
    U32LCD(gGlassCount);
    CharLCD('/');
    U32LCD(gDailyTarget);
    StrLCD(" (");
    U32LCD(percent);
    StrLCD("%)");

    if (gGlassCount >= gDailyTarget)
    {
        GREEN_ON();
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("GOAL ACHIEVED!  ");
    }
    else
    {
        GREEN_OFF();
    }

    delay_ms(1000);
    CmdLCD(CLEAR_LCD);
    gLastDisplaySecond = 99;
}

// Reminder Check & Alerts
static void TriggerReminder(void)
{
    gReminderActive  = 1;
    gAlertPulseState = 1;
    gMissedReminderCount++;

    GREEN_OFF();
    YELLOW_ON();
    BUZZER_ON();

    // Turn on Red LED if user missed 3 or more consecutive reminders
    if (gMissedReminderCount >= 3)
    {
        RED_ON();
    }
}

void CheckReminder(void)
{
    u32 currentTime = GetCurrentTimeInSeconds();

    // Stop reminders once daily goal is met
    if (gGlassCount >= gDailyTarget)
    {
        gReminderActive  = 0;
        gAlertPulseState = 0;
        YELLOW_OFF();
        RED_OFF();
        BUZZER_OFF();
        GREEN_ON();
        return;
    }

    // Check if scheduled interval has elapsed
    if (GetElapsedSeconds(gLastReminderTime, currentTime) >= gReminderInterval)
    {
        TriggerReminder();
        gLastReminderTime = currentTime;
    }
}

// Midnight Rollover Check
static void CheckNewDay(void)
{
    s32 date, month, year;

    GetRTCDateInfo(&date, &month, &year);

    if ((u32)date  != gPreviousDate  ||
        (u32)month != gPreviousMonth ||
        (u32)year  != gPreviousYear)
    {
        // Reset daily counters & status LEDs while retaining gDailyTarget
        gGlassCount          = 0;
        gMissedReminderCount = 0;
        gReminderActive      = 0;
        gAlertPulseState     = 0;

        YELLOW_OFF();
        RED_OFF();
        BUZZER_OFF();
        GREEN_OFF();

        gPreviousDate  = (u32)date;
        gPreviousMonth = (u32)month;
        gPreviousYear  = (u32)year;

        gLastReminderTime  = GetCurrentTimeInSeconds();
        gLastDisplaySecond = 99;
        CmdLCD(CLEAR_LCD);
    }
}

// LCD Dashboard Update
void UpdateDisplay(void)
{
    s32 hour, min, sec;
    s32 date, month, year, day;
    u32 remaining, percent;

    GetRTCTimeInfo(&hour, &min, &sec);

    // Refresh once per second to prevent LCD flicker
    if ((u32)sec == gLastDisplaySecond)
        return;

    gLastDisplaySecond = (u32)sec;

    // Pulse Yellow LED and Buzzer together at 1 Hz while reminder is active
    if (gReminderActive)
    {
        gAlertPulseState ^= 1U;
        if (gAlertPulseState)
        {
            YELLOW_ON();
            BUZZER_ON();
        }
        else
        {
            YELLOW_OFF();
            BUZZER_OFF();
        }
    }

    GetRTCDateInfo(&date, &month, &year);
    GetRTCDay(&day);

    remaining = (gGlassCount < gDailyTarget) ? (gDailyTarget - gGlassCount) : 0;
    percent   = (gGlassCount * 100U) / gDailyTarget;
    if (percent > 100U) percent = 100U;

    // Line 1: Alternate "DRINK WATER!" alert every 2s during reminder, else show RTC Time + Day
if (gReminderActive && ((sec % 4) >= 2))
{
CmdLCD(GOTO_LINE1_POS0);
StrLCD("DRINK WATER! [A]");
}
else
{
DisplayRTCTime((u32)hour, (u32)min, (u32)sec);
CharLCD(' ');
DisplayRTCDay((u32)day);
StrLCD("   ");
}
// Line 2: DD/MM C:x R:y % (16 chars cleanly formatted)
CmdLCD(GOTO_LINE2_POS0);
CharLCD((u8)((date / 10) + '0'));
CharLCD((u8)((date % 10) + '0'));
CharLCD('/');
CharLCD((u8)((month / 10) + '0'));
CharLCD((u8)((month % 10) + '0'));
CharLCD(' ');
CharLCD('C');
U32LCD(gGlassCount);
CharLCD(' ');
CharLCD('R');
U32LCD(remaining);
CharLCD(' ');
U32LCD(percent);
StrLCD("%  ");
}
// Normal Operation Loop
void NormalOperation(void)
{
u32 key;
CheckNewDay();
	// 1. Check P0.2 Drink Button (Active-Low with 10k pull-up to 3.3V)
if (READBIT(IOPIN0, DRINK_BTN) == 0)
{
    delay_ms(20);
    if (READBIT(IOPIN0, DRINK_BTN) == 0)
    {
        ProcessDrinkKey();
        while (READBIT(IOPIN0, DRINK_BTN) == 0);
        delay_ms(20);
    }
}

// 1. Check Keypad 'A' key (Non-blocking check via colscan)
if (colscan() == 0)
{
key = keyscan();
if (key == 'A')
{
ProcessDrinkKey();
}
}
// 2. Evaluate Reminder Interval
CheckReminder();
// 3. Refresh LCD & Pulsing Status Alerts
UpdateDisplay();
}
