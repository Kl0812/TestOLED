/************************************************
 crc.h
 CCITT CRC API Head File
 TestOLED DN20250218
 Version 1.0
 Author: Wang Jianzhong
 MicroCode Electronics Co.,Ltd.
 Copyright 2003-2024
 All rights reserved.
*************************************************
 CRC: X16+X12+X5+1
************************************************/

#ifndef MCE_CRC_H
#define MCE_CRC_H

#include <QtGlobal>

extern quint16 CRC_CalcuStr(uchar *Buf, quint16 Len);
#endif
