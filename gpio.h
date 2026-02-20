#ifndef GPIO_H
#define GPIO_H

#include <QDialog>
#include <QListWidget>
#include "global.h"

namespace Ui {
class gpio;
}

class gpio : public QDialog
{
    Q_OBJECT

public:
    explicit gpio(QWidget *parent = nullptr, bool Mode = true);
    ~gpio();

    QList<struct _IO_GPIO> selectedPins() const;

private slots:
    void on_btnConfirm_clicked();

    void on_btnCancel_clicked();

private:
    Ui::gpio *ui;
    QList<struct _IO_GPIO> m_selectedPins;
};

#endif // GPIO_H
