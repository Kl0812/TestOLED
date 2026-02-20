#ifndef MCE_PANELCMD_H
#define MCE_PANELCMD_H

#include <QDialog>

#include "global.h"
#include "edit.h"
#include "cfg.h"

namespace Ui {
class PanelCMD;
}

class PanelCMD : public QDialog
{
  Q_OBJECT

public:
  explicit PanelCMD(QWidget *parent = nullptr);
  ~PanelCMD();

  bool eventFilter(QObject *obj, QEvent *e);

private slots:
  void on_btnI2C_PanelClicked(int id);
  void on_btnSPI_PanelClicked(int id);
  void on_btnDSI_PanelClicked(int id);

  void on_btnCancel_clicked();
  void on_btnOK_clicked();

private:
  Ui::PanelCMD *ui;

  bool isChanged;

};

#endif // MCE_PANELCMD_H

