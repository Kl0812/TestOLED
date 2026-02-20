#include "rmd_datthread.h"

RMD_DatThread::RMD_DatThread(QObject *parent)
    : QThread(parent)
{

}

RMD_DatThread::~RMD_DatThread()
{
  if(RMD_hSocket!=nullptr){
    RMD_hSocket->close();
    delete RMD_hSocket;
    RMD_hSocket = nullptr;
  }
}

void RMD_DatThread::run() {
  RMD_hSocket = new QUdpSocket();

  emit RMD_sigRunning(DSP_TYP_RMD);
  isQuit=false;

  RMD_DatBuf.clear();
  if (!RMD_hSocket->bind(QHostAddress::AnyIPv4, SYS_Config.INFPort, QUdpSocket::ShareAddress))//QHostAddress(SYS_Config.LPCAddr)
    return;
  emit RMD_sigConnected(DSP_TYP_RMD);
  while(!isQuit)
  {
    while(RMD_hSocket->hasPendingDatagrams()) {
      RMD_NetOK=true;
      QByteArray datagram;
      datagram.resize(RMD_hSocket->pendingDatagramSize());
      QHostAddress sender;
      quint16 senderPort;
      RMD_hSocket->readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);
      RMD_ProcessData(datagram);
    }
//    qApp->processEvents(QEventLoop::AllEvents, 300);
    RMD_DatThread::usleep(50000);                                              //Sleep 50mS
  }
  if(RMD_hSocket->isOpen())
    RMD_hSocket->close();
  delete RMD_hSocket;
  RMD_hSocket = nullptr;
  quit();
  emit RMD_sigQuited(DSP_TYP_RMD);
}

void RMD_DatThread::RMD_ProcessData(const QByteArray &datagram)
{
  QByteArray rcvDat;
  uchar Inf_Code;
  quint32 Inf_SST, Inf_OUT, Inf_INP, Inf_ARG;
  DWORD_BYTE tmpD;
  WORD_BYTE tmpI;
  int i,len,ret;

  RMD_DatBuf.append(datagram);
  while(RMD_DatBuf.size()>=INF_FRM_LEN)
  {
    ret = RMD_DatBuf.indexOf("\x7E\x7F");
    if(ret>0)
      RMD_DatBuf.remove(0,ret);
    switch(RMD_DatBuf[RMD_DAT_CLS]){
      case NMC_CLS_DAT:
        rcvDat = RMD_DatBuf.mid(RMD_DAT_CLS, (RMD_FRM_LEN-6));
        tmpI.WB.L=RMD_DatBuf[RMD_DAT_CBL];
        tmpI.WB.H=RMD_DatBuf[RMD_DAT_CBH];
        if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(), (RMD_FRM_LEN-6)))
        {
          for(i=0; i<4; i++)
            tmpD.B[i]=RMD_DatBuf.at(RMD_DAT_SST+i);
          Inf_SST=tmpD.D;
          RMD_DatSST=Inf_SST;
          for(i=0; i<4; i++)
            tmpD.B[i]=RMD_DatBuf.at(RMD_DAT_OUT+i);
          Inf_OUT=tmpD.D;
          DAT_Output=Inf_OUT;
          for(i=0; i<4; i++)
            tmpD.B[i]=RMD_DatBuf.at(RMD_DAT_INP+i);
          Inf_INP=tmpD.D;
          DAT_Input=Inf_INP;
          RMD_DatBuf.remove(0, RMD_FRM_LEN);
          emit RMD_sigDatReady();
        }
        break;
      case NMC_CLS_INF:
        tmpI.WB.L=RMD_DatBuf[INF_RCV_LNL];
        tmpI.WB.H=RMD_DatBuf[INF_RCV_LNH];
        len=tmpI.W;
        rcvDat = RMD_DatBuf.mid(INF_RCV_CLS, len);
        tmpI.WB.L=RMD_DatBuf[INF_RCV_CBL];
        tmpI.WB.H=RMD_DatBuf[INF_RCV_CBH];
        if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len))
        {
          Inf_Code = RMD_DatBuf[INF_RCV_COD];
          switch(Inf_Code){
            case SYS_INF_DSI_GET:
            case SYS_INF_I2C_GET:
            case SYS_INF_SPI_GET:
              DAT_InfGet=RMD_DatBuf.mid(INF_RCV_ARG,len-2);
              emit RMD_sigGetReady(Inf_Code);
              break;
            default:
              for(i=0; i<4; i++)
                tmpD.B[i]=RMD_DatBuf[INF_RCV_ARG+i];
              Inf_ARG=tmpD.D;
              emit RMD_sigInfReady(Inf_Code, Inf_ARG);
              break;
          }
        }
        RMD_DatBuf.remove(0,len+6);
        break;
      default:
        RMD_DatBuf.remove(0,2);
        ret = RMD_DatBuf.indexOf("\x7E\x7F");
        if(ret>0)
          RMD_DatBuf.remove(0,ret);
        break;
    }
  }
}

void RMD_DatThread::on_DSPControl(const quint32 ctl)
{
  switch(ctl)
  {
    case DSP_CTL_START:
      break;
    case DSP_CTL_STOP:
      break;
    case DSP_CTL_QUIT:
      isQuit=true;
      break;
  }
}

void RMD_DatThread::on_RMDControl(const quint32 ctl)
{
  switch(ctl)
  {
    case DSP_CTL_START:
      break;
    case DSP_CTL_STOP:
      break;
    case DSP_CTL_QUIT:
      isQuit=true;
      break;
  }
}
