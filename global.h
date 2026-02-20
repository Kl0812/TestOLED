#ifndef GLOBAL_H
#define GLOBAL_H

#include <QtGlobal>
#include <QHostAddress>
#include <QDateTime>
#include <QWaitCondition>
#include <QMutex>
#include <QReadWriteLock>
#include <QMessageBox>
#include <QRegularExpression>
#include <QJsonObject>
#include <QList>

#include "dsp.h"

/* 像素格式定义 */
enum qspi_pixel_format
{
  QSPI_FORMAT_RGB888 = 0,
  QSPI_FORMAT_Y8,
  QSPI_FORMAT_Y4,
  QSPI_FORMAT_RGB565,
  QSPI_FORMAT_MAX
};

/* 颜色顺序定义 */
enum qspi_color_order
{
  QSPI_ORDER_RGB = 0,
  QSPI_ORDER_BGR,
  QSPI_ORDER_GRB
};

struct _SYS_OPTION
{
  QString MainImage;                                                 /* Background Image for EBD */
  quint32 Interval;                                                  /* PlayImage Interval */
  bool AutoFit;                                                      /* AutoFit lblTest */
  bool DCSMode;                                                      /* MIPI Command Mode: DCS/Generic */
};

struct _SYS_CONFIG
{
  QString PanelName;
  quint32 GTWAddr;                                                   /* Gate Way Address */
  quint32 LPCAddr;                                                   /* Local PC Address */
  quint32 EBDAddr;                                                   /* TestOELD_EBD Address */
  quint16 CMDPort;                                                   /* TestOELD Command Port */
  quint16 INFPort;                                                   /* TestOELD Info Port */
};

struct _DSP_BASE
{
  bool AutoConfig;
  uchar ConfigPort;
  uchar VideoPort;
  QString PanelName;
  QString PanelDriver;
  QString I2CDriver;
  QString SPIDriver;
  QString DSIDriver;
  QString QSPIDriver;
  QString GPIODriver;
};

struct _DSP_CSI
{
  quint32 Status;
  uchar Port;
  uchar Lanes;
  uint32_t BusFormat;
};

struct _DSP_DSC
{
  bool  Enabled;
  quint32 SliceWidth;
  quint32 SliceHeight;
  uchar Major;
  uchar Minor;
  QString PPS;
};

struct _DSP_DSI
{
  quint32 Status;
  bool  Enabled;
  bool PortSwap;
  bool PHYType;
  uchar Port;
  uchar Lanes;
  uchar BusFormat;
  quint32 BusMode;
  uchar BPC;
  quint32 LaneRate;
  QString Reset;
  QString Init;
  QString Exit;
  QString Show;
  QString Hide;
  QString BIST;
  QString Normal;
  QString Test;
  QString User[3];
};

struct _DSP_EEPROM
{
  quint16 Control;                                                   /* Register address to control EEPROM */
  quint16 Status;                                                    /* Register address to read EEPROM satatus */
  quint16 Addr;                                                      /* Register address to set Access Address */
  quint16 Read;                                                      /* Register address to read data */
  quint16 Write;                                                     /* Register address to write data */
  quint16 DataLen;
  QString ChipData[4];
};

struct _DSP_GAMMA
{
  quint8 Type;
  quint16 Len;
  quint16 Addr;
  double Rexp;
  double Gexp;
  double Bexp;
  QString RegR;
  QString RegG;
  QString RegB;
};

struct _IO_GPIO
{
  quint16 PinID;
  QString PinName;
  QString UserName;
  bool Used;
};

struct _DSP_I2C
{
  quint32 Status;
  bool  Enabled;
  bool  TENAddr;
  uchar Port;
  uchar SDA;
  uchar SCL;
  quint16 DevAddr;
  quint16 Speed;
  QString Reset;
  QString Init;
  QString Exit;
  QString Show;
  QString Hide;  
  QString BIST;
  QString Normal;
  QString Test;
  QString User[3];
};

struct _DSP_INPUT
{
  quint16 PinID;
  uchar Level;
};

struct _DSP_OUTPUT
{
  quint16 PinID;
  quint16 Delay;
  uchar  Level;
};

struct _DSP_PANEL
{
  quint16 ResetDelay;
  quint16 EnableDelay;
  quint16 PrepareDelay;
  quint16 InitDelay;
  quint16 UnprepareDelay;
  quint16 DisableDelay;
};

struct _DSI_PHY
{
  quint8 CNTL;                                                       /* res_cntl */
  quint8 VBG;                                                        /* vbg_sel */
  quint8 BGRV;                                                       /* bgr_vref_sel */
  quint8 LADDER;                                                     /* ladder_sel */
  quint8 R325M;                                                      /* reg_325m */
  quint8 RLP400;                                                     /* reg_lp400m */
  quint8 R400M;                                                      /* reg_400m */
  quint8 R645M;                                                      /* reg_645m */
  quint8 CAP;                                                        /* cap_peaking */
  quint8 VOUT;                                                       /* output_voltage */
  quint8 UPR;                                                        /* res_up */
  quint8 DNR;                                                        /* res_dn */
  quint8 CRU;                                                        /* res_cru */
  quint8 CRD;                                                        /* res_crd */
  quint8 DRU0;                                                       /* res_dru0 */
  quint8 DRD0;                                                       /* res_drd0 */
  quint8 DRU1;                                                       /* res_dru1 */
  quint8 DRD1;                                                       /* res_drd1 */
  quint8 DRU2;                                                       /* res_dru2 */
  quint8 DRD2;                                                       /* res_drd2 */
  quint8 DRU3;                                                       /* res_dru3 */
  quint8 DRD3;                                                       /* res_drd3 */
  quint8 LPX;                                                        /* lpx */
  quint8 ZERO;                                                       /* hs_zero_or_prebegin_3 */
  quint8 PREPARE;                                                    /* hs_prepare_or_prepare_3 */
  quint8 TRAIL;                                                      /* hs_trail_or_post_3 */
  quint8 POST;                                                       /* hs_post */
  quint8 EXIT;                                                       /* hs_exit */
};

struct _DSP_PLAY
{
  quint32 Status;
  bool Loop;
  quint16 Mode;
  QString ImageName;
  QString VideoName;
};

struct _DSP_QSPI
{
  quint32 Status;
  bool  Enabled;
  uchar SCLK;
  uchar CS;
  uchar DIO[4];
  uchar PixelFormat;
  uchar ColorOrder;
  uchar GreyBright;
  uchar GreyContrast;
  uchar Width;
  bool LSB;
  bool Endian;
  uchar Mode;
  quint16 FrameStart;
  quint16 LineStart;
  quint16 LineHide;
  QString Reset;
  QString Init;
  QString Exit;
  QString Show;
  QString Hide;
  QString BIST;
  QString Normal;
  QString Test;
  QString User[3];
};

struct _DSP_SPI
{
  quint32 Status;
  bool  Enabled;
  uchar Port;
  uchar MOSI;
  uchar MISO;
  uchar SCLK;
  uchar CS;
  uchar DIO[4];
  uchar Width;
  bool LSB;
  bool Endian;
  uchar Protocol;
  quint16 Speed;
  quint16 Delay;
  uchar Mode;
  QString Reset;
  QString Init;
  QString Exit;
  QString Show;
  QString Hide;
  QString BIST;
  QString Normal;
  QString Test;
  QString User[3];
};

struct _DSP_TIME
{
  quint16 HAP;
  quint16 VAP;
  quint16 HFP;
  quint16 HBP;
  quint16 HSW;
  quint16 VFP;
  quint16 VBP;
  quint16 VSW;
  quint32 PCLK;
  quint8 FPS;
  bool HSA;
  bool VSA;
  bool DEA;
  bool PCA;
};

//====SYS====
extern bool SYS_onTime;
extern bool SYS_SyncRTC;
//extern QMutex SYS_Mutex;
extern QString SYS_AppPath;

extern QRegularExpression digiRegex;
extern QRegularExpression hexRegexLE;
extern QRegularExpression hexRegexTXT;
extern QRegularExpression nonHexRegex;
extern QRegularExpression preHexRegex;
extern const char hexChars[];

extern QMessageBox *SYS_informationBox;
extern QMessageBox *SYS_questionBox;
extern QMessageBox *SYS_warningBox;

extern struct _SYS_CONFIG SYS_Config;
extern QJsonObject SYS_JsonPanel;
extern struct _SYS_OPTION SYS_Option;
extern bool SYS_OptionSaved;

//====DSP====
extern struct _DSP_BASE DSP_Base;
extern struct _DSP_CSI DSP_CSI;
extern struct _DSP_DSC DSP_DSC;
extern struct _DSP_DSI DSP_DSI;
extern struct _DSP_EEPROM DSP_Eeprom;
extern struct _DSP_GAMMA DSP_Gamma;
extern QList <struct _IO_GPIO> DSP_GPIO;
extern struct _DSP_I2C DSP_I2C;
extern QList <struct _DSP_INPUT> DSP_Input;
extern QList <struct _DSP_OUTPUT> DSP_Output;
extern QByteArray DSP_OutputPin;
extern struct _DSP_PANEL DSP_Panel;
extern struct _DSI_PHY DSI_PHY;
extern struct _DSP_PLAY DSP_Play;
extern struct _DSP_QSPI DSP_QSPI;
extern struct _DSP_SPI DSP_SPI;
extern struct _DSP_TIME DSP_Time;

//====NET====
extern bool SYS_isConnect;
extern QByteArray SYS_RcvBuf;
extern QHostAddress SYS_GTWAddr;                                               /* Group PC Address */
extern QHostAddress SYS_LPCAddr;                                               /* Local PC Address */
extern QHostAddress SYS_EBDAddr;                                               /* TestEBD Address */

//====RMD====
extern bool RMD_NetOK;
extern quint32 DAT_Status;
extern quint32 DAT_Output;
extern quint32 DAT_Input;
extern QByteArray DAT_InfGet;

#endif // GLOBAL_H
