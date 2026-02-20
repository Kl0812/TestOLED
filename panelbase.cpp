#include "panelbase.h"
#include "ui_panelbase.h"

PanelBase::PanelBase(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelBase)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);
  isChanged = false;

  validatorLE = new QRegularExpressionValidator(hexRegexLE, this);
  ui->txtGMAStartAddr->setValidator(validatorLE);
  ui->txtControlReg->setValidator(validatorLE);
  ui->txtStatusReg->setValidator(validatorLE);
  ui->txtAddressReg->setValidator(validatorLE);
  ui->txtWriteReg->setValidator(validatorLE);
  ui->txtReadReg->setValidator(validatorLE);

  ui->ckbAutoConfig->setChecked(DSP_Base.AutoConfig);
  ui->cmbGammaType->setCurrentIndex(DSP_Gamma.Type);
  ui->txtGMAStartAddr->setText(QString("%1")
                               .arg(DSP_Gamma.Addr,
                               4, 16, QChar('0')).toUpper());
  switch(DSP_Eeprom.DataLen){
    default:
      DSP_Eeprom.DataLen=128;
    case 128:
      ui->cmbDataLen->setCurrentIndex(0);
      break;
    case 160:
      ui->cmbDataLen->setCurrentIndex(1);
      break;
  }
  ui->txtControlReg->setText(QString("%1")
                               .arg(DSP_Eeprom.Control,
                               4, 16, QChar('0')).toUpper());
  ui->txtStatusReg->setText(QString("%1")
                            .arg(DSP_Eeprom.Status,
                            4, 16, QChar('0')).toUpper());
  ui->txtAddressReg->setText(QString("%1")
                             .arg(DSP_Eeprom.Addr,
                             4, 16, QChar('0')).toUpper());
  ui->txtWriteReg->setText(QString("%1")
                           .arg(DSP_Eeprom.Write,
                           4, 16, QChar('0')).toUpper());
  ui->txtReadReg->setText(QString("%1")
                          .arg(DSP_Eeprom.Read,
                          4, 16, QChar('0')).toUpper());
}

PanelBase::~PanelBase()
{
  delete ui;
}

void PanelBase::on_btnCancel_clicked()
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

void PanelBase::on_btnOK_clicked()
{
  bool isOK;

  DSP_Base.AutoConfig = ui->ckbAutoConfig->isChecked();
//  DSP_Base.DSIDriver=;
//  DSP_Base.I2CDriver=;
//  DSP_Base.SPIDriver=;
//  DSP_Base.QSPIDriver=;
  DSP_Gamma.Addr=ui->txtGMAStartAddr->text().toUShort(&isOK,16);
  DSP_Gamma.Type=ui->cmbGammaType->currentIndex();
  switch(DSP_Gamma.Type){
    case GMA_TYP_18P:
      DSP_Gamma.Len=GMA_SIZ_18P;
      break;
    case GMA_TYP_25O:
      DSP_Gamma.Len=GMA_SIZ_25O;
      break;
    case GMA_TYP_25N:
      DSP_Gamma.Len=GMA_SIZ_25N;
      break;
  }
  switch(ui->cmbDataLen->currentIndex()){
    case 0:
      DSP_Eeprom.DataLen=128;
      break;
    case 1:
      DSP_Eeprom.DataLen=160;
      break;
  }
  DSP_Eeprom.Control=ui->txtControlReg->text().toUShort(&isOK,16);
  DSP_Eeprom.Status=ui->txtStatusReg->text().toUShort(&isOK,16);
  DSP_Eeprom.Addr=ui->txtAddressReg->text().toUShort(&isOK,16);
  DSP_Eeprom.Write=ui->txtWriteReg->text().toUShort(&isOK,16);
  DSP_Eeprom.Read=ui->txtReadReg->text().toUShort(&isOK,16);
  CFG_SavePanel();
  SYS_OptionSaved=true;
  accept();
}
