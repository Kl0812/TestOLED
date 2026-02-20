#include "usercmd.h"
#include "ui_usercmd.h"

UserCMD::UserCMD(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UserCMD)
{
  QPlainTextEdit *p;

  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);

  isChanged=false;

  for(int i=0; i<3; i++) {
    p = this->findChild<QPlainTextEdit *>("txtDSI_User_"+ QString::number(i));
    p->installEventFilter(this);
    p->setPlainText(DSP_DSI.User[i]);
    p = this->findChild<QPlainTextEdit *>("txtI2C_User_"+ QString::number(i));
    p->installEventFilter(this);
    p->setPlainText(DSP_I2C.User[i]);
    p = this->findChild<QPlainTextEdit *>("txtSPI_User_"+ QString::number(i));
    p->installEventFilter(this);
    p->setPlainText(DSP_SPI.User[i]);

    connect(this->findChild<QPushButton *>("btnI2C_User_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnI2C_UserClicked(i);});
    connect(this->findChild<QPushButton *>("btnSPI_User_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnSPI_UserClicked(i);});
    connect(this->findChild<QPushButton *>("btnDSI_User_"+ QString::number(i)),\
          &QPushButton::clicked,this,[=](){on_btnDSI_UserClicked(i);});
  }
}

UserCMD::~UserCMD()
{
  delete ui;
}

bool UserCMD::eventFilter(QObject *obj, QEvent *e)
{
  if((obj == ui->txtI2C_User_0)
   ||(obj == ui->txtI2C_User_1)
   ||(obj == ui->txtI2C_User_2)
   ||(obj == ui->txtSPI_User_0)
   ||(obj == ui->txtSPI_User_1)
   ||(obj == ui->txtSPI_User_2)
   ||(obj == ui->txtDSI_User_0)
   ||(obj == ui->txtDSI_User_1)
   ||(obj == ui->txtDSI_User_2))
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
  return UserCMD::eventFilter(obj, e);
}

void UserCMD::on_btnI2C_UserClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtI2C_User_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtI2C_User_"+ QString::number(id))->setPlainText(newText);
  }
}

void UserCMD::on_btnSPI_UserClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtSPI_User_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtSPI_User_"+ QString::number(id))->setPlainText(newText);
  }
}

void UserCMD::on_btnDSI_UserClicked(int id)
{

  QString cnText = this->findChild<QPlainTextEdit *>("txtDSI_User_"+ QString::number(id))->toPlainText();

  edit dlg(this);
  dlg.setPlainText(cnText);

  if (dlg.exec() == QDialog::Accepted) {
    isChanged = true;
    QString newText = dlg.getPlainText();
    this->findChild<QPlainTextEdit *>("txtDSI_User_"+ QString::number(id))->setPlainText(newText);
  }
}

void UserCMD::on_btnCancel_clicked()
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

void UserCMD::on_btnOK_clicked()
{
  for(int i=0; i<3; i++) {
    DSP_DSI.User[i] = this->findChild<QPlainTextEdit *>("txtDSI_User_"+ QString::number(i))->toPlainText();
    DSP_I2C.User[i] = this->findChild<QPlainTextEdit *>("txtI2C_User_"+ QString::number(i))->toPlainText();
    DSP_SPI.User[i] = this->findChild<QPlainTextEdit *>("txtSPI_User_"+ QString::number(i))->toPlainText();
  }
  CFG_SavePanel();
  accept();
}
