#include "edit.h"
#include "ui_edit.h"

edit::edit(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::edit)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);
  ui->ptxtEdit->installEventFilter(this);
}

edit::~edit()
{
  delete ui;
}

bool edit::eventFilter(QObject *obj, QEvent *e)
{
  if(obj == ui->ptxtEdit)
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
  return edit::eventFilter(obj, e);
}

void edit::on_btnConfirm_clicked()
{
  resultText = ui->ptxtEdit->toPlainText();
  accept();
}

void edit::on_btnCancel_clicked()
{
  reject();
}

void edit::setPlainText(const QString &text) {
  ui->ptxtEdit->setPlainText(text);
}

QString edit::getPlainText() const {
  return resultText;
}
