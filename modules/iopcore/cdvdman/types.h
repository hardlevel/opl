/*
 * Basic type definitions for PS2 SMB2 support
 */

#ifndef __TYPES_H__
#define __TYPES_H__

typedef unsigned char u8;
typedef unsigned short u16;
// typedef unsigned int u32;  // Commented out to avoid conflict with tamtypes.h
typedef unsigned long long u64;

typedef signed char s8;
typedef signed short s16;
// typedef signed int s32;   // Commented out to avoid conflict with tamtypes.h
typedef signed long long s64;

typedef volatile u8 vu8;
typedef volatile u16 vu16;
// typedef volatile u32 vu32; // Commented out to avoid conflict with tamtypes.h
typedef volatile u64 vu64;

typedef volatile s8 vs8;
typedef volatile s16 vs16;
// typedef volatile s32 vs32; // Commented out to avoid conflict with tamtypes.h
typedef volatile s64 vs64;

#ifndef NULL
#define NULL ((void*)0)
#endif

#endif /* __TYPES_H__ */