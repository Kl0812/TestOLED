#ifndef MCE_GAMMA_H
#define MCE_GAMMA_H

#include <QWidget>
#include <QLineEdit>
#include <QString>
#include <QTabWidget>

#include "dsp.h"
#include "global.h"

bool import_gamma(QWidget *parent, QTabWidget *tabWidget);
bool export_gamma(QWidget *parent, QTabWidget *tabWidget);

#endif // MCE_GAMMA_H
