#ifndef EDIT_H
#define EDIT_H

#include <QDialog>

namespace Ui {
class edit;
}

class edit : public QDialog
{
  Q_OBJECT

public:
  explicit edit(QWidget *parent = nullptr);
  ~edit();

  bool eventFilter(QObject *obj, QEvent *e);

  void setPlainText(const QString &text);
  QString getPlainText() const;

private slots:
  void on_btnConfirm_clicked();

  void on_btnCancel_clicked();

private:
  Ui::edit *ui;
  QString resultText;
};

#endif // EDIT_H
