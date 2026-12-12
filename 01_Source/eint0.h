#ifndef EINT0_H
#define EINT0_H

#include "types.h"

#define EINT0_VIC_CHNO 14

extern volatile u32 gEINT0_Request;

void EINT0_Init(void);
void EINT0_Enable(void);
void EINT0_Disable(void);

#endif
