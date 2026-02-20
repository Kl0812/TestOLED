#ifndef CREATE_H
#define CREATE_H

#include <QList>
#include <QDir>
#include <QDialog>
#include <QFile>
#include <QFileDialog>
#include "QDebug"

#include "ui_create.h"
#include "edit.h"
#include "global.h"
#include "gpio.h"
#include "cfg.h"

namespace Ui {
class create;
}

class create : public QDialog
{
  Q_OBJECT

public:
  explicit create(QWidget *parent = nullptr);
  ~create();
  bool eventFilter(QObject *obj, QEvent *e);

private slots:
  void on_btnCancel_clicked();
  void on_btnPrevious_clicked();
  void on_btnNext_clicked();

  void on_cmbI2C_Port_currentIndexChanged(int index);
  void on_cmbSPI_Port_currentIndexChanged(int index);
  void on_cmbSPI_Speed_currentIndexChanged(const QString &arg1);
  void on_cmbMIPI_Port_currentIndexChanged(int index);
  void on_ckbMIPI_UseDSC_stateChanged(int arg1);

  void on_btnI2C_InitEdit_clicked();
  void on_btnI2C_ExitEdit_clicked();
  void on_btnSPI_InitEdit_clicked();
  void on_btnSPI_ExitEdit_clicked();
  void on_btnMIPI_InitEdit_clicked();
  void on_btnMIPI_ExitEdit_clicked();
  void on_btnMIPI_ImportPPS_clicked();
  void on_btnOutput_Remove_clicked();
  void on_btnOutput_Add_clicked();
  void on_btnOutput_Up_clicked();
  void on_btnOutput_Down_clicked();
  void on_btnInput_Add_clicked();
  void on_btnInput_Remove_clicked();
  void on_btnInput_Up_clicked();
  void on_btnInput_Down_clicked();

private:
  Ui::create *ui;
  int currentIndex;
  QList<int> selectedPages; // 存储选中的页面索引
  bool is_tblwOutput_Move;
  bool is_tblwInput_Move;

  QRegularExpressionValidator *validatorDigi;
  QRegularExpressionValidator *validatorLE;
  QRegularExpressionValidator *validatorTXT;

  void initializePages();   // 初始化页面逻辑
  void updateButtons();     // 更新按钮显示状态

  void I2C_SetPort(int index);
  void SPI_SetPort(int index);

  void CFG_GetDSP_Output();
  void CFG_GetDSP_Input();

  // 获取页面参数至global
  void savePanelPageData();
  void saveI2CPageData();
  void saveSPIPageData();
  void saveMIPIPageData();
  void saveIOPageData();
};

#endif // CREATE_H
