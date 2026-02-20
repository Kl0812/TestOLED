#include "panelcmd.h"
#include "ui_panelcmd.h"

PanelCMD::PanelCMD(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelCMD)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);

  isChanged=false;

  for(int i=0; i<7; i++) {
    this->findChild<QPlainTextEdit *>("txtDSI_Panel_"+ QString::number(i))->installEventFilter(this);
    this->findChild<QPlainTextEdit *>("txtI2C_Panel_"+ QString::number(i))->installEventFilter(this);
    this->findChild<QPlainTextEdit *>("txtSPI_Panel_"+ QString::number(i))->installEventFilter(this);

    ui->txtDSI_Panel_0->setPlainText(DSP_DSI.Reset);
    ui->txtDSI_Panel_1->setPlainText(DSP_DSI.Init);
    ui->txtDSI_Panel_2->setPlainText(DSP_DSI.Exit);
    ui->txtDSI_Panel_3->setPlainText(DSP_DSI.Show);
    ui->txtDSI_Panel_4->setPlainText(DSP_DSI.Hide);
    ui->txtDSI_Panel_5->setPlainText(DSP_DSI.BIST);
    ui->txtDSI_Panel_6->setPlainText(DSP_DSI.Normal);
    ui->txtI2C_Panel_0->setPlainText(DSP_I2C.Reset);
    ui->txtI2C_Panel_1->setPlainText(DSP_I2C.Init);
    ui->txtI2C_Panel_2->setPlainText(DSP_I2C.Exit);
    ui->txtI2C_Panel_3->setPlainText(DSP_I2C.Show);
    ui->txtI2C_Panel_4->setPlainText(DSP_I2C.Hide);
    ui->txtI2C_Panel_5->setPlainText(DSP_I2C.BIST);
    ui->txtI2C_Panel_6->setPlainText(DSP_I2C.Normal);
    ui->txtSPI_Panel_0->setPlainText(DSP_SPI.Reset);
    ui->txtSPI_Panel_1->setPlainText(DSP_SPI.Init);
    ui->txtSPI_Panel_2->setPlainText(DSP_SPI.Exit);
    ui->txtSPI_Panel_3->setPlainText(DSP_SPI.Show);
    ui->txtSPI_Panel_4->setPlainText(DSP_SPI.Hide);
    ui->txtSPI_Panel_5->setPlainText(DSP_SPI.BIST);
    ui->txtSPI_Panel_6->setPlainText(DSP_SPI.Normal);

    connect(this->findChild<QPushButton *>("btnI2C_Panel_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnI2C_PanelClicked(i);});
    connect(this->findChild<QPushButton *>("btnSPI_Panel_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnSPI_PanelClicked(i);});
    connect(this->findChild<QPushButton *>("btnDSI_Panel_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnDSI_PanelClicked(i);});
  }

}

PanelCMD::~PanelCMD()
{
  delete ui;
}

bool PanelCMD::eventFilter(QObject *obj, QEvent *e)
{
  if((obj == ui->txtI2C_Panel_0)
   ||(obj == ui->txtI2C_Panel_1)
   ||(obj == ui->txtI2C_Panel_2)
   ||(obj == ui->txtI2C_Panel_3)
   ||(obj == ui->txtI2C_Panel_4)
   ||(obj == ui->txtI2C_Panel_5)
   ||(obj == ui->txtI2C_Panel_6)
   ||(obj == ui->txtSPI_Panel_0)
   ||(obj == ui->txtSPI_Panel_1)
   ||(obj == ui->txtSPI_Panel_2)
   ||(obj == ui->txtSPI_Panel_3)
   ||(obj == ui->txtSPI_Panel_4)
   ||(obj == ui->txtSPI_Panel_5)
   ||(obj == ui->txtSPI_Panel_6)
   ||(obj == ui->txtDSI_Panel_0)
   ||(obj == ui->txtDSI_Panel_1)
   ||(obj == ui->txtDSI_Panel_2)
   ||(obj == ui->txtDSI_Panel_3)
   ||(obj == ui->txtDSI_Panel_4)
   ||(obj == ui->txtDSI_Panel_5)
   ||(obj == ui->txtDSI_Panel_6))
  {
    //英文输入法下的键盘事件
    if(e->type() == QEvent::KeyPress)
    {
      QKeyEvent *keyEvent = static_cast<QKeyEvent *>(e);
      int keyValue = keyEvent->key();

      if(keyValue >= Qt::Key_0 && keyValue<= Qt::Key_9)
        return false;                                                          //不拦截
      else if(keyValue >= Qt::Key_A && keyValue<= Qt::Key_F)
        return false;
      else if(keyValue==Qt::Key_Space || keyValue==Qt::Key_Return || keyValue==Qt::Key_Enter
           || keyValue==Qt::Key_Delete || keyValue==Qt::Key_Backspace
           || keyValue==Qt::Key_Left || keyValue==Qt::Key_Right || keyValue==Qt::Key_Up || keyValue==Qt::Key_Down
           || keyValue==Qt::Key_Home || keyValue==Qt::Key_End || keyValue==Qt::Key_PageUp || keyValue==Qt::Key_PageDown)
        return false;
      else if((keyValue==Qt::Key_C || keyValue==Qt::Key_V || keyValue==Qt::Key_X || keyValue==Qt::Key_Z)
           && keyEvent->modifiers() == Qt::ControlModifier)
        return false;
      else
        return true;                                                          //拦截，不再传播
    } else if(e->type() == QEvent::InputMethod) {                             //中文输入法状态下的键盘事件
      QInputMethodEvent *keyEvent = dynamic_cast<QInputMethodEvent *>(e);     //强制转换为输入法事件
      QString strInput = keyEvent->commitString();                            //此时的strInput就是键盘上按键

      if(strInput.isEmpty())
        return false;
      strInput.remove(QRegExp("[^a-fA-F0-9]"));                               //对输入的内容筛选，hex格式的留下
      keyEvent->setCommitString(strInput);                                    //更改指针的字符串内容
      return false;                                                           //不拦截，继续传播(输入的数据已经被更改了)
    }
    return false;                                                             //不拦截
  } else
    return false;                                                             //不拦截
  return PanelCMD::eventFilter(obj, e);
}

void PanelCMD::on_btnI2C_PanelClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtI2C_Panel_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtI2C_Panel_"+ QString::number(id))->setPlainText(newText);
  }
}

void PanelCMD::on_btnSPI_PanelClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtSPI_Panel_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtSPI_Panel_"+ QString::number(id))->setPlainText(newText);
  }
}

void PanelCMD::on_btnDSI_PanelClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtDSI_Panel_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtDSI_Panel_"+ QString::number(id))->setPlainText(newText);
  }
}

void PanelCMD::on_btnCancel_clicked()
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

void PanelCMD::on_btnOK_clicked()
{
  DSP_DSI.Reset = ui->txtDSI_Panel_0->toPlainText();
  DSP_DSI.Init = ui->txtDSI_Panel_1->toPlainText();
  DSP_DSI.Exit = ui->txtDSI_Panel_2->toPlainText();
  DSP_DSI.Show = ui->txtDSI_Panel_3->toPlainText();
  DSP_DSI.Hide = ui->txtDSI_Panel_4->toPlainText();
  DSP_DSI.BIST = ui->txtDSI_Panel_5->toPlainText();
  DSP_DSI.Normal = ui->txtDSI_Panel_6->toPlainText();
  DSP_I2C.Reset = ui->txtI2C_Panel_0->toPlainText();
  DSP_I2C.Init = ui->txtI2C_Panel_1->toPlainText();
  DSP_I2C.Exit = ui->txtI2C_Panel_2->toPlainText();
  DSP_I2C.Show = ui->txtI2C_Panel_3->toPlainText();
  DSP_I2C.Hide = ui->txtI2C_Panel_4->toPlainText();
  DSP_I2C.BIST = ui->txtI2C_Panel_5->toPlainText();
  DSP_I2C.Normal = ui->txtI2C_Panel_6->toPlainText();
  DSP_SPI.Reset = ui->txtSPI_Panel_0->toPlainText();
  DSP_SPI.Init = ui->txtSPI_Panel_1->toPlainText();
  DSP_SPI.Exit = ui->txtSPI_Panel_2->toPlainText();
  DSP_SPI.Show = ui->txtSPI_Panel_3->toPlainText();
  DSP_SPI.Hide = ui->txtSPI_Panel_4->toPlainText();
  DSP_SPI.BIST = ui->txtSPI_Panel_5->toPlainText();
  DSP_SPI.Normal = ui->txtSPI_Panel_6->toPlainText();

  CFG_SavePanel();
  accept();
}
