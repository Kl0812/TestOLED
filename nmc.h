/************************************************
 NMC.H
 MicroCode Control Command API Header File
 TestOLED DN20250218
 Version 1.0
 Author: Wang Jianzhong
 MicroCode Electronics Co.,Ltd.
 Copyright 2003-2025
 All rights reserved.
************************************************/

#ifndef MCE_NMC_H
#define MCE_NMC_H

#include <QtGlobal>

#define NMC_OVT_RCV               5000                                         /* Overtime for Receive Command */
#define NMC_OVT_DAT               10000                                        /* Overtime for Receive More Data */
#define NMC_SIZ_CMDMIN            7                                            /* min Command Length */

#define NMC_SIZ_RCVBUF            1024                                         /* Buf Size, Need 1024 */
#define NMC_SIZ_SNDBUF            2048                                         /* Buf Size, Need 2048 */

#define NMC_COD_STA               0x7E                                         /* Start Byte A */                                 
#define NMC_COD_STB               0x7F                                         /* Start Byte B */                                 
#define NMC_FRM_HEAD              "\x7E\x7F"                                   /* Frame Head */

//Class Define for TestOLED_NMC Frame
#define NMC_CLS_RTN               0x00
#define NMC_CLS_INF               0x01
#define NMC_CLS_DAT               0x02

//Value Define NMC_ProcPhase;
#define NMC_PRC_PHS_IDL           0
#define NMC_PRC_PHS_DAT           1
#define NMC_PRC_PHS_CMD           2

//Address Define for NMC Frame
#define NMC_RCV_STA               0
#define NMC_RCV_STB               1
#define NMC_RCV_LNL               2
#define NMC_RCV_LNH               3
#define NMC_RCV_CLS               4
#define NMC_RCV_DAT               5

#define NMC_SND_STA               0
#define NMC_SND_STB               1
#define NMC_SND_LNL               2
#define NMC_SND_LNH               3
#define NMC_SND_CMD               4
#define NMC_SND_ARG               5

//NMC Command Code
#define NMC_SYS_RTN               0x00
#define NMC_SYS_HEL               0x01
#define NMC_SYS_RST               0x02
#define NMC_SYS_INF_ADS           0x03
#define NMC_SYS_SET_ADS           0x04
#define NMC_SYS_CTR_LHC           0x05
#define NMC_SYS_INF_RTC           0x0C
#define NMC_SYS_SET_RTC           0x0D
#define NMC_SYS_SAV_FRM           0x0E
#define NMC_SYS_ULK_FRM           0x0F

#define NMC_SYS_INF_CLS           0x10
#define NMC_SYS_INF_PDN           0x11
#define NMC_SYS_INF_PDV           0x12
#define NMC_SYS_INF_HDV           0x13
#define NMC_SYS_INF_SDV           0x14
#define NMC_SYS_INF_DMN           0x15

#define NMC_PDC                   0x20
#define NMC_PDC_INF_PID           (NMC_PDC+0x00)
#define NMC_PDC_SET_PID           (NMC_PDC+0x01)
#define NMC_PDC_INF_NAM           (NMC_PDC+0x02)
#define NMC_PDC_SET_NAM           (NMC_PDC+0x03)
#define NMC_PDC_INF_ADS           (NMC_PDC+0x04)
#define NMC_PDC_SET_ADS           (NMC_PDC+0x05)
#define NMC_PDC_INF_TEL           (NMC_PDC+0x06)
#define NMC_PDC_SET_TEL           (NMC_PDC+0x07)
#define NMC_PDC_INF_WEB           (NMC_PDC+0x08)
#define NMC_PDC_SET_WEB           (NMC_PDC+0x09)

#define NMC_PDC_INF_PTM           (NMC_PDC+0x10)
#define NMC_PDC_SET_PTM           (NMC_PDC+0x11)
#define NMC_PDC_INF_STM           (NMC_PDC+0x12)
#define NMC_PDC_SET_STM           (NMC_PDC+0x13)
#define NMC_PDC_INF_RTM           (NMC_PDC+0x14)
#define NMC_PDC_SET_RTM           (NMC_PDC+0x15)
#define NMC_PDC_INF_UTM           (NMC_PDC+0x16)
#define NMC_PDC_SET_UTM           (NMC_PDC+0x17)
#define NMC_PDC_INF_BTM           (NMC_PDC+0x18)
#define NMC_PDC_SET_BTM           (NMC_PDC+0x19)

#define NMC_PCB                   0x40
#define NMC_PCB_TST_CPU           (NMC_PCB+0x00)
#define NMC_PCB_TST_RAM           (NMC_PCB+0x01)
#define NMC_PCB_TST_ROM           (NMC_PCB+0x02)
#define NMC_PCB_TST_FRM           (NMC_PCB+0x03)
#define NMC_PCB_TST_ERM           (NMC_PCB+0x04)
#define NMC_PCB_TST_RTC           (NMC_PCB+0x05)
#define NMC_PCB_TST_ADC           (NMC_PCB+0x06)

#define NMC_PNL                   0x50
#define NMC_PNL_INF_STS           (NMC_PNL+0x00)
#define NMC_PNL_INF_PAR           (NMC_PNL+0x01)
#define NMC_PNL_SET_PAR           (NMC_PNL+0x02)
#define NMC_PNL_INF_PPS           (NMC_PNL+0x03)
#define NMC_PNL_SET_PPS           (NMC_PNL+0x04)
#define NMC_PNL_INF_GMA           (NMC_PNL+0x05)
#define NMC_PNL_SET_GMA           (NMC_PNL+0x06)
#define NMC_PNL_SET_GM0           (NMC_PNL+0x07)
#define NMC_PNL_SET_GMX           (NMC_PNL+0x08)
#define NMC_PNL_PRM_GMA           (NMC_PNL+0x09)
#define NMC_PNL_INF_REG           (NMC_PNL+0x0A)
#define NMC_PNL_SET_REG           (NMC_PNL+0x0B)
#define NMC_PNL_INF_ERM           (NMC_PNL+0x0C)
#define NMC_PNL_SET_ERM           (NMC_PNL+0x0D)
#define NMC_PNL_INF_EDI           (NMC_PNL+0x0E)
#define NMC_PNL_SET_EDI           (NMC_PNL+0x0F)

#define NMC_I2C                   0x60
#define NMC_I2C_INF_STS           (NMC_I2C+0x00)
#define NMC_I2C_CTL_WRC           (NMC_I2C+0x01)
#define NMC_I2C_CTL_RDC           (NMC_I2C+0x02)
#define NMC_I2C_CTL_CMD           (NMC_I2C+0x03)
#define NMC_I2C_INF_ALM           (NMC_I2C+0x04)
#define NMC_I2C_SET_ALM           (NMC_I2C+0x05)
#define NMC_I2C_INF_ADS           (NMC_I2C+0x06)
#define NMC_I2C_SET_ADS           (NMC_I2C+0x07)
#define NMC_I2C_INF_SPD           (NMC_I2C+0x08)
#define NMC_I2C_SET_SPD           (NMC_I2C+0x09)
#define NMC_I2C_INF_PRT           (NMC_I2C+0x0A)
#define NMC_I2C_SET_PRT           (NMC_I2C+0x0B)
#define NMC_I2C_INF_PIN           (NMC_I2C+0x0C)
#define NMC_I2C_SET_PIN           (NMC_I2C+0x0D)

#define NMC_SPI                   0x70
#define NMC_SPI_INF_STS           (NMC_SPI+0x00)
#define NMC_SPI_CTL_WRC           (NMC_SPI+0x01)
#define NMC_SPI_CTL_RDC           (NMC_SPI+0x02)
#define NMC_SPI_CTL_CMD           (NMC_SPI+0x03)
#define NMC_SPI_INF_MOD           (NMC_SPI+0x04)
#define NMC_SPI_SET_MOD           (NMC_SPI+0x05)
#define NMC_SPI_INF_FMT           (NMC_SPI+0x06)
#define NMC_SPI_SET_FMT           (NMC_SPI+0x07)
#define NMC_SPI_INF_SPD           (NMC_SPI+0x08)
#define NMC_SPI_SET_SPD           (NMC_SPI+0x09)
#define NMC_SPI_INF_PRT           (NMC_SPI+0x0A)
#define NMC_SPI_SET_PRT           (NMC_SPI+0x0B)
#define NMC_SPI_INF_PIN           (NMC_SPI+0x0C)
#define NMC_SPI_SET_PIN           (NMC_SPI+0x0D)

#define NMC_DSI                   0x80U
#define NMC_DSI_INF_STS           (NMC_DSI+0x00)
#define NMC_DSI_CTL_WRC           (NMC_DSI+0x01)
#define NMC_DSI_CTL_RDC           (NMC_DSI+0x02)
#define NMC_DSI_CTL_CMD           (NMC_DSI+0x03)
#define NMC_DSI_INF_PRT           (NMC_DSI+0x04)
#define NMC_DSI_SET_PRT           (NMC_DSI+0x05)
#define NMC_DSI_INF_LAN           (NMC_DSI+0x06)
#define NMC_DSI_SET_LAN           (NMC_DSI+0x07)
#define NMC_DSI_INF_FMT           (NMC_DSI+0x08)
#define NMC_DSI_SET_FMT           (NMC_DSI+0x09)
#define NMC_DSI_INF_FLG           (NMC_DSI+0x0A)
#define NMC_DSI_SET_FLG           (NMC_DSI+0x0B)
#define NMC_DSI_INF_BPC           (NMC_DSI+0x0C)
#define NMC_DSI_SET_BPC           (NMC_DSI+0x0D)

#define NMC_DSI_INF_DLR           (NMC_DSI+0x10)
#define NMC_DSI_SET_DLR           (NMC_DSI+0x11)
#define NMC_DSI_INF_DSC           (NMC_DSI+0x12)
#define NMC_DSI_SET_DSC           (NMC_DSI+0x13)
#define NMC_DSI_INF_PHY           (NMC_DSI+0x14)
#define NMC_DSI_SET_PHY           (NMC_DSI+0x15)

#define NMC_DSI_CTL_LPM           (NMC_DSI+0x18)
#define NMC_DSI_CTL_CRT           (NMC_DSI+0x19)
#define NMC_DSI_CTL_DSI           (NMC_DSI+0x1A)
#define NMC_DSI_CTL_VOP           (NMC_DSI+0x1B)

#define NMC_CSI                   0xA0U
#define NMC_CSI_INF_STS           (NMC_CSI+0x00)
#define NMC_CSI_CTL_CAP           (NMC_CSI+0x01)
#define NMC_CSI_INF_PRT           (NMC_CSI+0x02)
#define NMC_CSI_SET_PRT           (NMC_CSI+0x03)
#define NMC_CSI_INF_LAN           (NMC_CSI+0x04)
#define NMC_CSI_SET_LAN           (NMC_CSI+0x05)
#define NMC_CSI_INF_FMT           (NMC_CSI+0x06)
#define NMC_CSI_SET_FMT           (NMC_CSI+0x07)

#define NMC_NET                   0xB0U
#define NMC_NET_INF_STS           (NMC_NET+0x00)
#define NMC_NET_INF_MAC           (NMC_NET+0x01)
#define NMC_NET_SET_MAC           (NMC_NET+0x02)
#define NMC_NET_INF_EBD           (NMC_NET+0x03)
#define NMC_NET_SET_EBD           (NMC_NET+0x04)
#define NMC_NET_INF_LPC           (NMC_NET+0x05)
#define NMC_NET_SET_LPC           (NMC_NET+0x06)
#define NMC_NET_INF_GTW           (NMC_NET+0x07)
#define NMC_NET_SET_GTW           (NMC_NET+0x08)
#define NMC_NET_INF_NPT           (NMC_NET+0x09)
#define NMC_NET_SET_NPT           (NMC_NET+0x0A)
#define NMC_NET_INF_RPT           (NMC_NET+0x0B)
#define NMC_NET_SET_RPT           (NMC_NET+0x0C)

#define NMC_TST                   0xC0U
#define NMC_TST_INF_STS           (NMC_TST+0x00)
#define NMC_TST_SET_OPT           (NMC_TST+0x01)
#define NMC_TST_SET_CFG           (NMC_TST+0x02)
#define NMC_TST_CTL_SYN           (NMC_TST+0x03)
#define NMC_TST_INF_DRV           (NMC_TST+0x04)
#define NMC_TST_SET_DRV           (NMC_TST+0x05)
#define NMC_TST_INF_CHN           (NMC_TST+0x06)
#define NMC_TST_SET_CHN           (NMC_TST+0x07)
#define NMC_TST_PLY_PHS           (NMC_TST+0x08)
#define NMC_TST_PLY_STP           (NMC_TST+0x09)
#define NMC_TST_PLY_IMG           (NMC_TST+0x0A)
#define NMC_TST_PLY_VID           (NMC_TST+0x0B)
#define NMC_TST_PLY_HDM           (NMC_TST+0x0C)
#define NMC_TST_INF_PIN           (NMC_TST+0x0D)
#define NMC_TST_SET_PIN           (NMC_TST+0x0E)

#define NMC_TST_CTL_STA           (NMC_TST+0x10)
#define NMC_TST_CTL_PHS           (NMC_TST+0x11)
#define NMC_TST_CTL_STP           (NMC_TST+0x12)
#define NMC_TST_CTL_PWR           (NMC_TST+0x13)
#define NMC_TST_CTL_RST           (NMC_TST+0x14)
#define NMC_TST_CTL_INI           (NMC_TST+0x15)
#define NMC_TST_CTL_SHW           (NMC_TST+0x16)

#define NMC_TST_CAP_CSI           (NMC_TST+0x18)
#define NMC_TST_CAP_HDM           (NMC_TST+0x19)

#define NMC_TST_CTL_VOP           (NMC_TST+0x1E)
#define NMC_TST_CTL_BST           (NMC_TST+0x1F)

//Panel Parameter
#define NMC_PNL_PAR_CLK           0x00                               /* Pixel Clock */
#define NMC_PNL_PAR_FPS           0x01                               /* Frames per Second */
#define NMC_PNL_PAR_HAP           0x02                               /* hActive Pixel */
#define NMC_PNL_PAR_VAP           0x03                               /* vActive Pixel */
#define NMC_PNL_PAR_HFP           0x04                               /* hFront Porch */
#define NMC_PNL_PAR_HSW           0x05                               /* hSync Width */
#define NMC_PNL_PAR_HBP           0x06                               /* hBack Porch */
#define NMC_PNL_PAR_VFP           0x07                               /* vFront Porch */
#define NMC_PNL_PAR_VSW           0x08                               /* vSync Width */
#define NMC_PNL_PAR_VBP           0x09                               /* vBack Porch */
#define NMC_PNL_PAR_HSA           0x0A                               /* hSync Active */
#define NMC_PNL_PAR_VSA           0x0B                               /* vSync Active */
#define NMC_PNL_PAR_DEA           0x0C                               /* Data Enable Active */
#define NMC_PNL_PAR_PCA           0x0D                               /* Pixel Clock Active */

#define NMC_PNL_PAR_RST           0x30                               /* Reset Delay */
#define NMC_PNL_PAR_ENB           0x31                               /* Enable Delay */
#define NMC_PNL_PAR_PRP           0x32                               /* Prepare Delay */
#define NMC_PNL_PAR_INI           0x33                               /* Init Delay */
#define NMC_PNL_PAR_UPR           0x34                               /* Unprepare Delay */
#define NMC_PNL_PAR_DIS           0x35                               /* Disable Delay */

#define NMC_PNL_PAR_QPF           0x40                               /* QSPI Panel PixelFormat */
#define NMC_PNL_PAR_QCO           0x41                               /* QSPI Panel ColorOrder */
#define NMC_PNL_PAR_QGB           0x42                               /* QSPI Panel GreyBright */
#define NMC_PNL_PAR_QGC           0x43                               /* QSPI Panel GreyContrast */
#define NMC_PNL_PAR_QFS           0x44                               /* QSPI Panel FrameStart */
#define NMC_PNL_PAR_QLS           0x45                               /* QSPI Panel LineStart */
#define NMC_PNL_PAR_QLH           0x46                               /* QSPI Panel LineHide */

#define NMC_PNL_PAR_BPC           0x50                               /* Bits Per Component */
#define NMC_PNL_PAR_BPP           0x51                               /* Bits Per Pixel */
#define NMC_PNL_PAR_WMM           0x52                               /* Panel Widht_mm */
#define NMC_PNL_PAR_HMM           0x53                               /* Panel Height_mm */

#define NMC_I2C_CMD_RST           0x10
#define NMC_I2C_CMD_INI           0x11
#define NMC_I2C_CMD_EXT           0x12
#define NMC_I2C_CMD_SHW           0x13
#define NMC_I2C_CMD_HID           0x14
#define NMC_I2C_CMD_BST           0x15
#define NMC_I2C_CMD_NOR           0x16
#define NMC_I2C_CMD_TST           0x17
#define NMC_I2C_CMD_USR           0x18
#define NMC_I2C_CMD_US0           0x18
#define NMC_I2C_CMD_US1           0x19
#define NMC_I2C_CMD_US2           0x1A

#define NMC_SPI_CMD_RST           0x20
#define NMC_SPI_CMD_INI           0x21
#define NMC_SPI_CMD_EXT           0x22
#define NMC_SPI_CMD_SHW           0x23
#define NMC_SPI_CMD_HID           0x24
#define NMC_SPI_CMD_BST           0x25
#define NMC_SPI_CMD_NOR           0x26
#define NMC_SPI_CMD_TST           0x27
#define NMC_SPI_CMD_USR           0x28
#define NMC_SPI_CMD_US0           0x28
#define NMC_SPI_CMD_US1           0x29
#define NMC_SPI_CMD_US2           0x2A

#define NMC_DSI_CMD_RST           0x30
#define NMC_DSI_CMD_INI           0x31
#define NMC_DSI_CMD_EXT           0x32
#define NMC_DSI_CMD_SHW           0x33
#define NMC_DSI_CMD_HID           0x34
#define NMC_DSI_CMD_BST           0x35
#define NMC_DSI_CMD_NOR           0x36
#define NMC_DSI_CMD_TST           0x37
#define NMC_DSI_CMD_USR           0x38
#define NMC_DSI_CMD_US0           0x38
#define NMC_DSI_CMD_US1           0x39
#define NMC_DSI_CMD_US2           0x3A

#define NMC_TST_SYN_ALL           0x00
#define NMC_TST_SYN_CSI           0x01
#define NMC_TST_SYN_DSC           0x02
#define NMC_TST_SYN_DSI           0x03
#define NMC_TST_SYN_GIO           0x04
#define NMC_TST_SYN_GMA           0x05
#define NMC_TST_SYN_I2C           0x06
#define NMC_TST_SYN_PHY           0x07
#define NMC_TST_SYN_PNL           0x08
#define NMC_TST_SYN_PPS           0x09
#define NMC_TST_SYN_SPI           0x0A
#define NMC_TST_SYN_TIM           0x0B

#define NMC_GMA_SET_GR0           0x00
#define NMC_GMA_SET_GG0           0x01
#define NMC_GMA_SET_GB0           0x02

#define NMC_GMA_SET_GRX           0x10
#define NMC_GMA_SET_GGX           0x11
#define NMC_GMA_SET_GBX           0x12

//DSI PHY Parameter
#define NMC_PHY_PAR_CNTL          0x00
#define NMC_PHY_PAR_VBG           0x01
#define NMC_PHY_PAR_BGRV          0x02
#define NMC_PHY_PAR_LAD           0x03
#define NMC_PHY_PAR_325M          0x04
#define NMC_PHY_PAR_LP400         0x05
#define NMC_PHY_PAR_400M          0x06
#define NMC_PHY_PAR_645M          0x07
#define NMC_PHY_PAR_CAP           0x08
#define NMC_PHY_PAR_VOUT          0x09

#define NMC_PHY_PAR_UPR           0x10
#define NMC_PHY_PAR_DNR           0x11
#define NMC_PHY_PAR_CRU           0x12
#define NMC_PHY_PAR_CRD           0x13
#define NMC_PHY_PAR_DRU0          0x14
#define NMC_PHY_PAR_DRD0          0x15
#define NMC_PHY_PAR_DRU1          0x16
#define NMC_PHY_PAR_DRD1          0x17
#define NMC_PHY_PAR_DRU2          0x18
#define NMC_PHY_PAR_DRD2          0x19
#define NMC_PHY_PAR_DRU3          0x1A
#define NMC_PHY_PAR_DRD3          0x1B

#define NMC_PHY_PAR_LPX           0x20
#define NMC_PHY_PAR_ZERO          0x21
#define NMC_PHY_PAR_PREPARE       0x22
#define NMC_PHY_PAR_TRAIL         0x23
#define NMC_PHY_PAR_POST          0x24
#define NMC_PHY_PAR_EXIT          0x25

//NMC Command Return
#define NMC_RTN_NUL               0
#define NMC_RTN_OK                1
#define NMC_RTN_ERR               2
#define NMC_RTN_BUZ               3
#define NMC_RTN_REV               4
#define NMC_RTN_DIS               5
#define NMC_RTN_NORTN             6
#define NMC_RTN_OVT               7
#define NMC_RTN_HEL               0x20
#define NMC_RTN_CLS               0x21 
#define NMC_RTN_PDN               0x22
#define NMC_RTN_HWV               0x23
#define NMC_RTN_SWV               0x24

//NMC Delay Time
#define NMC_DLY_NOR               50000                                        /* Suspend 50mS */
#define NMC_DLY_SEC               1000000                                      /* Suspend 1S */

//NMC Command Default Value
#define NMC_LEN_PID               16
#define NMC_LEN_PTM               6
#define NMC_LEN_STM               6
#define NMC_LEN_KEY               7                                            /* Password MAX Length */

//NMC Administrator Value
#define NMC_PWR_NUL               0x00
#define NMC_PWR_TER               0x01                                         /* user */
#define NMC_PWR_BIS               0x02                                         /* Distributor */
#define NMC_PWR_ADM               0x03
#define NMC_PWR_MCE               0x04

#endif
