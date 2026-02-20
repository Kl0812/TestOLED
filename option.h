#ifndef MCE_OPTION_H
#define MCE_OPTION_H

#include <QDialog>
#include <QRegularExpressionValidator>
#include <QFileDialog>

#include "global.h"
#include "dsp.h"
#include "cfg.h"

namespace Ui {
class Option;
}

class Option : public QDialog
{
  Q_OBJECT

public:
  explicit Option(QWidget *parent = nullptr);
  ~Option();

private slots:
  void on_btnCancel_clicked();
  void on_btnOK_clicked();
  void on_btnOpen_clicked();

  void on_txtMainImage_textChanged(const QString &arg1);

  void on_dsbInterval_valueChanged(const QString &arg1);

  void on_ckbAutoFit_stateChanged(int arg1);

private:
  Ui::Option *ui;
  bool isChanged;
};

#endif // MCE_OPTION_H
