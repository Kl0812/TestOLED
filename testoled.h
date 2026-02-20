#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGlobal>
#include <QDebug>
#include <QObject>
#include <QApplication>
#include <QCoreApplication>
#include <QMainWindow>
#include <QStyleFactory>
#include <QStyle>
#include <QCloseEvent>
#include <QThread>
#include <exception>
#include <QTimer>
#include <QTextStream>
#include <QVariant>
#include <QByteArray>
#include <QDateTime>
#include <QList>
#include <QKeyEvent>
#include <QMessageBox>
#include <QStatusBar>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QScreen>
#include <QScrollBar>
#include <QtNetwork>
#include <QHostAddress>
#include <QTcpSocket>
#include <QUdpSocket>

#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRegularExpressionValidator>
#include <QModelIndex>

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QPen>

extern "C"{
#include "crc.h"
}

#include "macro.h"
#include "nmc.h"
#include "global.h"
#include "dsp.h"
#include "about.h"
#include "gamma.h"
#include "rmd_datthread.h"
#include "edit.h"
#include "gpio.h"
#include "create.h"
#include "cfg.h"
#include "inf.h"
#include "option.h"
#include "panelbase.h"
#include "panelcmd.h"
#include "setupebd.h"
#include "usercmd.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void closeEvent( QCloseEvent * event );
    bool eventFilter(QObject *obj, QEvent *e);

public slots:

private slots:
    void tmrWait_Tick();
    void tmrConnect_Tick();
    void tmrRMD_Tick();
    void tmrCMD_Tick();
    void tmrRST_Tick();

    void on_TCPConnected();                                     // When connection success
    void on_TCPDisconnected();                                  // When connection fail
    void on_TCPError(QAbstractSocket::SocketError error);       // Handle error

    void on_DSPRunning(const quint32 type);
    void on_DSPConnected(const quint32 type);
    void on_DSPQuited(const quint32 type);

    void on_RMDDatReady();
    void on_RMDInfReady(const uchar info, const qint32 arg);
    void on_RMDGetReady(const uchar info);

    void on_tabMain_currentChanged(int index);

    void on_actionNew_triggered();                               // Add new panel
    void on_actionOpen_triggered();                              // Choose existed panel
    void on_actionImport_triggered();                              // Import existed panel
    void on_actionSave_triggered();
    void on_actionSaveAs_triggered();
    void on_actionExit_triggered();                              // Exit application
    void on_actionPanel_triggered();
    void on_actionPanelCMD_triggered();
    void on_actionUserCMD_triggered();
    void on_actionSetupEBD_triggered();
    void on_actionOption_triggered();
    void on_actionAbout_triggered();

    void on_btnConnect_clicked();
    void on_btnConfig_clicked();
    void on_btnPower_clicked();
    void on_btnInit_clicked();
    void on_btnReset_clicked();
    void on_btnAutoTest_clicked();
    void on_btnShow_clicked();
    void on_btnBIST_clicked();

    void on_rbtnPicture_clicked();
    void on_rbtnVideo_clicked();
    void on_rbtnHDMI_clicked();
    void on_btnPlayPicture_clicked();
    void on_btnPlayVideo_clicked();
    void on_btnPlay_clicked();
    void on_btnStopPlay_clicked();

    void on_vsbCapture_valueChanged(int value);
    void on_btnCapImage_clicked();
    void on_btnCapHEX8_clicked();
    void on_btnCapHEX16_clicked();
    void on_btnCapHEX24_clicked();
    void on_btnCapHEX32_clicked();
    void on_btnCapture_clicked();
    void on_btnClearCapture_clicked();

    void on_btnSaveLog_clicked();
    void on_btnClearLog_clicked();
    void on_txtLog_textChanged();

    void on_btnImportConfig_clicked();
    void on_btnSaveConfig_clicked();
    void on_btnSaveAs_clicked();
    void on_btnClearConfig_clicked();

    void on_btnGetResetDelay_clicked();
    void on_btnSetResetDelay_clicked();
    void on_btnGetEnableDelay_clicked();
    void on_btnSetEnableDelay_clicked();
    void on_btnGetPrepareDelay_clicked();
    void on_btnSetPrepareDelay_clicked();
    void on_btnGetInitDelay_clicked();
    void on_btnSetInitDelay_clicked();
    void on_btnGetUnprepareDelay_clicked();
    void on_btnSetUnprepareDelay_clicked();
    void on_btnGetDisableDelay_clicked();
    void on_btnSetDisableDelay_clicked();

    void on_btnGetFPS_clicked();
    void on_btnSetFPS_clicked();
    void on_btnGetPixelClock_clicked();
    void on_btnSetPixelClock_clicked();
    void on_btnGetHActive_clicked();
    void on_btnSetHActive_clicked();
    void on_btnGetVActive_clicked();
    void on_btnSetVActive_clicked();
    void on_btnGetHFPorch_clicked();
    void on_btnSetHFPorch_clicked();
    void on_btnGetHsyncLen_clicked();
    void on_btnSetHsyncLen_clicked();
    void on_btnGetHBPorch_clicked();
    void on_btnSetHBPorch_clicked();
    void on_btnGetVFPorch_clicked();
    void on_btnSetVFPorch_clicked();
    void on_btnGetVsyncLen_clicked();
    void on_btnSetVsyncLen_clicked();
    void on_btnGetVBPorch_clicked();
    void on_btnSetVBPorch_clicked();
    void on_btnGetHSActive_clicked();
    void on_btnSetHSActive_clicked();
    void on_btnGetVSActive_clicked();
    void on_btnSetVSActive_clicked();
    void on_btnGetDEActive_clicked();
    void on_btnSetDEActive_clicked();
    void on_btnGetPCActive_clicked();
    void on_btnSetPCActive_clicked();

    void on_cmbVideoPort_currentIndexChanged(int index);
    void on_cmbPixelFormat_currentIndexChanged(int index);

    void on_btnGetPixelFormat_clicked();
    void on_btnSetPixelFormat_clicked();
    void on_btnGetColorOrder_clicked();
    void on_btnSetColorOrder_clicked();
    void on_btnGetGreyBright_clicked();
    void on_btnSetGreyBright_clicked();
    void on_btnGetGreyContrast_clicked();
    void on_btnSetGreyContrast_clicked();

//TabIO========================================================================
    void on_tblwOutput_itemSelectionChanged();
    void on_tblwInput_itemSelectionChanged();
    void on_tblwOutput_cellChanged(int row, int column);
    void on_tblwInput_cellChanged(int row, int column);

    void on_btnInput_Add_clicked();
    void on_btnInput_Remove_clicked();
    void on_btnInput_Up_clicked();
    void on_btnInput_Down_clicked();
    void on_btnInput_Read_clicked();
    void on_btnOutput_Add_clicked();
    void on_btnOutput_Remove_clicked();
    void on_btnOutput_Up_clicked();
    void on_btnOutput_Down_clicked();
    void on_btnOutput_High_clicked();
    void on_btnOutput_Low_clicked();

    void on_btnMIPI_GetCNTL_clicked();
    void on_btnMIPI_SetCNTL_clicked();
    void on_btnMIPI_GetVBG_clicked();
    void on_btnMIPI_SetVBG_clicked();
    void on_btnMIPI_GetBGRV_clicked();
    void on_btnMIPI_SetBGRV_clicked();
    void on_btnMIPI_GetLADDER_clicked();
    void on_btnMIPI_SetLADDER_clicked();
    void on_btnMIPI_Get325M_clicked();
    void on_btnMIPI_Set325M_clicked();
    void on_btnMIPI_GetLP400_clicked();
    void on_btnMIPI_SetLP400_clicked();
    void on_btnMIPI_Get400M_clicked();
    void on_btnMIPI_Set400M_clicked();
    void on_btnMIPI_Get645M_clicked();
    void on_btnMIPI_Set645M_clicked();
    void on_btnMIPI_GetMUX_clicked();
    void on_btnMIPI_SetMUX_clicked();
    void on_btnMIPI_GetCRU_clicked();
    void on_btnMIPI_SetCRU_clicked();
    void on_btnMIPI_GetCRD_clicked();
    void on_btnMIPI_SetCRD_clicked();
    void on_btnMIPI_GetDRU0_clicked();
    void on_btnMIPI_SetDRU0_clicked();
    void on_btnMIPI_GetDRD0_clicked();
    void on_btnMIPI_SetDRD0_clicked();
    void on_btnMIPI_GetDRU1_clicked();
    void on_btnMIPI_SetDRU1_clicked();
    void on_btnMIPI_GetDRD1_clicked();
    void on_btnMIPI_SetDRD1_clicked();
    void on_btnMIPI_GetDRU2_clicked();
    void on_btnMIPI_SetDRU2_clicked();
    void on_btnMIPI_GetDRD2_clicked();
    void on_btnMIPI_SetDRD2_clicked();
    void on_btnMIPI_GetDRU3_clicked();
    void on_btnMIPI_SetDRU3_clicked();
    void on_btnMIPI_GetDRD3_clicked();
    void on_btnMIPI_SetDRD3_clicked();
    void on_btnMIPI_GetLPX_clicked();
    void on_btnMIPI_SetLPX_clicked();
    void on_btnMIPI_GetZERO_clicked();
    void on_btnMIPI_SetZERO_clicked();
    void on_btnMIPI_GetPREPARE_clicked();
    void on_btnMIPI_SetPREPARE_clicked();
    void on_btnMIPI_GetHSEXIT_clicked();
    void on_btnMIPI_SetHSEXIT_clicked();
    void on_btnMIPI_GetTRAIL_clicked();
    void on_btnMIPI_SetTRAIL_clicked();
    void on_btnMIPI_GetPOST_clicked();
    void on_btnMIPI_SetPOST_clicked();

//TabI2C_SPI===================================================================
    void I2C_SetPort(int index);
    void on_cmbI2C_User_currentIndexChanged(int index);
    void on_txtI2C_Reset_textChanged();
    void on_txtI2C_Test_textChanged();
    void on_txtI2C_Init_textChanged();
    void on_txtI2C_Exit_textChanged();
    void on_txtI2C_RegAddress_textChanged(const QString &arg1);
    void on_txtI2C_ReadLen_textChanged(const QString &arg1);
    void on_txtI2C_Write_textChanged(const QString &arg1);

    void on_ckbI2C_Enable_stateChanged(int arg1);
    void on_cmbI2C_Port_currentIndexChanged(int index);
    void on_btnI2C_Setup_clicked();
    void on_btnI2C_Reset_clicked();
    void on_btnI2C_Test_clicked();
    void on_btnI2C_User_clicked();
    void on_btnI2C_InitEdit_clicked();
    void on_btnI2C_Init_clicked();
    void on_btnI2C_ExitEdit_clicked();
    void on_btnI2C_Exit_clicked();
    void on_btnI2C_Read_clicked();
    void on_btnI2C_Write_clicked();

    void SPI_SetPort(int index);
    void on_cmbSPI_User_currentIndexChanged(int index);
    void on_txtSPI_Reset_textChanged();
    void on_txtSPI_Test_textChanged();
    void on_txtSPI_Init_textChanged();
    void on_txtSPI_Exit_textChanged();
    void on_txtSPI_RegAddress_textChanged(const QString &arg1);
    void on_txtSPI_ReadLen_textChanged(const QString &arg1);
    void on_txtSPI_Write_textChanged(const QString &arg1);

    void on_ckbSPI_Enable_stateChanged(int arg1);
    void on_cmbSPI_Port_currentIndexChanged(int index);
    void on_cmbSPI_Speed_currentIndexChanged(const QString &arg1);
    void on_cmbSPI_Width_currentIndexChanged(const QString &arg1);
    void on_ckbMIPI_Enable_stateChanged(int arg1);
    void on_ckbMIPI_UseDSC_stateChanged(int arg1);
    void on_cmbMIPI_Port_currentIndexChanged(int index);
    void on_btnSPI_Setup_clicked();
    void on_btnSPI_Reset_clicked();
    void on_btnSPI_Test_clicked();
    void on_btnSPI_User_clicked();
    void on_btnSPI_InitEdit_clicked();
    void on_btnSPI_Init_clicked();
    void on_btnSPI_ExitEdit_clicked();
    void on_btnSPI_Exit_clicked();
    void on_btnSPI_Read_clicked();
    void on_btnSPI_Write_clicked();

//TabMIPI======================================================================
    void on_cmbMIPI_User_currentIndexChanged(int index);
    void on_txtMIPI_Reset_textChanged();
    void on_txtMIPI_Test_textChanged();
    void on_txtMIPI_Init_textChanged();
    void on_txtMIPI_Exit_textChanged();
    void on_txtMIPI_RegAddress_textChanged(const QString &arg1);
    void on_txtMIPI_ReadLen_textChanged(const QString &arg1);
    void on_txtMIPI_Write_textChanged(const QString &arg1);
    void on_txtDSC_PPS_textChanged();

    void on_btnMIPI_Setup_clicked();
    void on_btnMIPI_Reset_clicked();
    void on_btnMIPI_Test_clicked();
    void on_btnMIPI_User_clicked();
    void on_btnMIPI_InitEdit_clicked();
    void on_btnMIPI_Init_clicked();
    void on_btnMIPI_ExitEdit_clicked();
    void on_btnMIPI_Exit_clicked();
    void on_btnMIPI_Read_clicked();
    void on_btnMIPI_Write_clicked();

    void on_btnMIPI_SetPPS_clicked();
    void on_btnMIPI_ImportPPS_clicked();
    void on_btnMIPI_ExportPPS_clicked();

//TabPPS=======================================================================
    void on_tblwPPS_cellChanged(int row, int column);
    void on_tblwPPSBit_cellChanged(int row, int column);

//TabGAMMA=====================================================================
    void on_btn18SetR0_clicked();
    void on_btn18SetG0_clicked();
    void on_btn18SetB0_clicked();
    void on_btn25OSetR0_clicked();
    void on_btn25OSetG0_clicked();
    void on_btn25OSetB0_clicked();
    void on_btn25NSetR0_clicked();
    void on_btn25NSetG0_clicked();
    void on_btn25NSetB0_clicked();
    void on_btnSetRx_clicked();
    void on_btnSetGx_clicked();
    void on_btnSetBx_clicked();
    void on_btnGammaSetAll_clicked();
    void on_btnGammaLtoR_clicked();
    void on_btnGammaRtoL_clicked();
    void on_btnGammaRead_clicked();
    void on_btnGammaWrite_clicked();
    void on_btnGammaImport_clicked();
    void on_btnGammaExport_clicked();

//TabEEPROM====================================================================
    void ERM_ClearBackground();
    void on_btnChipReadREG_clicked();
    void on_btnChipWriteREG_clicked();
    void on_btnChipReadERM_clicked();
    void on_btnChipWriteERM_clicked();
    void on_btnChipImport_clicked();
    void on_btnChipExport_clicked();

//Debug========================================================================
    void on_btnDebug_toLP_clicked();
    void on_btnDebug_toHS_clicked();
    void on_btnDebug_CRTCOff_clicked();
    void on_btnDebug_CRTCOn_clicked();

    void on_btnDebug_Mode_0_clicked();
    void on_btnDebug_Mode_1_clicked();
    void on_btnDebug_Mode_2_clicked();    

    void on_btnGetFrameStart_clicked();

    void on_btnSetFrameStart_clicked();

    void on_btnGetLineStart_clicked();

    void on_btnSetLineStart_clicked();

    void on_btnGetLineHide_clicked();

    void on_btnSetLineHide_clicked();

private:
  Ui::MainWindow *ui;

  QLabel *lblWelcome;
  QLabel *lblInfo;
  QLabel *lblConnect;

  QTimer *tmrWait;
  QTimer *tmrConnect;
  QTimer *tmrRMD;
  QTimer *tmrCMD;
  QTimer *tmrRST;

  bool isOvtCMD;
  bool isOvtTCP;
  bool isInited;

  bool is_tblwOutput_Move;
  bool is_tblwInput_Move;

  bool is_txtPPS_Init;
  bool is_tblwPPS_Init;
  bool is_tblwPPSBit_Init;
  bool is_txtPPS_Edit;
  bool is_tblwPPS_Edit;
  bool is_tblwPPSBit_Edit;

  QString SYS_hexTable[256];

  QVariant Color_GY;                                                         //Grey
  QVariant Color_GN;                                                         //Green
  QVariant Color_RD;                                                         //Red
  QVariant Color_YL;                                                         //Yellow

  uchar OVT_RMDTick;
  quint32 DSP_sstRunning;
  quint32 DSP_sstConnected;

  QRegularExpressionValidator *validatorDigi;
  QRegularExpressionValidator *validatorLE;
  QRegularExpressionValidator *validatorTXT;

  QTcpSocket *SYS_Socket;
  class RMD_DatThread *RMD_Thread;

  QPixmap DSP_pixGreenLed;
  QPixmap DSP_pixGreyLed;
  QPixmap DSP_pixRedLed;
  QPixmap DSP_pixYellowLed;
  QPixmap DSP_pixBlueLed;

  int CAP_BitsMode;
  QByteArray CAP_Data;
  int CAP_totalLines;
  int CAP_bytesPerLine;
  int CAP_visibleLines;
  int CAP_firstLine;

  void initHexTable();
  QString getLocalIP();
  quint32 DSP_CalcuClock();
  void LOG_Append(const QString &message);
//  void SYS_Enable();
//  void SYS_Disable();
  qint32 TCP_WaitOK();
  qint32 TCP_WaitU8(quint8 &Dat);
  qint32 TCP_WaitU16(quint16 &Dat);
  qint32 TCP_WaitU32(quint32 &Dat);
  qint32 TCP_WaitData(QByteArray &Dat, quint16 count);
  void CHP_CalcuGamma(quint32 rgb);

  void txtPPStotblwPPSBit();
  void tblwPPSBittotxtPPS();
  void tblwPPStotblwPPSBit(int row);
  void tblwPPSBittotblwPPS(int row);

  void CFG_GetDSP_Config();
  void CFG_GetDSP_Base();
  void CFG_GetDSP_CSI();
  void CFG_GetDSP_ChipData();
  void CFG_GetDSP_DSC();
  void CFG_GetDSP_DSI();
  void CFG_GetDSP_Gamma();
  void CFG_GetDSP_I2C();
  void CFG_GetDSP_Input();
  void CFG_GetDSP_Output();
  void CFG_GetDSP_Panel();
  void CFG_GetDSP_PHY();
  void CFG_GetDSP_Play();
  void CFG_GetDSP_QSPI();
  void CFG_GetDSP_SPI();
  void CFG_GetDSP_Time();

  void CFG_SetDSP_Config();
  void CFG_SetDSP_Base();
  void CFG_SetDSP_CSI();
  void CFG_SetDSP_ChipData();
  void CFG_SetDSP_DSC();
  void CFG_SetDSP_DSI();
  void CFG_SetDSP_Gamma();
  void CFG_SetDSP_I2C();
  void CFG_SetDSP_Input();
  void CFG_SetDSP_Output();
  void CFG_SetDSP_Panel();
  void CFG_SetDSP_PHY();
  void CFG_SetDSP_Play();
  void CFG_SetDSP_QSPI();
  void CFG_SetDSP_SPI();
  void CFG_SetDSP_Time();

  // Capture
  bool CAP_loadCapture();
  void CAP_updateDisplay();
  void CAP_updateVisibleContent();
  QString CAP_formatLine(int lineNumber);
  QString CAP_formatHex8(const uchar *data, int size);
  QString CAP_formatHex16(const uchar *data, int size);
  QString CAP_formatHex24(const uchar *data, int size);
  QString CAP_formatHex32(const uchar *data, int size);

signals:
  void DSP_sigControl(const quint32 ctl);
  void RMD_sigControl(const quint32 ctl);
};
#endif // MAINWINDOW_H
