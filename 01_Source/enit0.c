#include <LPC214x.h>
#include "types.h"
#include "eint0.h"

volatile u32 gEINT0_Request = 0;

void eint0_isr(void) __irq;

void EINT0_Init(void)
{
    // Configure P0.1 as EINT0 (PINSEL0 bits [3:2] = 11)
    PINSEL0 &= ~(3U << 2);
    PINSEL0 |=  (3U << 2);

    // Configure VIC Slot 0 for EINT0 (Channel 14)
    VICIntSelect &= ~(1U << EINT0_VIC_CHNO);
    VICVectAddr0 = (u32)eint0_isr;
    VICVectCntl0 = (1U << 5) | EINT0_VIC_CHNO;

    // Edge-sensitive, falling-edge triggered
    EXTMODE  |=  (1U << 0);
    EXTPOLAR &= ~(1U << 0);
    EXTINT    =  (1U << 0);

    EINT0_Enable();
}

void EINT0_Enable(void)
{
    VICIntEnable = (1U << EINT0_VIC_CHNO);
}

void EINT0_Disable(void)
{
    VICIntEnClr = (1U << EINT0_VIC_CHNO);
}

void eint0_isr(void) __irq
{
    // Non-blocking ISR: defer menu execution to main loop
    gEINT0_Request = 1;

    EXTINT = (1U << 0);
    VICVectAddr = 0;
}
