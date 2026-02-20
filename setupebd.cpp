#include "setupebd.h"
#include "ui_setupebd.h"

SetupEBD::SetupEBD(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SetupEBD)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);
  SET_Config = SYS_Config;
  NMC_Socket= new QTcpSocket(this);
}

SetupEBD::~SetupEBD()
{
  delete ui;
  if(NMC_Socket->isOpen()){
    NMC_Socket->close();
  }
  delete NMC_Socket;
  NMC_Socket = nullptr;
}

void SetupEBD::SaveConfig()
{
  QJsonObject objRoot;
  QJsonObject objSET_Config;

  objSET_Config["PanelName"] = SYS_Config.PanelName;
  objSET_Config["GTWAddr"] = QString::number(SET_Config.GTWAddr);
  objSET_Config["LPCAddr"] = QString::number(SET_Config.LPCAddr);
  objSET_Config["EBDAddr"] = QString::number(SET_Config.EBDAddr);
  objSET_Config["CMDPort"] = QString::number(SET_Config.CMDPort);
  objSET_Config["INFPort"] = QString::number(SET_Config.INFPort);
  objRoot["SYS_Config"] = objSET_Config;

  QJsonDocument doc(objRoot);
  QFile file(SYS_AppPath+"/config.ini");
  if (file.open(QIODevice::WriteOnly)){
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
  }else
    qWarning() << "Could not open config.ini for writing" ;
}

void SetupEBD::on_btnHandShake_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_HEL;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="MC")
          ui->txtHandShake ->setText(QStringLiteral("连接成功"));
        else
          ui->txtHandShake->setText(QStringLiteral("连接失败"));
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnReadPDN_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_INF_PDN;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        ui->txtPDN->setText(rcv);
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnReadPDV_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_INF_PDV;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        ui->txtPDV->setText(rcv);
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnReadHDV_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_INF_HDV;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        ui->txtHDV->setText(rcv);
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnReadSDV_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_INF_SDV;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        ui->txtSDV->setText(rcv);
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnGetEBDAddr_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_INF_EBD;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        for(int i=0; i<4; i++)
          tmpD.B[i]=buf[i+5];
        ui->txtEBDAddr->setText(QHostAddress(tmpD.D).toString());
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSetEBDAddr_clicked()
{
  uchar SndBuf[11];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;
  QString rcv;
  bool isOK;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    tmpD.D=QHostAddress(ui->txtEBDAddr->text()).toIPv4Address(&isOK);
    if(!isOK){
      SYS_warningBox->setText(QStringLiteral("IP地址不正确"));
      SYS_warningBox->exec();
      return;
    }
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x05;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_SET_EBD;
    for(int i=0;i<4;i++)
      SndBuf[NMC_SND_ARG+i]=tmpD.B[i];
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],5);
    SndBuf[NMC_SND_ARG+4]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+5]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SET_Config.EBDAddr=tmpD.D;
          SYS_informationBox->setText(QStringLiteral("指令已执行"));
          SYS_informationBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
          SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
          SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnGetLPCAddr_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_INF_LPC;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        for(int i=0; i<4; i++)
          tmpD.B[i]=buf[i+5];
        ui->txtLPCAddr->setText(QHostAddress(tmpD.D).toString());
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSetLPCAddr_clicked()
{
  uchar SndBuf[11];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;
  QString rcv;
  bool isOK;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    tmpD.D=QHostAddress(ui->txtLPCAddr->text()).toIPv4Address(&isOK);
    if(!isOK){
      SYS_warningBox->setText(QStringLiteral("IP地址不正确"));
      SYS_warningBox->exec();
      return;
    }
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x05;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_SET_LPC;
    for(int i=0;i<4;i++)
      SndBuf[NMC_SND_ARG+i]=tmpD.B[i];
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],5);
    SndBuf[NMC_SND_ARG+4]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+5]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SET_Config.LPCAddr = tmpD.D;
          SYS_informationBox->setText(QStringLiteral("指令已执行"));
          SYS_informationBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
          SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
          SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnGetGTWAddr_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_INF_GTW;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        for(int i=0; i<4; i++)
          tmpD.B[i]=buf[i+5];
        ui->txtGTWAddr->setText(QHostAddress(tmpD.D).toString());
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSetGTWAddr_clicked()
{
  uchar SndBuf[11];
  QByteArray buf;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;
  QString rcv;
  bool isOK;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    tmpD.D=QHostAddress(ui->txtGTWAddr->text()).toIPv4Address(&isOK);
    if(!isOK){
      SYS_warningBox->setText(QStringLiteral("IP地址不正确"));
      SYS_warningBox->exec();
      return;
    }
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x05;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_SET_GTW;
    for(int i=0;i<4;i++)
      SndBuf[NMC_SND_ARG+i]=tmpD.B[i];
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],5);
    SndBuf[NMC_SND_ARG+4]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+5]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SET_Config.GTWAddr=tmpD.D;
          SYS_informationBox->setText(QStringLiteral("指令已执行"));
          SYS_informationBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
          SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
          SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnGetCMDPort_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_INF_NPT;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        tmpI.WB.L=buf[5];
        tmpI.WB.H=buf[6];
        ui->txtCMDPort->setText(QString::number(tmpI.W));
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSetCMDPort_clicked()
{
  uchar SndBuf[9];
  QByteArray buf;
  WORD_BYTE tmpI;
  quint16 port;
  QString rcv;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x03;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_SET_NPT;
    tmpI.W=ui->txtCMDPort->text().toUShort();
    port=tmpI.W;
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SET_Config.CMDPort = port;
          SYS_informationBox->setText(QStringLiteral("指令已执行"));
          SYS_informationBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
          SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
          SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnGetINFPort_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_INF_RPT;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        tmpI.WB.L=buf[5];
        tmpI.WB.H=buf[6];
        ui->txtINFPort->setText(QString::number(tmpI.W));
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSetINFPort_clicked()
{
  uchar SndBuf[9];
  QByteArray buf;
  WORD_BYTE tmpI;
  quint16 port;
  QString rcv;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x03;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_NET_SET_RPT;
    tmpI.W=ui->txtINFPort->text().toUShort();
    port=tmpI.W;
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SET_Config.INFPort=port;
          SYS_informationBox->setText(QStringLiteral("指令已执行"));
          SYS_informationBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
          SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
          SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnSave_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_SAV_FRM;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SYS_informationBox->setText(QStringLiteral("参数已保存，重启测试系统后生效"));
          SYS_informationBox->exec();
          SaveConfig();
        }else{
          SYS_warningBox->setText(QStringLiteral("指令不正确"));
          SYS_warningBox->exec();
        }
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
}

void SetupEBD::on_btnReset_clicked()
{
  uchar SndBuf[7];
  QByteArray buf;
  QString rcv;
  WORD_BYTE tmpI;

  ui->btnReset->setEnabled(false);
  NMC_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);
  if (NMC_Socket->waitForConnected(3000)) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_RST;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    NMC_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if (NMC_Socket->waitForBytesWritten(3000)) {
      if (NMC_Socket->waitForReadyRead(3000)) {
        buf = NMC_Socket->readAll();
        rcv=QString::fromUtf8(buf.mid(5,buf.size()-7));
        if(rcv=="OK"){
          SYS_Config=SET_Config;
          SYS_EBDAddr.setAddress(SYS_Config.EBDAddr);
          SYS_LPCAddr.setAddress(SYS_Config.LPCAddr);
          SYS_GTWAddr.setAddress(SYS_Config.GTWAddr);
          SYS_OptionSaved=true;
          SYS_informationBox->setText(QStringLiteral("测试系统正在重启..."));
          SYS_informationBox->exec();
        }
      } else {
        SYS_warningBox->setText(QStringLiteral("指令已发送，测控板没有响应"));
        SYS_warningBox->exec();
      }
    } else {
      SYS_warningBox->setText(QStringLiteral("指令发送失败"));
      SYS_warningBox->exec();
    }
    NMC_Socket->close();
  }else{
    SYS_warningBox->setText(QStringLiteral("无法连接测控板，请检查网络！"));
    SYS_warningBox->exec();
  }
  ui->btnReset->setEnabled(true);
}

void SetupEBD::on_btnClear_clicked()
{
  ui->txtHandShake->clear();
  ui->txtPDN->clear();
  ui->txtPDV->clear();
  ui->txtHDV->clear();
  ui->txtSDV->clear();
}
