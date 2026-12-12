#include <LPC214x.h>
#include "types.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"

#define RTC_ENABLE (1 << 0)
#define RTC_RESET  (1 << 1)
#define RTC_CLKSRC (1 << 4)

static const s8 week[7][4] =
{
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
};

void RTC_Init(void)
{
    CCR = RTC_RESET;
    CCR = RTC_ENABLE | RTC_CLKSRC;
}

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    *hour   = (s32)HOUR;
    *minute = (s32)MIN;
    *second = (s32)SEC;
}

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    CCR &= ~RTC_ENABLE;
    HOUR = hour;
    MIN  = minute;
    SEC  = second;
    CCR |= RTC_ENABLE;
}

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    *date  = (s32)DOM;
    *month = (s32)MONTH;
    *year  = (s32)YEAR;
}

void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    CCR &= ~RTC_ENABLE;
    DOM   = date;
    MONTH = month;
    YEAR  = year;
    CCR |= RTC_ENABLE;
}

void GetRTCDay(s32 *dow)
{
    *dow = (s32)DOW;
}

void SetRTCDay(u32 dow)
{
    CCR &= ~RTC_ENABLE;
    DOW = dow;
    CCR |= RTC_ENABLE;
}

void SetRTCAll(u32 hour, u32 minute, u32 second,
               u32 date, u32 month, u32 year, u32 day)
{
    CCR &= ~RTC_ENABLE;
    HOUR  = hour;
    MIN   = minute;
    SEC   = second;
    DOM   = date;
    MONTH = month;
    YEAR  = year;
    DOW   = day;
    CCR |= RTC_ENABLE;
}

void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);
    CharLCD((u8)((hour / 10) + '0'));
    CharLCD((u8)((hour % 10) + '0'));
    CharLCD(':');
    CharLCD((u8)((minute / 10) + '0'));
    CharLCD((u8)((minute % 10) + '0'));
    CharLCD(':');
    CharLCD((u8)((second / 10) + '0'));
    CharLCD((u8)((second % 10) + '0'));
}

void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);
    CharLCD((u8)((date / 10) + '0'));
    CharLCD((u8)((date % 10) + '0'));
    CharLCD('/');
    CharLCD((u8)((month / 10) + '0'));
    CharLCD((u8)((month % 10) + '0'));
    CharLCD('/');
    U32LCD(year);
}

void DisplayRTCDay(u32 day)
{
    CmdLCD(GOTO_LINE1_POS0 + 10);
    if (day <= SAT)
    {
        StrLCD((s8 *)week[day]);
    }
}
