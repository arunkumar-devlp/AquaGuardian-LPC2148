#ifndef DEFINES_H
#define DEFINES_H

#include "types.h"

#define WRITEBYTE(WORD, STARTBIT, BYTE) \
        ((WORD) = ((WORD) & ~((u32)0xFF << (STARTBIT))) | \
                  ((u32)(BYTE) << (STARTBIT)))

#define READBIT(WORD, BIT) \
        (((WORD) >> (BIT)) & 1U)

#define WRITEBIT(WORD, BIT, BITLEVEL) \
        ((WORD) = ((WORD) & ~(1U << (BIT))) | \
                  ((u32)(BITLEVEL) << (BIT)))

#define READWRITEBIT(WORD, DBIT, SBIT) \
        ((WORD) = ((WORD) & ~(1U << (DBIT))) | \
                  ((((WORD) >> (SBIT)) & 1U) << (DBIT)))

#define READWRITEBIT2(DWORD, DBIT, SWORD, SBIT) \
        ((DWORD) = ((DWORD) & ~(1U << (DBIT))) | \
                   ((((SWORD) >> (SBIT)) & 1U) << (DBIT)))

#define WRITENIBBLE(WORD, STARTBIT, NIBBLE) \
        ((WORD) = ((WORD) & ~((u32)0xF << (STARTBIT))) | \
                  ((u32)(NIBBLE) << (STARTBIT)))

#define READNIBBLE(WORD, SBIT) \
        (((WORD) >> (SBIT)) & 0xFU)

#define CLRBIT(WORD, BIT) \
        ((WORD) &= ~(1U << (BIT)))

#endif
