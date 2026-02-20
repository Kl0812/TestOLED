#include "cfg.h"

int CFG_OpenDSP_Config(const QString &PanelName)
{
  QFile file(PanelName);
  if (!file.open(QIODevice::ReadWrite | QIODevice::Text)) {
    qDebug()<< QStringLiteral("无法读取") << PanelName;
    return -1;
  }
  QByteArray data = file.readAll();
  file.close();

  QJsonParseError parseError;
  QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
  if (parseError.error != QJsonParseError::NoError) {
    qDebug()<<QStringLiteral("JSON 解析失败：")<<parseError.errorString();
    return -1;
  }

  if (!doc.isObject()) {
    qDebug()<<QStringLiteral("JSON 文件格式不正确（根不是对象）。");
    return -1;
  }
  SYS_JsonPanel = doc.object();
  return 0;
}

//void CFG_SaveConfig(QFile &file)
//{
//  QJsonDocument doc(SYS_JsonPanel);
//  file.write(doc.toJson(QJsonDocument::Indented));
//  file.close();
//}

void CFG_SaveSYS_Option()
{
  QJsonObject objRoot;
  QJsonObject objSYS_Option;

  objSYS_Option["MainImage"] = SYS_Option.MainImage;
  objSYS_Option["Interval"] = (int)SYS_Option.Interval;
  objSYS_Option["AutoFit"] = SYS_Option.AutoFit;
  objSYS_Option["DCSMode"] = SYS_Option.DCSMode;
  objRoot["SYS_Option"] = objSYS_Option;

  QJsonDocument doc(objRoot);
  QFile file(SYS_AppPath+"/sys/option.ini");
  if (file.open(QIODevice::WriteOnly)){
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
  }else
    qWarning() << "Could not open option.ini for writing" ;
}

void CFG_ReadSYS_Option()
{
  QFile file(SYS_AppPath+"/sys/option.ini");
  if(file.exists()){
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      QByteArray data = file.readAll();
      file.close();
      QJsonParseError parseError;
      QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
      if (parseError.error == QJsonParseError::NoError) {
        if (doc.isObject()) {
          QJsonObject objRoot = doc.object();
          if (objRoot.contains("SYS_Option") && objRoot["SYS_Option"].isObject()){
            QJsonObject objSYS_Option = objRoot["SYS_Option"].toObject();
            SYS_Option.MainImage = objSYS_Option["MainImage"].toString();
            SYS_Option.Interval = objSYS_Option["Interval"].toInt();
            SYS_Option.AutoFit = objSYS_Option["AutoFit"].toBool();
            SYS_Option.DCSMode = objSYS_Option["DCSMode"].toBool();
          }
        }
      }
    }
  }
}

void CFG_SaveSYS_Config()
{
  QJsonObject objRoot;
  QJsonObject objSYS_Config;

  objSYS_Config["PanelName"] = SYS_Config.PanelName;
  objSYS_Config["GTWAddr"] = QString::number(SYS_Config.GTWAddr);
  objSYS_Config["LPCAddr"] = QString::number(SYS_Config.LPCAddr);
  objSYS_Config["EBDAddr"] = QString::number(SYS_Config.EBDAddr);
  objSYS_Config["CMDPort"] = QString::number(SYS_Config.CMDPort);
  objSYS_Config["INFPort"] = QString::number(SYS_Config.INFPort);
  objRoot["SYS_Config"] = objSYS_Config;

  QJsonDocument doc(objRoot);
  QFile file(SYS_AppPath+"/config.ini");
  if (file.open(QIODevice::WriteOnly)){
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
  }else
    qWarning() << "Could not open config.ini for writing" ;
}

bool CFG_ReadSYS_Config()
{
  bool isOK = false;

  QFile file(SYS_AppPath+"/config.ini");
  if(file.exists()){
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      QByteArray data = file.readAll();
      file.close();
      QJsonParseError parseError;
      QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
      if (parseError.error == QJsonParseError::NoError) {
        if (doc.isObject()) {
          QJsonObject objRoot = doc.object();
          if (objRoot.contains("SYS_Config") && objRoot["SYS_Config"].isObject()){
            QJsonObject objSYS_Config = objRoot["SYS_Config"].toObject();
            SYS_Config.PanelName = objSYS_Config["PanelName"].toString();
            SYS_Config.GTWAddr = objSYS_Config["GTWAddr"].toString().toUInt();
            SYS_Config.LPCAddr = objSYS_Config["LPCAddr"].toString().toUInt();
            SYS_Config.EBDAddr = objSYS_Config["EBDAddr"].toString().toUInt();
            SYS_Config.CMDPort = objSYS_Config["CMDPort"].toString().toUShort();
            SYS_Config.INFPort = objSYS_Config["INFPort"].toString().toUShort();
            isOK = true;
          }
        }
      }
    }
  }
  return isOK;
}

void CFG_SaveDSP_Base()
{
  QJsonObject objDSP_Base;
  objDSP_Base["AutoConfig"] = DSP_Base.AutoConfig;
  objDSP_Base["ConfigPort"] = DSP_Base.ConfigPort;
  objDSP_Base["VideoPort"] = DSP_Base.VideoPort;
  objDSP_Base["PanelName"] = DSP_Base.PanelName;
  objDSP_Base["I2CDriver"] = DSP_Base.I2CDriver;
  objDSP_Base["SPIDriver"] = DSP_Base.SPIDriver;
  objDSP_Base["DSIDriver"] = DSP_Base.DSIDriver;
  objDSP_Base["QSPIDriver"] = DSP_Base.QSPIDriver;
  objDSP_Base["GPIODriver"] = DSP_Base.GPIODriver;
  SYS_JsonPanel["DSP_Base"] = objDSP_Base;
}

void CFG_SaveDSP_CSI()
{
  QJsonObject objDSP_CSI;
  objDSP_CSI["Status"] = "0";
  objDSP_CSI["Port"] = DSP_CSI.Port;
  objDSP_CSI["Lanes"] = DSP_CSI.Lanes;
  objDSP_CSI["BusFormat"] = (int)DSP_CSI.BusFormat;
  SYS_JsonPanel["DSP_CSI"] = objDSP_CSI;
}

void CFG_SaveDSP_DSC()
{
  QJsonObject objDSP_DSC;
  objDSP_DSC["Enabled"] = DSP_DSC.Enabled;
  objDSP_DSC["SliceWidth"] = (int)DSP_DSC.SliceWidth;
  objDSP_DSC["SliceHeight"] = (int)DSP_DSC.SliceHeight;
  objDSP_DSC["Major"] = DSP_DSC.Major;
  objDSP_DSC["Minor"] = DSP_DSC.Minor;
  objDSP_DSC["PPS"] = DSP_DSC.PPS.toUpper();
  SYS_JsonPanel["DSP_DSC"] = objDSP_DSC;
}

void CFG_SaveDSP_DSI()
{
  QJsonObject objDSP_DSI;
  objDSP_DSI["Status"] = (int)DSP_DSI.Status;
  objDSP_DSI["Enabled"] = DSP_DSI.Enabled;
  objDSP_DSI["PortSwap"] = DSP_DSI.PortSwap;
  objDSP_DSI["PHYType"] = DSP_DSI.PHYType;
  objDSP_DSI["Port"] = DSP_DSI.Port;
  objDSP_DSI["Lanes"] = DSP_DSI.Lanes;
  objDSP_DSI["BusFormat"] = DSP_DSI.BusFormat;
  objDSP_DSI["BusMode"] = (int)DSP_DSI.BusMode;
  objDSP_DSI["BPC"] = DSP_DSI.BPC;
  objDSP_DSI["LaneRate"] = (int)DSP_DSI.LaneRate;
  objDSP_DSI["Reset"] = DSP_DSI.Reset;
  objDSP_DSI["Init"] = DSP_DSI.Init;
  objDSP_DSI["Exit"] = DSP_DSI.Exit;
  objDSP_DSI["Show"] = DSP_DSI.Show;
  objDSP_DSI["Hide"] = DSP_DSI.Hide;
  objDSP_DSI["BIST"] = DSP_DSI.BIST;
  objDSP_DSI["Normal"] = DSP_DSI.Normal;
  objDSP_DSI["Test"] = DSP_DSI.Test;
  objDSP_DSI["User0"] = DSP_DSI.User[0];
  objDSP_DSI["User1"] = DSP_DSI.User[1];
  objDSP_DSI["User2"] = DSP_DSI.User[2];
  SYS_JsonPanel["DSP_DSI"] = objDSP_DSI;
}

void CFG_SaveDSP_Eeprom()
{
  QJsonObject objDSP_Eeprom;
  objDSP_Eeprom["Control"] = QString::number(DSP_Eeprom.Control,16).toUpper();
  objDSP_Eeprom["Status"] = QString::number(DSP_Eeprom.Status,16).toUpper();
  objDSP_Eeprom["Addr"] = QString::number(DSP_Eeprom.Addr,16).toUpper();
  objDSP_Eeprom["Read"] = QString::number(DSP_Eeprom.Read,16).toUpper();
  objDSP_Eeprom["Write"] = QString::number(DSP_Eeprom.Write,16).toUpper();
  objDSP_Eeprom["DataLen"] = DSP_Eeprom.DataLen;
  objDSP_Eeprom["ChipData0"] = DSP_Eeprom.ChipData[0];
  objDSP_Eeprom["ChipData1"] = DSP_Eeprom.ChipData[1];
  objDSP_Eeprom["ChipData2"] = DSP_Eeprom.ChipData[2];
  objDSP_Eeprom["ChipData3"] = DSP_Eeprom.ChipData[3];
  SYS_JsonPanel["DSP_Eeprom"] = objDSP_Eeprom;
}

void CFG_SaveDSP_Gamma()
{
  QJsonObject objDSP_Gamma;
  objDSP_Gamma["Type"] = DSP_Gamma.Type;
  objDSP_Gamma["Len"] = DSP_Gamma.Len;
  objDSP_Gamma["Addr"] = QString::number(DSP_Gamma.Addr,16).toUpper();
  objDSP_Gamma["Rexp"] = DSP_Gamma.Rexp;
  objDSP_Gamma["Gexp"] = DSP_Gamma.Gexp;
  objDSP_Gamma["Bexp"] = DSP_Gamma.Bexp;
  objDSP_Gamma["RegR"] = DSP_Gamma.RegR;
  objDSP_Gamma["RegG"] = DSP_Gamma.RegG;
  objDSP_Gamma["RegB"] = DSP_Gamma.RegB;
  SYS_JsonPanel["DSP_Gamma"] = objDSP_Gamma;
}

void CFG_SaveDSP_GPIO()
{
  QJsonArray ArrayDSP_GPIO;
  for (const auto &gpio : DSP_GPIO) {
    QJsonObject objDSP_GPIO;
    objDSP_GPIO["PinID"] = gpio.PinID;
    objDSP_GPIO["PinName"] = gpio.PinName;
    objDSP_GPIO["UserName"] = gpio.UserName;
    objDSP_GPIO["Used"] = gpio.Used;
    ArrayDSP_GPIO.append(objDSP_GPIO);
  }
  SYS_JsonPanel["DSP_GPIO"] = ArrayDSP_GPIO;
}

void CFG_SaveDSP_I2C()
{
  QJsonObject objDSP_I2C;
  objDSP_I2C["Status"] = (int)DSP_I2C.Status;
  objDSP_I2C["Enabled"] = DSP_I2C.Enabled;
  objDSP_I2C["TENAddr"] = DSP_I2C.TENAddr;
  objDSP_I2C["Port"] = DSP_I2C.Port;
  objDSP_I2C["SDA"] = DSP_I2C.SDA;
  objDSP_I2C["SCL"] = DSP_I2C.SCL;
  objDSP_I2C["DevAddr"] = QString::number(DSP_I2C.DevAddr,16).toUpper();
  objDSP_I2C["Speed"] = DSP_I2C.Speed;
  objDSP_I2C["Reset"] = DSP_I2C.Reset;
  objDSP_I2C["Init"] = DSP_I2C.Init;
  objDSP_I2C["Exit"] = DSP_I2C.Exit;
  objDSP_I2C["Show"] = DSP_I2C.Show;
  objDSP_I2C["Hide"] = DSP_I2C.Hide;
  objDSP_I2C["BIST"] = DSP_I2C.BIST;
  objDSP_I2C["Normal"] = DSP_I2C.Normal;
  objDSP_I2C["Test"] = DSP_I2C.Test;
  objDSP_I2C["User0"] = DSP_I2C.User[0];
  objDSP_I2C["User1"] = DSP_I2C.User[1];
  objDSP_I2C["User2"] = DSP_I2C.User[2];
  SYS_JsonPanel["DSP_I2C"] = objDSP_I2C;
}

void CFG_SaveDSP_Input()
{
  QJsonArray ArrayInput;
  for (const auto &pin : DSP_Input) {
    QJsonObject objInput;
    objInput["PinID"] = pin.PinID;
    objInput["Level"] = pin.Level;
    ArrayInput.append(objInput);
  }
  SYS_JsonPanel["DSP_Input"] = ArrayInput;
}

void CFG_SaveDSP_Output()
{
  QJsonArray ArrayOutput;
  for (const auto &pin : DSP_Output) {
    QJsonObject objOutput;
    objOutput["PinID"] = pin.PinID;
    objOutput["Level"] = pin.Level;
    objOutput["Delay"] = pin.Delay;
    ArrayOutput.append(objOutput);
  }
  SYS_JsonPanel["DSP_Output"] = ArrayOutput;
}

void CFG_SaveDSP_Panel()
{
  QJsonObject objDSP_Panel;
  objDSP_Panel["ResetDelay"] = DSP_Panel.ResetDelay;
  objDSP_Panel["EnableDelay"] = DSP_Panel.EnableDelay;
  objDSP_Panel["PrepareDelay"] = DSP_Panel.PrepareDelay;
  objDSP_Panel["InitDelay"] = DSP_Panel.InitDelay;
  objDSP_Panel["UnprepareDelay"] = DSP_Panel.UnprepareDelay;
  objDSP_Panel["DisableDelay"] = DSP_Panel.DisableDelay;
  SYS_JsonPanel["DSP_Panel"] = objDSP_Panel;
}

void CFG_SaveDSI_PHY()
{
  QJsonObject objDSI_PHY;
  objDSI_PHY["CNTL"] = DSI_PHY.CNTL;
  objDSI_PHY["VBG"] = DSI_PHY.VBG;
  objDSI_PHY["BGRV"] = DSI_PHY.BGRV;
  objDSI_PHY["LADDER"] = DSI_PHY.LADDER;
  objDSI_PHY["R325M"] = DSI_PHY.R325M;
  objDSI_PHY["RLP400"] = DSI_PHY.RLP400;
  objDSI_PHY["R400M"] = DSI_PHY.R400M;
  objDSI_PHY["R645M"] = DSI_PHY.R645M;
  objDSI_PHY["CAP"] = DSI_PHY.CAP;
  objDSI_PHY["VOUT"] = DSI_PHY.VOUT;
  objDSI_PHY["UPR"] = DSI_PHY.UPR;
  objDSI_PHY["DNR"] = DSI_PHY.DNR;
  objDSI_PHY["CRU"] = DSI_PHY.CRU;
  objDSI_PHY["CRD"] = DSI_PHY.CRD;
  objDSI_PHY["DRU0"] = DSI_PHY.DRU0;
  objDSI_PHY["DRD0"] = DSI_PHY.DRD0;
  objDSI_PHY["DRU1"] = DSI_PHY.DRU1;
  objDSI_PHY["DRD1"] = DSI_PHY.DRD1;
  objDSI_PHY["DRU2"] = DSI_PHY.DRU2;
  objDSI_PHY["DRD2"] = DSI_PHY.DRD2;
  objDSI_PHY["DRU3"] = DSI_PHY.DRU3;
  objDSI_PHY["DRD3"] = DSI_PHY.DRD3;
  objDSI_PHY["LPX"] = DSI_PHY.LPX;
  objDSI_PHY["ZERO"] = DSI_PHY.ZERO;
  objDSI_PHY["PREPARE"] = DSI_PHY.PREPARE;
  objDSI_PHY["TRAIL"] = DSI_PHY.TRAIL;
  objDSI_PHY["POST"] = DSI_PHY.POST;
  objDSI_PHY["EXIT"] = DSI_PHY.EXIT;
  SYS_JsonPanel["DSP_PHY"] = objDSI_PHY;
}

void CFG_SaveDSP_Play()
{
  QJsonObject objDSP_Play;
  objDSP_Play["Status"] = (int)DSP_Play.Status;
  objDSP_Play["Loop"] = DSP_Play.Loop;
  objDSP_Play["Mode"] = DSP_Play.Mode;
  objDSP_Play["ImageName"] = DSP_Play.ImageName;
  objDSP_Play["VideoName"] = DSP_Play.VideoName;
  SYS_JsonPanel["DSP_Play"] = objDSP_Play;
}

void CFG_SaveDSP_QSPI()
{
  QJsonObject objDSP_QSPI;
  objDSP_QSPI["Status"] = (int)DSP_QSPI.Status;
  objDSP_QSPI["Enabled"] = DSP_QSPI.Enabled;
  objDSP_QSPI["SCLK"] = DSP_QSPI.SCLK;
  objDSP_QSPI["CS"] = DSP_QSPI.CS;
  objDSP_QSPI["DIO0"] = DSP_QSPI.DIO[0];
  objDSP_QSPI["DIO1"] = DSP_QSPI.DIO[1];
  objDSP_QSPI["DIO2"] = DSP_QSPI.DIO[2];
  objDSP_QSPI["DIO3"] = DSP_QSPI.DIO[3];
  objDSP_QSPI["PixelFormat"] = DSP_QSPI.PixelFormat;
  objDSP_QSPI["ColorOrder"] = DSP_QSPI.ColorOrder;
  objDSP_QSPI["GreyBright"] = DSP_QSPI.GreyBright;
  objDSP_QSPI["GreyContrast"] = DSP_QSPI.GreyContrast;
  objDSP_QSPI["Width"] = DSP_QSPI.Width;
  objDSP_QSPI["LSB"] = DSP_QSPI.LSB;
  objDSP_QSPI["Endian"] = DSP_QSPI.Endian;
  objDSP_QSPI["Mode"] = DSP_QSPI.Mode;
  objDSP_QSPI["FrameStart"] = QString::number(DSP_QSPI.FrameStart,16).toUpper();
  objDSP_QSPI["LineStart"] = QString::number(DSP_QSPI.LineStart,16).toUpper();
  objDSP_QSPI["LineHide"] = QString::number(DSP_QSPI.LineHide,16).toUpper();
  objDSP_QSPI["Reset"] = DSP_QSPI.Reset;
  objDSP_QSPI["Init"] = DSP_QSPI.Init;
  objDSP_QSPI["Exit"] = DSP_QSPI.Exit;
  objDSP_QSPI["Show"] = DSP_QSPI.Show;
  objDSP_QSPI["Hide"] = DSP_QSPI.Hide;
  objDSP_QSPI["BIST"] = DSP_QSPI.BIST;
  objDSP_QSPI["Normal"] = DSP_QSPI.Normal;
  objDSP_QSPI["Test"] = DSP_QSPI.Test;
  objDSP_QSPI["User0"] = DSP_QSPI.User[0];
  objDSP_QSPI["User1"] = DSP_QSPI.User[1];
  objDSP_QSPI["User2"] = DSP_QSPI.User[2];
  SYS_JsonPanel["DSP_QSPI"] = objDSP_QSPI;
}

void CFG_SaveDSP_SPI()
{
  QJsonObject objDSP_SPI;
  objDSP_SPI["Status"] = (int)DSP_SPI.Status;
  objDSP_SPI["Enabled"] = DSP_SPI.Enabled;
  objDSP_SPI["Port"] = DSP_SPI.Port;
  objDSP_SPI["MOSI"] = DSP_SPI.MOSI;
  objDSP_SPI["MISO"] = DSP_SPI.MISO;
  objDSP_SPI["SCLK"] = DSP_SPI.SCLK;
  objDSP_SPI["CS"] = DSP_SPI.CS;
  objDSP_SPI["DIO0"] = DSP_SPI.DIO[0];
  objDSP_SPI["DIO1"] = DSP_SPI.DIO[1];
  objDSP_SPI["DIO2"] = DSP_SPI.DIO[2];
  objDSP_SPI["DIO3"] = DSP_SPI.DIO[3];
  objDSP_SPI["Width"] = DSP_SPI.Width;
  objDSP_SPI["LSB"] = DSP_SPI.LSB;
  objDSP_SPI["Endian"] = DSP_SPI.Endian;
  objDSP_SPI["Protocol"] = DSP_SPI.Protocol;
  objDSP_SPI["Speed"] = DSP_SPI.Speed;
  objDSP_SPI["Delay"] = DSP_SPI.Delay;
  objDSP_SPI["Mode"] = DSP_SPI.Mode;
  objDSP_SPI["Reset"] = DSP_SPI.Reset;
  objDSP_SPI["Init"] = DSP_SPI.Init;
  objDSP_SPI["Exit"] = DSP_SPI.Exit;
  objDSP_SPI["Show"] = DSP_SPI.Show;
  objDSP_SPI["Hide"] = DSP_SPI.Hide;
  objDSP_SPI["BIST"] = DSP_SPI.BIST;
  objDSP_SPI["Normal"] = DSP_SPI.Normal;
  objDSP_SPI["Test"] = DSP_SPI.Test;
  objDSP_SPI["User0"] = DSP_SPI.User[0];
  objDSP_SPI["User1"] = DSP_SPI.User[1];
  objDSP_SPI["User2"] = DSP_SPI.User[2];
  SYS_JsonPanel["DSP_SPI"] = objDSP_SPI;
}

void CFG_SaveDSP_Time()
{
  QJsonObject objDSP_Time;
  objDSP_Time["HAP"] = DSP_Time.HAP;
  objDSP_Time["VAP"] = DSP_Time.VAP;
  objDSP_Time["HFP"] = DSP_Time.HFP;
  objDSP_Time["HBP"] = DSP_Time.HBP;
  objDSP_Time["HSW"] = DSP_Time.HSW;
  objDSP_Time["VFP"] = DSP_Time.VFP;
  objDSP_Time["VBP"] = DSP_Time.VBP;
  objDSP_Time["VSW"] = DSP_Time.VSW;
  objDSP_Time["PCLK"] = (int)DSP_Time.PCLK;
  objDSP_Time["FPS"] = DSP_Time.FPS;
  objDSP_Time["HSA"] = DSP_Time.HSA;
  objDSP_Time["VSA"] = DSP_Time.VSA;
  objDSP_Time["DEC"] = DSP_Time.DEA;
  objDSP_Time["PCA"] = DSP_Time.PCA;
  SYS_JsonPanel["DSP_Time"] = objDSP_Time;
}

void CFG_SaveDSP_Config(const QString &filePath)
{
  CFG_SaveDSP_Base();
  CFG_SaveDSP_CSI();
  CFG_SaveDSP_DSC();
  CFG_SaveDSP_DSI();
  CFG_SaveDSP_Eeprom();
  CFG_SaveDSP_Gamma();
  CFG_SaveDSP_GPIO();
  CFG_SaveDSP_I2C();
  CFG_SaveDSP_Input();
  CFG_SaveDSP_Output();
  CFG_SaveDSP_Panel();
  CFG_SaveDSP_Play();
  CFG_SaveDSI_PHY();
  CFG_SaveDSP_QSPI();
  CFG_SaveDSP_SPI();
  CFG_SaveDSP_Time();

  QJsonDocument doc(SYS_JsonPanel);
  QFile file(filePath);
  if (file.open(QIODevice::WriteOnly)){
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
  }else
    qWarning() << "Could not open file for writing:" << filePath;
}


void CFG_ReadDSP_Base()
{
  if (SYS_JsonPanel.contains("DSP_Base") && SYS_JsonPanel["DSP_Base"].isObject()){
    QJsonObject objDSP_Base = SYS_JsonPanel["DSP_Base"].toObject();
    DSP_Base.AutoConfig = objDSP_Base["AutoConfig"].toBool();
    DSP_Base.ConfigPort = objDSP_Base["ConfigPort"].toInt();
    DSP_Base.VideoPort = objDSP_Base["VideoPort"].toInt();
    DSP_Base.PanelName = objDSP_Base["PanelName"].toString();
    DSP_Base.I2CDriver = objDSP_Base["I2CDriver"].toString();
    DSP_Base.SPIDriver = objDSP_Base["SPIDriver"].toString();
    DSP_Base.DSIDriver = objDSP_Base["DSIDriver"].toString();
    DSP_Base.QSPIDriver = objDSP_Base["QSPIDriver"].toString();
    DSP_Base.GPIODriver = objDSP_Base["GPIODriver"].toString();
  }
}

void CFG_ReadDSP_CSI()
{
  if (SYS_JsonPanel.contains("DSP_CSI") && SYS_JsonPanel["DSP_CSI"].isObject()){
    QJsonObject objDSP_CSI = SYS_JsonPanel["DSP_CSI"].toObject();
    DSP_CSI.Status = objDSP_CSI["Status"].toInt();
    DSP_CSI.Port = objDSP_CSI["Port"].toInt();
    DSP_CSI.Lanes = objDSP_CSI["Lanes"].toInt();
    DSP_CSI.BusFormat = objDSP_CSI["BusFormat"].toInt();
  }
}

void CFG_ReadDSP_DSC()
{
  if (SYS_JsonPanel.contains("DSP_DSC") && SYS_JsonPanel["DSP_DSC"].isObject()){
    QJsonObject objDSP_DSC = SYS_JsonPanel["DSP_DSC"].toObject();
    DSP_DSC.Enabled = objDSP_DSC["Enabled"].toBool();
    DSP_DSC.SliceWidth = objDSP_DSC["SliceWidth"].toInt();
    DSP_DSC.SliceHeight = objDSP_DSC["SliceHeight"].toInt();
    DSP_DSC.Major = objDSP_DSC["Major"].toInt();
    DSP_DSC.Minor = objDSP_DSC["Minor"].toInt();
    DSP_DSC.PPS = objDSP_DSC["PPS"].toString();
  }
}

void CFG_ReadDSP_DSI()
{
  if (SYS_JsonPanel.contains("DSP_DSI") && SYS_JsonPanel["DSP_DSI"].isObject()){
    QJsonObject objDSP_DSI = SYS_JsonPanel["DSP_DSI"].toObject();
    DSP_DSI.Status = objDSP_DSI["Status"].toInt();
    DSP_DSI.Enabled = objDSP_DSI["Enabled"].toBool();
    DSP_DSI.Port = objDSP_DSI["Port"].toInt();
    DSP_DSI.PortSwap = objDSP_DSI["PortSwap"].toBool();
    DSP_DSI.PHYType = objDSP_DSI["PHYType"].toBool();
    DSP_DSI.Lanes = objDSP_DSI["Lanes"].toInt();
    DSP_DSI.BusFormat = objDSP_DSI["BusFormat"].toInt();
    DSP_DSI.BusMode = objDSP_DSI["BusMode"].toInt();
    DSP_DSI.BPC = objDSP_DSI["BPC"].toInt();
    DSP_DSI.LaneRate = objDSP_DSI["LaneRate"].toInt();
    DSP_DSI.Reset = objDSP_DSI["Reset"].toString();
    DSP_DSI.Init = objDSP_DSI["Init"].toString() ;
    DSP_DSI.Exit = objDSP_DSI["Exit"].toString();
    DSP_DSI.Show = objDSP_DSI["Show"].toString();
    DSP_DSI.Hide = objDSP_DSI["Hide"].toString();
    DSP_DSI.BIST = objDSP_DSI["BIST"].toString();
    DSP_DSI.Normal = objDSP_DSI["Normal"].toString();
    DSP_DSI.Test = objDSP_DSI["Test"].toString();
    DSP_DSI.User[0] = objDSP_DSI["User0"].toString();
    DSP_DSI.User[1] = objDSP_DSI["User1"].toString();
    DSP_DSI.User[2] = objDSP_DSI["User2"].toString();
  }
}

void CFG_ReadDSP_Eeprom()
{
  bool isOK;

  if (SYS_JsonPanel.contains("DSP_Eeprom") && SYS_JsonPanel["DSP_Eeprom"].isObject()){
    QJsonObject objDSP_Eeprom = SYS_JsonPanel["DSP_Eeprom"].toObject();
    DSP_Eeprom.Control = objDSP_Eeprom["Control"].toString().toInt(&isOK,16);
    DSP_Eeprom.Status = objDSP_Eeprom["Status"].toString().toInt(&isOK,16);
    DSP_Eeprom.Addr = objDSP_Eeprom["Addr"].toString().toInt(&isOK,16);
    DSP_Eeprom.Read = objDSP_Eeprom["Read"].toString().toInt(&isOK,16);
    DSP_Eeprom.Write = objDSP_Eeprom["Write"].toString().toInt(&isOK,16);
    DSP_Eeprom.DataLen = objDSP_Eeprom["DataLen"].toInt();
    DSP_Eeprom.ChipData[0] = objDSP_Eeprom["ChipData0"].toString();
    DSP_Eeprom.ChipData[1] = objDSP_Eeprom["ChipData1"].toString();
    DSP_Eeprom.ChipData[2] = objDSP_Eeprom["ChipData2"].toString();
    DSP_Eeprom.ChipData[3] = objDSP_Eeprom["ChipData3"].toString();
  }
}

void CFG_ReadDSP_Gamma()
{
  bool isOK;

  if (SYS_JsonPanel.contains("DSP_Gamma") && SYS_JsonPanel["DSP_Gamma"].isObject()){
    QJsonObject objDSP_Gamma = SYS_JsonPanel["DSP_Gamma"].toObject();
    DSP_Gamma.Type = objDSP_Gamma["Type"].toInt();
    DSP_Gamma.Len = objDSP_Gamma["Len"].toInt();
    DSP_Gamma.Addr = objDSP_Gamma["Addr"].toString().toInt(&isOK,16);
    DSP_Gamma.Rexp = objDSP_Gamma["Rexp"].toDouble();
    DSP_Gamma.Gexp = objDSP_Gamma["Gexp"].toDouble();
    DSP_Gamma.Bexp = objDSP_Gamma["Bexp"].toDouble();
    DSP_Gamma.RegR = objDSP_Gamma["RegR"].toString();
    DSP_Gamma.RegG = objDSP_Gamma["RegG"].toString();
    DSP_Gamma.RegB = objDSP_Gamma["RegB"].toString();
  }
}

void CFG_ReadDSP_GPIO()
{
  if (SYS_JsonPanel.contains("DSP_GPIO") && SYS_JsonPanel["DSP_GPIO"].isArray()) {
    QJsonArray ArrayGPIO = SYS_JsonPanel["DSP_GPIO"].toArray();
    DSP_GPIO.clear();
    _IO_GPIO pin;
    for (const QJsonValue &value : ArrayGPIO) {
      QJsonObject objDSP_GPIO = value.toObject();
      pin.PinID = objDSP_GPIO["PinID"].toInt();
      pin.PinName = objDSP_GPIO["PinName"].toString();
      pin.UserName = objDSP_GPIO["UserName"].toString();
      pin.Used = objDSP_GPIO["Used"].toBool();
      DSP_GPIO.append(pin);
    }
  }
}

void CFG_ReadDSP_I2C()
{
  bool isOK;

  if (SYS_JsonPanel.contains("DSP_I2C") && SYS_JsonPanel["DSP_I2C"].isObject()){
    QJsonObject objDSP_I2C = SYS_JsonPanel["DSP_I2C"].toObject();
    DSP_I2C.Status = objDSP_I2C["Status"].toInt();
    DSP_I2C.Enabled = objDSP_I2C["Enabled"].toBool();
    DSP_I2C.TENAddr = objDSP_I2C["TENAddr"].toBool();
    DSP_I2C.Port = objDSP_I2C["Port"].toInt();
    DSP_I2C.SDA = objDSP_I2C["SDA"].toInt();
    DSP_I2C.SCL = objDSP_I2C["SCL"].toInt();
    DSP_I2C.DevAddr = objDSP_I2C["DevAddr"].toString().toInt(&isOK,16);
    DSP_I2C.Speed = objDSP_I2C["Speed"].toInt();
    DSP_I2C.Reset = objDSP_I2C["Reset"].toString();
    DSP_I2C.Init = objDSP_I2C["Init"].toString();
    DSP_I2C.Exit = objDSP_I2C["Exit"].toString();
    DSP_I2C.Show = objDSP_I2C["Show"].toString();
    DSP_I2C.Hide = objDSP_I2C["Hide"].toString();
    DSP_I2C.BIST = objDSP_I2C["BIST"].toString();
    DSP_I2C.Normal = objDSP_I2C["Normal"].toString();
    DSP_I2C.Test = objDSP_I2C["Test"].toString();
    DSP_I2C.User[0] = objDSP_I2C["User0"].toString();
    DSP_I2C.User[1] = objDSP_I2C["User1"].toString();
    DSP_I2C.User[2] = objDSP_I2C["User2"].toString();
  }
}

void CFG_ReadDSP_Input()
{
  if (SYS_JsonPanel.contains("DSP_Input") && SYS_JsonPanel["DSP_Input"].isArray()) {
    QJsonArray ArrayInput = SYS_JsonPanel["DSP_Input"].toArray();
    DSP_Input.clear();
    _DSP_INPUT pin;
    for (const QJsonValue &value : ArrayInput) {
      QJsonObject objInput = value.toObject();
      pin.PinID = objInput["PinID"].toInt();
      pin.Level = objInput["Level"].toInt();
      DSP_Input.append(pin);
    }
  }
}

void CFG_ReadDSP_Output()
{
  if (SYS_JsonPanel.contains("DSP_Output") && SYS_JsonPanel["DSP_Output"].isArray()) {
    QJsonArray ArrayOutput = SYS_JsonPanel["DSP_Output"].toArray();
    DSP_Output.clear();
    _DSP_OUTPUT pin;
    for (const QJsonValue &value : ArrayOutput) {
      QJsonObject objOutput = value.toObject();
      pin.PinID = objOutput["PinID"].toInt();
      pin.Delay = objOutput["Delay"].toInt();
      pin.Level = objOutput["Level"].toInt();
      DSP_Output.append(pin);
    }
  }
}

void CFG_ReadDSP_Panel()
{
  if (SYS_JsonPanel.contains("DSP_Panel") && SYS_JsonPanel["DSP_Panel"].isObject()){
    QJsonObject objDSP_Panel = SYS_JsonPanel["DSP_Panel"].toObject();
    DSP_Panel.ResetDelay = objDSP_Panel["ResetDelay"].toInt();
    DSP_Panel.EnableDelay = objDSP_Panel["EnableDelay"].toInt();
    DSP_Panel.PrepareDelay = objDSP_Panel["PrepareDelay"].toInt();
    DSP_Panel.InitDelay = objDSP_Panel["InitDelay"].toInt();
    DSP_Panel.UnprepareDelay = objDSP_Panel["UnprepareDelay"].toInt();
    DSP_Panel.DisableDelay = objDSP_Panel["DisableDelay"].toInt();
  }
}

void CFG_ReadDSI_PHY()
{
  if (SYS_JsonPanel.contains("DSP_PHY") && SYS_JsonPanel["DSP_PHY"].isObject()){
    QJsonObject objDSI_PHY = SYS_JsonPanel["DSP_PHY"].toObject();
    DSI_PHY.CNTL = objDSI_PHY["CNTL"].toInt();
    DSI_PHY.VBG = objDSI_PHY["VBG"].toInt();
    DSI_PHY.BGRV = objDSI_PHY["BGRV"].toInt();
    DSI_PHY.LADDER = objDSI_PHY["LADDER"].toInt();
    DSI_PHY.R325M = objDSI_PHY["R325M"].toInt();
    DSI_PHY.RLP400 = objDSI_PHY["RLP400"].toInt();
    DSI_PHY.R400M = objDSI_PHY["R400M"].toInt();
    DSI_PHY.R645M = objDSI_PHY["R645M"].toInt();
    DSI_PHY.CAP = objDSI_PHY["CAP"].toInt();
    DSI_PHY.VOUT = objDSI_PHY["VOUT"].toInt();
    DSI_PHY.UPR = objDSI_PHY["UPR"].toInt();
    DSI_PHY.DNR = objDSI_PHY["DNR"].toInt();
    DSI_PHY.CRU = objDSI_PHY["CRU"].toInt();
    DSI_PHY.CRD = objDSI_PHY["CRD"].toInt();
    DSI_PHY.DRU0 = objDSI_PHY["DRU0"].toInt();
    DSI_PHY.DRD0 = objDSI_PHY["DRD0"].toInt();
    DSI_PHY.DRU1 = objDSI_PHY["DRU1"].toInt();
    DSI_PHY.DRD1 = objDSI_PHY["DRD1"].toInt();
    DSI_PHY.DRU2 = objDSI_PHY["DRU2"].toInt();
    DSI_PHY.DRD2 = objDSI_PHY["DRD2"].toInt();
    DSI_PHY.DRU3 = objDSI_PHY["DRU3"].toInt();
    DSI_PHY.DRD3 = objDSI_PHY["DRD3"].toInt();
    DSI_PHY.LPX = objDSI_PHY["LPX"].toInt();
    DSI_PHY.ZERO = objDSI_PHY["ZERO"].toInt();
    DSI_PHY.PREPARE = objDSI_PHY["PREPARE"].toInt();
    DSI_PHY.TRAIL = objDSI_PHY["TRAIL"].toInt();
    DSI_PHY.POST = objDSI_PHY["POST"].toInt();
    DSI_PHY.EXIT = objDSI_PHY["EXIT"].toInt();
  }
}

void CFG_ReadDSP_Play()
{
  if (SYS_JsonPanel.contains("DSP_Play") && SYS_JsonPanel["DSP_Play"].isObject()){
    QJsonObject objDSP_Play = SYS_JsonPanel["DSP_Play"].toObject();
    DSP_Play.Status = objDSP_Play["EXIT"].toInt();
    DSP_Play.Loop = objDSP_Play["Loop"].toBool();
    DSP_Play.Mode = objDSP_Play["Mode"].toInt();
    DSP_Play.ImageName = objDSP_Play["ImageName"].toString();
    DSP_Play.VideoName = objDSP_Play["VideoName"].toString();
  }
}

void CFG_ReadDSP_QSPI()
{
  bool isOK;

  if (SYS_JsonPanel.contains("DSP_QSPI") && SYS_JsonPanel["DSP_QSPI"].isObject()){
    QJsonObject objDSP_QSPI = SYS_JsonPanel["DSP_QSPI"].toObject();
    DSP_QSPI.Status = objDSP_QSPI["Status"].toInt();
    DSP_QSPI.Enabled = objDSP_QSPI["Enabled"].toBool();
    DSP_QSPI.SCLK = objDSP_QSPI["SCLK"].toInt();
    DSP_QSPI.CS = objDSP_QSPI["CS"].toInt();
    DSP_QSPI.DIO[0] = objDSP_QSPI["DIO0"].toInt();
    DSP_QSPI.DIO[1] = objDSP_QSPI["DIO1"].toInt();
    DSP_QSPI.DIO[2] = objDSP_QSPI["DIO2"].toInt();
    DSP_QSPI.DIO[3] = objDSP_QSPI["DIO3"].toInt();
    DSP_QSPI.PixelFormat = objDSP_QSPI["PixelFormat"].toInt();
    DSP_QSPI.ColorOrder = objDSP_QSPI["ColorOrder"].toInt();
    DSP_QSPI.GreyBright = objDSP_QSPI["GreyBright"].toInt();
    DSP_QSPI.GreyContrast = objDSP_QSPI["GreyContrast"].toInt();
    DSP_QSPI.Width = objDSP_QSPI["Width"].toInt();
    DSP_QSPI.LSB = objDSP_QSPI["LSB"].toBool();
    DSP_QSPI.Endian = objDSP_QSPI["Endian"].toBool();
    DSP_QSPI.Mode = objDSP_QSPI["Mode"].toInt();
    DSP_QSPI.FrameStart = objDSP_QSPI["FrameStart"].toString().toInt(&isOK,16);
    DSP_QSPI.LineStart = objDSP_QSPI["LineStart"].toString().toInt(&isOK,16);
    DSP_QSPI.LineHide = objDSP_QSPI["LineHide"].toString().toInt(&isOK,16);
    DSP_QSPI.Reset = objDSP_QSPI["Reset"].toString();
    DSP_QSPI.Init = objDSP_QSPI["Init"].toString() ;
    DSP_QSPI.Exit = objDSP_QSPI["Exit"].toString();
    DSP_QSPI.Show = objDSP_QSPI["Show"].toString();
    DSP_QSPI.Hide = objDSP_QSPI["Hide"].toString();
    DSP_QSPI.BIST = objDSP_QSPI["BIST"].toString();
    DSP_QSPI.Normal = objDSP_QSPI["Normal"].toString();
    DSP_QSPI.Test = objDSP_QSPI["Test"].toString();
    DSP_QSPI.User[0] = objDSP_QSPI["User0"].toString();
    DSP_QSPI.User[1] = objDSP_QSPI["User1"].toString();
    DSP_QSPI.User[2] = objDSP_QSPI["User2"].toString();
  }
}

void CFG_ReadDSP_SPI()
{
  if (SYS_JsonPanel.contains("DSP_SPI") && SYS_JsonPanel["DSP_SPI"].isObject()){
    QJsonObject objDSP_SPI = SYS_JsonPanel["DSP_SPI"].toObject();
    DSP_SPI.Status = objDSP_SPI["Status"].toInt();
    DSP_SPI.Enabled = objDSP_SPI["Enabled"].toBool();
    DSP_SPI.Port = objDSP_SPI["Port"].toInt();
    DSP_SPI.MOSI = objDSP_SPI["MOSI"].toInt();
    DSP_SPI.MISO = objDSP_SPI["MISO"].toInt();
    DSP_SPI.SCLK = objDSP_SPI["SCLK"].toInt();
    DSP_SPI.CS = objDSP_SPI["CS"].toInt();
    DSP_SPI.DIO[0]=objDSP_SPI["DIO0"].toInt();
    DSP_SPI.DIO[1]=objDSP_SPI["DIO1"].toInt();
    DSP_SPI.DIO[2]=objDSP_SPI["DIO2"].toInt();
    DSP_SPI.DIO[3]=objDSP_SPI["DIO3"].toInt();
    DSP_SPI.Width = objDSP_SPI["Width"].toInt();
    DSP_SPI.LSB = objDSP_SPI["LSB"].toBool();
    DSP_SPI.Endian = objDSP_SPI["Endian"].toBool();
    DSP_SPI.Protocol = objDSP_SPI["Status"].toInt();
    DSP_SPI.Speed = objDSP_SPI["Speed"].toInt();
    DSP_SPI.Delay = objDSP_SPI["Delay"].toInt();
    DSP_SPI.Mode = objDSP_SPI["Mode"].toInt();
    DSP_SPI.Reset = objDSP_SPI["Reset"].toString();
    DSP_SPI.Init = objDSP_SPI["Init"].toString() ;
    DSP_SPI.Exit = objDSP_SPI["Exit"].toString();
    DSP_SPI.Show = objDSP_SPI["Show"].toString();
    DSP_SPI.Hide = objDSP_SPI["Hide"].toString();
    DSP_SPI.BIST = objDSP_SPI["BIST"].toString();
    DSP_SPI.Normal = objDSP_SPI["Normal"].toString();
    DSP_SPI.Test = objDSP_SPI["Test"].toString();
    DSP_SPI.User[0] = objDSP_SPI["User0"].toString();
    DSP_SPI.User[1] = objDSP_SPI["User1"].toString();
    DSP_SPI.User[2] = objDSP_SPI["User2"].toString();
  }
}

void CFG_ReadDSP_Time()
{
  if (SYS_JsonPanel.contains("DSP_Time") && SYS_JsonPanel["DSP_Time"].isObject()){
    QJsonObject objDSP_Time = SYS_JsonPanel["DSP_Time"].toObject();
    DSP_Time.HAP = objDSP_Time["HAP"].toInt();
    DSP_Time.VAP = objDSP_Time["VAP"].toInt();
    DSP_Time.HFP = objDSP_Time["HFP"].toInt();
    DSP_Time.HBP = objDSP_Time["HBP"].toInt();
    DSP_Time.HSW = objDSP_Time["HSW"].toInt();
    DSP_Time.VFP = objDSP_Time["VFP"].toInt();
    DSP_Time.VBP = objDSP_Time["VBP"].toInt();
    DSP_Time.VSW = objDSP_Time["VSW"].toInt();
    DSP_Time.PCLK = objDSP_Time["PCLK"].toInt();
    DSP_Time.FPS = objDSP_Time["FPS"].toInt();
    DSP_Time.HSA = objDSP_Time["HSA"].toBool();
    DSP_Time.VSA = objDSP_Time["VSA"].toBool();
    DSP_Time.DEA = objDSP_Time["DEC"].toBool();
    DSP_Time.PCA = objDSP_Time["PCA"].toBool();
  }
}

void CFG_ReadDSP_Config(const QString &filePath)
{
  CFG_OpenDSP_Config(filePath);
  CFG_ReadDSP_Base();
  CFG_ReadDSP_CSI();
  CFG_ReadDSP_DSC();
  CFG_ReadDSP_DSI();
  CFG_ReadDSP_Eeprom();
  CFG_ReadDSP_Gamma();
  CFG_ReadDSP_GPIO();
  CFG_ReadDSP_I2C();
  CFG_ReadDSP_Input();
  CFG_ReadDSP_Output();
  CFG_ReadDSP_Panel();
  CFG_ReadDSI_PHY();
  CFG_ReadDSP_Play();
  CFG_ReadDSP_QSPI();
  CFG_ReadDSP_SPI();
  CFG_ReadDSP_Time();
}
