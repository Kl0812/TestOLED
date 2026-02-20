#ifndef RMD_DATTHREAD_H
#define RMD_DATTHREAD_H

#include <QThread>
#include <QtNetwork>
#include <QUdpSocket>
#include <QHostAddress>
#include <QByteArray>

#include "macro.h"
#include "dsp.h"
#include "global.h"
#include "nmc.h"
#include "inf.h"

extern "C"{
#include "crc.h"
}

//#include "testoled.h"

class RMD_DatThread : public QThread
{
  Q_OBJECT

public:
  explicit RMD_DatThread(QObject *parent = nullptr);
  ~RMD_DatThread();

  quint32 RMD_DatSST;
  quint32 RMD_Output;
  quint32 RMD_Input;

protected:
  void run() override;

private:
  bool isQuit;
  QUdpSocket *RMD_hSocket;
  QByteArray RMD_DatBuf;

  void RMD_ProcessData(const QByteArray &datagram);

public slots:
  void on_DSPControl(const quint32 ctl);
  void on_RMDControl(const quint32 ctl);

signals:
  void RMD_sigRunning(const quint32 type);
  void RMD_sigQuited(const quint32 type);
  void RMD_sigConnected(const quint32 type);
  void RMD_sigDatReady();
  void RMD_sigInfReady(const uchar info, const qint32 arg);
  void RMD_sigGetReady(const uchar info);
};

#endif /* RMD_DATTHREAD_H */
