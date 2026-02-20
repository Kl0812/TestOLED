#ifndef MCE_CFG_H
#define MCE_CFG_H

#include <QtGlobal>
#include <QDebug>
#include <QApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>

#include "macro.h"
#include "global.h"

#define CFG_SavePanel() CFG_SaveDSP_Config(SYS_AppPath+"/sys/panel.ini")
#define CFG_ReadPanel() CFG_ReadDSP_Config(SYS_AppPath+"/sys/panel.ini")

void CFG_SaveSYS_Option();                                           //EBD Option
void CFG_SaveSYS_Config();                                           //Local Config
void CFG_SaveDSP_Config(const QString &filePath);                    //Panel Set
void CFG_SaveDSP_CSI();
void CFG_SaveDSP_DSC();
void CFG_SaveDSP_DSI();
void CFG_SaveDSP_Eeprom();
void CFG_SaveDSP_Gamma();
void CFG_SaveDSP_GPIO();
void CFG_SaveDSP_I2C();
void CFG_SaveDSP_Input();
void CFG_SaveDSP_Output();
void CFG_SaveDSP_Panel();
void CFG_SaveDSI_PHY();
void CFG_SaveDSP_QSPI();
void CFG_SaveDSP_SPI();
void CFG_SaveDSP_Time();

void CFG_ReadSYS_Option();                                           //EBD Option
bool CFG_ReadSYS_Config();                                           //Local Config
void CFG_ReadDSP_Config(const QString &filePath);                    //Panel Set
void CFG_ReadDSP_CSI();
void CFG_ReadDSP_DSC();
void CFG_ReadDSP_DSI();
void CFG_ReadDSP_Eeprom();
void CFG_ReadDSP_Gamma();
void CFG_ReadDSP_GPIO();
void CFG_ReadDSP_I2C();
void CFG_ReadDSP_Input();
void CFG_ReadDSP_Output();
void CFG_ReadDSP_Panel();
void CFG_ReadDSI_PHY();
void CFG_ReadDSP_QSPI();
void CFG_ReadDSP_SPI();
void CFG_ReadDSP_Time();

#endif //CFG_H
