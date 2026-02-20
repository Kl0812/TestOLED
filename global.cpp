#include "global.h"

QRegularExpression binRegex("(^([01]+)$)");
QRegularExpression digiRegex("(^([0-9]+)$)");
QRegularExpression hexRegexLE("(^([0-9a-fA-F]+)$)");
QRegularExpression hexRegexTXT(R"(^([0-9a-fA-F\s]+)$)");
QRegularExpression nonHexRegex("[^0-9a-fA-F]");
QRegularExpression preHexRegex("^0[xX]");

// 十六进制字符查找表
const char hexChars[] = "0123456789ABCDEF";

struct _SYS_OPTION SYS_Option
{
  "/cetce_1920x1080.jpg",                                            /* MainImage */
  3000,                                                              /* Interval */
  true,                                                              /* AutoFit */
  true,                                                              /* DCSMode */
};

struct _SYS_CONFIG SYS_Config
{
  "",                                                                /* "default" */
  0xC0A801FE,                                                        /* Group Address */
  0xC0A80101,                                                        /* Local PC Address */
  0xC0A80164,                                                        /* TestOELD_EBD Address */
  41710,                                                             /* TestOELD Command Port */
  41701,                                                             /* TestOELD Info Port */
};

struct _DSP_BASE DSP_Base =
{
  true,
  0,
  0,
  "panel",
  "",
  "",
  "",
  "",
  "",
  "",
};

struct _DSP_CSI DSP_CSI =
{
  0,
  0,
  4,
  0,
};

struct _DSP_DSC DSP_DSC =
{
  false,                                                             //Enabled = false,
  1024,                                                              //SliceWidth = 1024,
  768,                                                               //SliceHeight = 768,
  1,                                                                 //Major = 1,
  2,                                                                 //Minor = 2,
  "",                                                                //PPS
};

struct _DSP_DSI DSP_DSI =
{
  0,                                                                 //Status = 0,
  false,                                                             //Enabled = false,
  false,                                                             //PortSwap = false,
  false,                                                             //PHYType
  0,                                                                 //Port = 0,
  4,                                                                 //Lanes = 4,
  0,                                                                 //BufFormat = 0,
  2563,                                                              //BusMode = 2563,
  8,                                                                 //BPC
  0,                                                                 //LaneRate
  0,                                                                 //Reset = 0,
  0,                                                                 //Init = 0,
  0,                                                                 //Exit = 0,
  0,                                                                 //Show = 0,
  0,                                                                 //Hide = 0,
  0,                                                                 //BIST = 0,
  0,                                                                 //Normal = 0,
  0,                                                                 //Test = 0,
  {"","",""},                                                        //User[] = "",
};

struct _DSP_EEPROM DSP_Eeprom
{
  0x6A00,                                                            //020/030/065: 0x6A00; 037 0x3C00
  0x6B00,                                                            //020/030/065: 0x6B00; 037 0x3D00
  0x6A01,                                                            //020/030/065: 0x6A01; 037 0x3C01
  0x6B01,                                                            //020/030/065: 0x6B01; 037 0x3D01
  0x6A03,                                                            //020/030/065: 0x6A03; 037 0x3C03
  160,                                                               //DateLen = 160, 020/037:128; 030/065:160
  {"","","",""},                                                     //ChipData[] = "";
};

struct _DSP_GAMMA DSP_Gamma =
{  
  GMA_TYP_18P,
  GMA_SIZ_18P,
  0x0900,                                                    /* first address of GAMMA Register */
  1.0,
  1.0,
  1.0,
  "",
  "",
  "",
};

QList <struct _IO_GPIO> DSP_GPIO = {
  { 23, "GPIO0_C7_d", "", false},
  { 24, "GPIO0_D0_d", "", false},
  { 32, "GPIO1_A0_d", "", false},
  { 33, "GPIO1_A1_d", "", false},
  { 34, "GPIO1_A2_d", "", false},
  { 35, "GPIO1_A3_d", "", false},
  { 36, "GPIO1_A4_d", "", false},
  { 41, "GPIO1_B1_d", "", false},
  { 48, "GPIO1_C0_z", "", false},
  { 49, "GPIO1_C1_z", "", false},
  { 56, "GPIO1_D0_d", "", false},
  { 57, "GPIO1_D1_d", "", false},
  { 58, "GPIO1_D2_d", "", false},
  { 59, "GPIO1_D3_d", "", false},
  { 96, "GPIO3_A0_u", "", false},
  { 97, "GPIO3_A1_d", "", false},
  { 98, "GPIO3_A2_u", "", false},
  { 99, "GPIO3_A3_u", "", false},
  {100, "GPIO3_A4_d", "", false},
  {101, "GPIO3_A5_d", "", false},
  {103, "GPIO3_A7_u", "", false},
  {105, "GPIO3_B1_d", "", false},
  {107, "GPIO3_B3_u", "", false},
  {108, "GPIO3_B4_u", "", false},
  {109, "GPIO3_B5_u", "", false},
  {110, "GPIO3_B6_d", "", false},
  {111, "GPIO3_B7_d", "", false},
  {112, "GPIO3_C0_d", "", false},
  {113, "GPIO3_C1_d", "", false},
  {114, "GPIO3_C2_z", "", true},
  {115, "GPIO3_C3_z", "", true},
  {255, "Not Used", "", true},
};

struct _DSP_I2C DSP_I2C =
{
  0,                                                                 //Status = 0,
  0,                                                                 //Enabled = false,
  false,                                                             //TENAddr = false,
  2,                                                                 //Port = 2,
  115,                                                               //SDA = 115,
  114,                                                               //SCL = 114,
  0,                                                                 //DevAddr = 0,
  100,                                                               //Speed = 100,
  0,                                                                 //Reset = 0,
  0,                                                                 //Init = 0,
  0,                                                                 //Exit = 0,
  0,                                                                 //Show = 0,
  0,                                                                 //Hide = 0,
  0,                                                                 //BIST = 0,
  0,                                                                 //Normal = 0,
  0,                                                                 //Test = 0,
  {"","",""},                                                        //User[] = 0,
};

QList <struct _DSP_INPUT> DSP_Input;

QList <struct _DSP_OUTPUT> DSP_Output;
QByteArray DSP_OutputPin;

struct _DSP_PANEL DSP_Panel =
{
  20,                                                                //ResetDelay = 20,
  20,                                                                //EnableDelay = 20,
  20,                                                                //PrepareDelay = 20,
  20,                                                                //InitDelay = 20,
  20,                                                                //UnprepareDelay = 20,
  20,                                                                //DisableDelay = 20,
};

struct _DSI_PHY DSI_PHY =
{
  1,                                                                 //CNTL = 1,
  1,                                                                 //VBG = 1,
  1,                                                                 //BGRV = 1,
  0,                                                                 //LADDER = 0,
  3,                                                                 //R325M = 3,
  2,                                                                 //RLP400 = 2,
  2,                                                                 //R400M = 2,
  3,                                                                 //R645M = 3,
  0,                                                                 //CAP = 0,
  0,                                                                 //VOUT = 0,
  3,                                                                 //UPR = 3,
  3,                                                                 //DNR = 3,
  3,                                                                 //CRU = 3,
  3,                                                                 //CRD = 3,
  3,                                                                 //DRU0 = 3,
  3,                                                                 //DRD0 = 3,
  3,                                                                 //DRU1 = 3,
  3,                                                                 //DRD1 = 3,
  3,                                                                 //DRU2 = 3,
  3,                                                                 //DRD2 = 3,
  3,                                                                 //DRU3 = 3,
  3,                                                                 //DRD3 = 3,
  15,                                                                //LPX = 15,
  1,                                                                 //ZERO = 1,
  22,                                                                //PREPARE = 22,
  37,                                                                //TRAIL = 37,
  1,                                                                 //POST = 1,
  2,                                                                 //EXIT = 2,
};

struct _DSP_PLAY DSP_Play =
{
  0,
  false,
  0,
  "",
  "",
};

struct _DSP_QSPI DSP_QSPI =
{
  0,                                                                 //Status = 0,
  false,                                                             //Enabled = false, REV
  58,                                                                //SCLK = 58,
  59,                                                                //CS = 59,
  {QSPI_PIO_DIO0,QSPI_PIO_DIO1,QSPI_PIO_DIO2,QSPI_PIO_DIO3},         //DIO
  QSPI_FORMAT_RGB888,                                                //PixelFormat,
  QSPI_ORDER_RGB,                                                    //ColorOrder,
  128,                                                               //GreyBright,
  128,                                                               //GreyContrast,
  8,                                                                 //Width = 8, REV
  false,                                                             //LSB = false, REV
  0,                                                                 //Endian = 0, REV
  0,                                                                 //Mode = 0, 0 or 3
  0x112C,                                                            //FrameStart Command
  0x112E,                                                            //LineStart Command
  0x1100,                                                            //LineHide Command
  0,                                                                 //Reset = 0, REV
  0,                                                                 //Init = 0, REV
  0,                                                                 //Exit = 0, REV
  0,                                                                 //Show = 0, REV
  0,                                                                 //Hide = 0, REV
  0,                                                                 //BIST = 0, REV
  0,                                                                 //Normal = 0, REV
  0,                                                                 //Test = 0, REV
  {"","",""},                                                        //User[] = 0, REV
};

struct _DSP_SPI DSP_SPI =
{
  0,                                                                 //Status = 0,
  false,                                                             //Enabled = false,
  0,                                                                 //Port = 0,
  57,                                                                //MOSI = 57,
  56,                                                                //MISO = 56,
  58,                                                                //SCLK = 58,
  59,                                                                //CS = 59,
  {SPI_PT3_DIO0,SPI_PT3_DIO1,SPI_PT3_DIO2,SPI_PT3_DIO3},             //DIO
  9,                                                                 //Width = 9,
  false,                                                             //LSB = false,
  0,                                                                 //Endian = 0,
  0,                                                                 //Protocol = 0,
  1000,                                                              //Speed = 1000,
  0,                                                                 //Delay = 0,
  0,                                                                 //Mode = 0,
  0,                                                                 //Reset = 0,
  0,                                                                 //Init = 0,
  0,                                                                 //Exit = 0,
  0,                                                                 //Show = 0,
  0,                                                                 //Hide = 0,
  0,                                                                 //BIST = 0,
  0,                                                                 //Normal = 0,
  0,                                                                 //Test = 0,
  {"","",""},                                                        //User[] = 0,
};

struct _DSP_TIME DSP_Time =
{
  1024,                                                              //HAP = 1024,
  768,                                                               //VAP = 768,
  1,                                                                 //HFP = 1,
  1,                                                                 //HBP = 1,
  1,                                                                 //HSW = 1,
  1,                                                                 //VFP = 1,
  1,                                                                 //VBP = 1,
  1,                                                                 //VSW = 1,
  0,                                                                 //PCLK = 0,
  60,                                                                //FPS = 60,
  0,                                                                 //HSA = 0,
  0,                                                                 //VSA = 0,
  0,                                                                 //DEA = 0,
  0,                                                                 //PCA = 0,
};

bool SYS_onTime = false;
bool SYS_SyncRTC = false;
QByteArray SYS_RcvBuf;
QMutex SYS_Mutex;
QString SYS_AppPath;

QMessageBox *SYS_informationBox;
QMessageBox *SYS_questionBox;
QMessageBox *SYS_warningBox;

bool SYS_OptionSaved;

//====CFG====
QJsonObject SYS_JsonPanel;

//====FRM====
QWaitCondition FRM_DatReady;
QMutex FRM_RunMutex;
bool FRM_isRun = false;
bool FRM_isSleep = false;

//====INF====
bool INF_isShow;

//====NET====
bool SYS_isConnect;
QHostAddress SYS_GTWAddr;                                            /* Group PC Address */
QHostAddress SYS_LPCAddr;                                            /* Local PC Address */
QHostAddress SYS_EBDAddr;                                            /* TestEBD Address */

//====RMD====
bool RMD_NetOK;
quint32 DAT_Status;
quint32 DAT_Output;
quint32 DAT_Input;
QByteArray DAT_InfGet;
