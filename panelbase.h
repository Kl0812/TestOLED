#ifndef MCE_PANELBASE_H
#define MCE_PANELBASE_H

#include <QDialog>
#include <QRegularExpressionValidator>

#include "global.h"
#include "dsp.h"
#include "cfg.h"

namespace Ui {
class PanelBase;
}

class PanelBase : public QDialog
{
  Q_OBJECT

public:
  explicit PanelBase(QWidget *parent = nullptr);
  ~PanelBase();

private slots:
  void on_btnCancel_clicked();
  void on_btnOK_clicked();

private:
  Ui::PanelBase *ui;
  bool isChanged;
  QRegularExpressionValidator *validatorLE;
};

#endif // MCE_PANELBASE_H
