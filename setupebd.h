#ifndef MCE_SETUPEBD_H
#define MCE_SETUPEBD_H

#include <QDialog>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>

extern "C"{
#include "crc.h"
}

#include "global.h"
#include "macro.h"
#include "nmc.h"

namespace Ui {
class SetupEBD;
}

class SetupEBD : public QDialog
{
    Q_OBJECT

public:
    explicit SetupEBD(QWidget *parent = nullptr);
    ~SetupEBD();

private slots:
  void on_btnHandShake_clicked();
  void on_btnReadPDN_clicked();
  void on_btnReadPDV_clicked();
  void on_btnReadHDV_clicked();
  void on_btnReadSDV_clicked();
  void on_btnGetEBDAddr_clicked();
  void on_btnSetEBDAddr_clicked();
  void on_btnGetLPCAddr_clicked();
  void on_btnSetLPCAddr_clicked();
  void on_btnGetGTWAddr_clicked();
  void on_btnSetGTWAddr_clicked();
  void on_btnGetCMDPort_clicked();
  void on_btnSetCMDPort_clicked();
  void on_btnGetINFPort_clicked();
  void on_btnSetINFPort_clicked();
  void on_btnSave_clicked();
  void on_btnReset_clicked();

  void on_btnClear_clicked();

private:
  Ui::SetupEBD *ui;

  struct _SYS_CONFIG SET_Config;
  QTcpSocket *NMC_Socket;

  void SaveConfig();
};

#endif // MCE_SETUPEBD_H
