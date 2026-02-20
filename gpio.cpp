#include "gpio.h"
#include "ui_gpio.h"

gpio::gpio(QWidget *parent, bool Mode) :
    QDialog(parent),
    ui(new Ui::gpio)
{
  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);

    // 添加 DSP_Gpio 中未使用的引脚到列表
  for (const auto &gpio : DSP_GPIO) {
    if((!Mode)||(!gpio.Used)) {
      QListWidgetItem *item = new QListWidgetItem(gpio.PinName, ui->listGPIO);
      item->setData(Qt::UserRole, QVariant::fromValue(gpio.PinID));
      item->setCheckState(Qt::Unchecked);
    }
  }
}

gpio::~gpio()
{
  delete ui;
}

QList<struct _IO_GPIO> gpio::selectedPins() const {
  return m_selectedPins;
}

void gpio::on_btnConfirm_clicked()
{
  m_selectedPins.clear();
  for (int i = 0; i < ui->listGPIO->count(); i++) {
    QListWidgetItem *item = ui->listGPIO->item(i);
    if (item->checkState() == Qt::Checked) {
      quint16 id = item->data(Qt::UserRole).toUInt();
      for (const auto &gpio : DSP_GPIO) {
        if (gpio.PinID == id) {
          m_selectedPins.append(gpio);
          break;
        }
      }
    }
  }
  accept();
}

void gpio::on_btnCancel_clicked()
{
  reject();
}
