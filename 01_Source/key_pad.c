#include <LPC214x.h>
#include "types.h"
#include "defines.h"
#include "delay.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "keypad_defines.h"
#include "key_pad.h"

// Standard 4x4 Matrix Keypad Lookup Table (All ASCII Characters)
static const u8 KPMLUT[4][4] =
{
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

void Init_KPM(void)
{
    // Configure Rows P1.16-P1.19 as outputs, Columns P1.20-P1.23 as inputs
    WRITENIBBLE(IODIR1, ROW0, 0xF);
    WRITENIBBLE(IODIR1, COL0, 0x0);
    IOCLR1 = (0xF << ROW0);
}

u32 colscan(void)
{
    if (READNIBBLE(IOPIN1, COL0) < 0xF)
        return 0;
    else
        return 1;
}

u32 rowcheck(void)
{
    u32 rno;
    for (rno = 0; rno < 4; rno++)
    {
        WRITENIBBLE(IOPIN1, ROW0, (~(1U << rno)));
        if (colscan() == 0)
            break;
    }
    IOCLR1 = (0xF << ROW0);
    return rno;
}

u32 colcheck(void)
{
    u32 cno;
    for (cno = 0; cno < 4; cno++)
    {
        if (READBIT(IOPIN1, (cno + COL0)) == 0)
            break;
    }
    return cno;
}

u32 keyscan(void)
{
    u32 rno, cno, key;

    // Wait for key press + debounce
    while (colscan());
    delay_ms(20);

    rno = rowcheck();
    cno = colcheck();

    if (rno < 4 && cno < 4)
        key = KPMLUT[rno][cno];
    else
        key = 0;

    // Wait for key release + debounce
    while (!colscan());
    delay_ms(20);

    return key;
}

// Reads up to maxDigits numeric characters with live LCD echo and '*' backspace
u32 ReadNum(u8 maxDigits)
{
    u32 key;
    u32 num = 0;
    u8 count = 0;

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("                ");
    CmdLCD(GOTO_LINE2_POS0);
    CmdLCD(DSP_ON_CUR_BLK);

    while (1)
    {
        key = keyscan();

        if (key >= '0' && key <= '9')
        {
            if (count < maxDigits)
            {
                num = (num * 10) + (key - '0');
                CharLCD((u8)key);
                count++;
            }
        }
        else if (key == '*') // Backspace
        {
            if (count > 0)
            {
                num /= 10;
                count--;
                CmdLCD(GOTO_LINE2_POS0 + count);
                CharLCD(' ');
                CmdLCD(GOTO_LINE2_POS0 + count);
            }
        }
        else if (key == '#') // Enter / Confirm
        {
            break;
        }
    }

    CmdLCD(DSP_ON_CUR_OFF);
    return num;
}
