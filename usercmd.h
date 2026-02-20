#ifndef MCE_USERCMD_H
#define MCE_USERCMD_H

#include <QDialog>

#include "global.h"
#include "edit.h"
#include "cfg.h"

namespace Ui {
class UserCMD;
}

class UserCMD : public QDialog
{
  Q_OBJECT

public:
  explicit UserCMD(QWidget *parent = nullptr);
  ~UserCMD();

  bool eventFilter(QObject *obj, QEvent *e);

private slots:
  void on_btnI2C_UserClicked(int id);
  void on_btnSPI_UserClicked(int id);
  void on_btnDSI_UserClicked(int id);

  void on_btnCancel_clicked();
  void on_btnOK_clicked();

private:
  Ui::UserCMD *ui;

  bool isChanged;
};

#endif // MCE_USERCMD_H
