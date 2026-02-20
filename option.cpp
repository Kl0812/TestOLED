#include "option.h"
#include "ui_option.h"

Option::Option(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Option)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);

  CFG_ReadSYS_Option();
  ui->txtMainImage->setText(SYS_AppPath + SYS_Option.MainImage);
  ui->ckbAutoFit->setChecked(SYS_Option.AutoFit);
  ui->dsbInterval->setValue(((double)SYS_Option.Interval)/1000);
  if(SYS_Option.DCSMode)
    ui->rbtnMIPI_DCS->setChecked(true);
  else
    ui->rbtnMIPI_Generic->setChecked(true);
  isChanged = false;
}

Option::~Option()
{
  delete ui;
}

void Option::on_btnCancel_clicked()
{
  int ret;

  if(isChanged){
    SYS_questionBox->setText(QStringLiteral("放弃编辑吗？"));
    ret = SYS_questionBox->exec();
    if(ret == QMessageBox::Yes)
      this->close();
  }else
    this->close();
}

void Option::on_btnOK_clicked()
{

  SYS_Option.MainImage=ui->txtMainImage->text().remove(SYS_AppPath);
  SYS_Option.Interval=(quint32)(ui->dsbInterval->value()*1000);
  SYS_Option.AutoFit = ui->ckbAutoFit->isChecked();
  SYS_Option.DCSMode = ui->rbtnMIPI_DCS->isChecked();
  CFG_SaveSYS_Option();
  SYS_OptionSaved=true;
  accept();
}

void Option::on_btnOpen_clicked()
{
  QString fileName =
      QFileDialog::getOpenFileName(this,
                                   QStringLiteral("选择主界面图片文件"),
                                   SYS_AppPath+"/picture",
                                   QStringLiteral("图片文件(*.jpg);;All Files (*)"));

  if(!fileName.isEmpty()){
    ui->txtMainImage->setText(fileName);
  }
}

void Option::on_txtMainImage_textChanged(const QString &arg1)
{
  isChanged = true;
}

void Option::on_dsbInterval_valueChanged(const QString &arg1)
{
  isChanged = true;
}

void Option::on_ckbAutoFit_stateChanged(int arg1)
{
  isChanged = true;
}
