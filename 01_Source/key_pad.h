#ifndef KEY_PAD_H
#define KEY_PAD_H

#include "types.h"

void Init_KPM(void);
u32 colscan(void);
u32 rowcheck(void);
u32 colcheck(void);
u32 keyscan(void);
u32 ReadNum(u8 maxDigits);

#endif
