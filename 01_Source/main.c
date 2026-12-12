//main.c
#include <LPC214x.h>
#include "lcd.h"
#include "rtc.h"
#include "key_pad.h"
#include "eint0.h"
#include "aquaguardian.h"

int main(void)
{
    InitLCD();
    Init_KPM();
    RTC_Init();
    AquaGuardian_Init();
    EINT0_Init();

    // Display scrolling project title at startup
    AquaGuardian_WelcomeScreen();

    SetRTCAll(
        START_HOUR,
        START_MINUTE,
        START_SECOND,
        START_DATE,
        START_MONTH,
        START_YEAR,
        START_DAY
    );

    AquaGuardian_StartTimer();

    while (1)
    {
        if (gEINT0_Request == 1)
        {
            gEINT0_Request = 0;
            EINT0_Disable();

            ConfigureProject();

            EXTINT = (1U << 0);
            EINT0_Enable();
        }

        NormalOperation();
    }
}
