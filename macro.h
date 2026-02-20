/************************************************
 MACRO.H
 Global Macro Define 
 Version 1.0
 Author: Wang Jianzhong
 MicroCode Electronics Co.,Ltd.
 Copyright 2003-2020
 All rights reserved.
************************************************/

#ifndef MCE_MACRO_H
#define MCE_MACRO_H

#ifndef NULL
#define NULL                 ((void *)0)
#endif

#define TRUE        1
#define FALSE       0

#define ENABLE      1
#define DISABLE     0

#define OPEN        1
#define CLOSE       0

#define PWRON       0x04
#define SOFTRST     0x08

#define PIO_LVL_HGH 1
#define PIO_LVL_LOW 0

#ifndef BIT
#define BIT(x)	(1 << (x))
#endif

typedef unsigned char        BYTE;
typedef unsigned char        BOOL;
typedef unsigned short       WORD;
typedef unsigned long        DWORD;

typedef unsigned char        UCHAR;
typedef unsigned short       USHORT;
typedef unsigned short       UWORD;
typedef unsigned long        ULONG;
typedef unsigned long long   ULLONG;

typedef unsigned char        BYTE;
typedef unsigned char        BOOL;
typedef unsigned short       WORD;
typedef unsigned long        DWORD;

typedef long long            SLLONG;

typedef union
{
  WORD W;
  struct
  {
    BYTE L;
    BYTE H;
  } WB;
} WORD_BYTE;

typedef union
{
  short D;
  BYTE B[4];
} SWORD_BYTE;

typedef union
{
  DWORD D;
  BYTE B[4];
} DWORD_BYTE;

typedef union
{
  long D;
  BYTE B[4];
} LONG_BYTE;

typedef union
{
  DWORD D;
  WORD W[2];
} DWORD_WORD;

typedef union
{
  ULLONG L;
  BYTE B[8];
} ULLONG_BYTE;

typedef union
{
  long long D;
  BYTE B[8];
} SLLONG_BYTE;

#endif
