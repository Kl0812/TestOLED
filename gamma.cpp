#include "gamma.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QTabWidget>
#include <QLineEdit>
#include <QDebug>
#include <QRegularExpression>

bool import_gamma(QWidget *parent, QTabWidget *tabWidget) {
    QString file_path = QFileDialog::getOpenFileName(parent,
                                                     QStringLiteral("打开 GAMMA 文件"),
                                                     SYS_AppPath+"/gamma",
                                                     "GAMMA Files (*.gam);;All Files (*)");
  if (!file_path.isEmpty()) {
    QFile file(file_path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(parent, QStringLiteral("错误"), QStringLiteral("无法打开文件，请检查路径权限！"));
        return false;
    }

    QTextStream in(&file);

    // 解析文件头
    QString header = in.readLine();
    QRegularExpression headerRegex("^GAMMA\\s+1\\.0\\s+(\\d+)$");
    QRegularExpressionMatch headerMatch = headerRegex.match(header);
    if (!headerMatch.hasMatch()) {
        QMessageBox::critical(parent, QStringLiteral("错误"), QStringLiteral("文件头格式不正确！"));
        return false;
    }

    int modValue = headerMatch.captured(1).toInt();

    // 根据 MOD 值切换到对应 Tab
    QWidget *targetTab = nullptr;
    switch (modValue) {
        case GMA_TYP_18P:
            targetTab = tabWidget->findChild<QWidget *>("tab18");
            break;
        case GMA_TYP_25O:
            targetTab = tabWidget->findChild<QWidget *>("tabOld25");
            break;
        case GMA_TYP_25N:
            targetTab = tabWidget->findChild<QWidget *>("tabNew25");
            break;
        default:
            QMessageBox::critical(parent, QStringLiteral("错误"), QStringLiteral("文件头中的 MOD 值无效！"));
            return false;
    }

    // 弹出提示框，询问用户是否强制导入
    if (targetTab != tabWidget->currentWidget()) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            parent,
            QStringLiteral("确认导入"),
            QStringLiteral("文件的 MOD 值与当前 Tab 不匹配，是否强制导入？\n"
                           "是：切换到对应的 Tab 并导入数据。\n"
                           "否：取消导入。"),
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::No) {
            qDebug() << QStringLiteral("用户取消了导入操作。");
            return false;
        }
    }

    // 切换到目标 Tab
    for (int i = 0; i < tabWidget->count(); ++i) {
        if (tabWidget->widget(i) == targetTab) {
            tabWidget->setCurrentIndex(i);
            break;
        }
    }

    // 跳过 Gamma 系数行，并解析它
    QString gammaLine = in.readLine();
    qDebug() << QStringLiteral("Gamma 系数行：") << gammaLine;

    QRegularExpression gammaRegex(R"((\w+):([\d\.]+))");
    QRegularExpressionMatchIterator gammaIt = gammaRegex.globalMatch(gammaLine);
    while (gammaIt.hasNext()) {
        QRegularExpressionMatch match = gammaIt.next();
        QString objectName = match.captured(1);
        QString value = match.captured(2);

        QLineEdit *lineEdit = targetTab->findChild<QLineEdit *>(objectName);
        if (lineEdit) {
            lineEdit->setText(value);
            qDebug() << QStringLiteral("设置 Gamma 控件：") << objectName << QStringLiteral(" 值：") << value;
        } else {
            qDebug() << QStringLiteral("警告：无效的 Gamma 控件名称：") << objectName;
        }
    }

    // 逐行读取数据并设置左半边值
    int maxIndex = (targetTab->objectName() == "tab18") ? 18 : 25;
    int rowIndex = 0;

    while (!in.atEnd() && rowIndex < maxIndex) {
        QString dataLine = in.readLine();
        QStringList values = dataLine.split(" ");
        values.removeAll(""); // 移除空字符串

        if (values.size() >= 3) { // 确保有 R G B 值
            for (int colorIndex = 0; colorIndex < 3; ++colorIndex) {
                QString objectName = QString("LE%1_L%2%3")
                                         .arg((targetTab->objectName() == "tab18") ? "18" :
                                              (targetTab->objectName() == "tabOld25") ? "25O" : "25N")
                                         .arg("RGB"[colorIndex])
                                         .arg(rowIndex);

                QLineEdit *lineEdit = targetTab->findChild<QLineEdit *>(objectName);
                if (lineEdit) {
                    lineEdit->setText(values[colorIndex]);
                    qDebug() << QStringLiteral("设置控件：") << objectName << QStringLiteral(" 值：") << values[colorIndex];
                } else {
                    qDebug() << QStringLiteral("警告：未找到控件：") << objectName;
                }
            }
        } else {
            qDebug() << QStringLiteral("警告：无效数据行：") << dataLine;
        }

        ++rowIndex;
    }

    file.close();
    QMessageBox::information(parent, QStringLiteral("成功"), QStringLiteral("导入成功！"));
  }
  return true;
}

bool export_gamma(QWidget *parent, QTabWidget *tabWidget) {
    QString file_path = QFileDialog::getSaveFileName(parent,
                                                     QStringLiteral("保存 GAMMA 文件"),
                                                     SYS_AppPath+"/gamma",
                                                     "GAMMA Files (*.gam);;All Files (*)");
  if (!file_path.isEmpty()) {
    QFile file(file_path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(parent, QStringLiteral("错误"), QStringLiteral("无法创建文件，请检查路径权限！"));
        return false;
    }

    QTextStream out(&file);

    // 获取当前选中的 Tab 名称
    QWidget *currentTab = tabWidget->currentWidget();

    // 映射 Tab 名称到 MOD 值
    int modValue = -1;  // 默认值为 -1，表示未匹配
    if (currentTab->objectName() == "tab18") {
        modValue = GMA_TYP_18P;
    } else if (currentTab->objectName() == "tabOld25") {
        modValue = GMA_TYP_25O;
    } else if (currentTab->objectName() == "tabNew25") {
        modValue = GMA_TYP_25N;
    }

    // 检查 MOD 值是否有效
    if (modValue == -1) {
        QMessageBox::critical(parent,
                              QStringLiteral("错误"),
                              QStringLiteral("当前 Tab 无法匹配文件头的 MOD 值！"));
        return false;
    }

    // 写入文件头
    out << QString("GAMMA 1.0 %1\n").arg(modValue);

    // 写入 Gamma 系数
    QString gammaLine;
    if (currentTab->objectName() == "tab18") {
        gammaLine = QString("LE18_RR0:%1 LE18_RG0:%2 LE18_RB0:%3")
                        .arg(currentTab->findChild<QLineEdit *>("LE18_RR0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE18_RG0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE18_RB0")->text());
    } else if (currentTab->objectName() == "tabOld25") {
        gammaLine = QString("LE25O_RR0:%1 LE25O_RG0:%2 LE25O_RB0:%3")
                        .arg(currentTab->findChild<QLineEdit *>("LE25O_RR0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE25O_RG0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE25O_RB0")->text());
    } else if (currentTab->objectName() == "tabNew25") {
        gammaLine = QString("LE25N_RR0:%1 LE25N_RG0:%2 LE25N_RB0:%3")
                        .arg(currentTab->findChild<QLineEdit *>("LE25N_RR0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE25N_RG0")->text())
                        .arg(currentTab->findChild<QLineEdit *>("LE25N_RB0")->text());
    }
    out << gammaLine << "\n";

    // 根据 Tab 决定最大循环次数
    int maxIndex = (currentTab->objectName() == "tab18") ? 18 : 25;

    // 遍历编号（i）
    for (int i = 0; i < maxIndex; ++i) {
        QStringList values;

        // 遍历颜色通道（R, G, B）
        for (const QString &color : {"R", "G", "B"}) {
            QString lineEditName = QString("LE%1_L%2%3")
                                       .arg((currentTab->objectName() == "tab18") ? "18" :
                                            (currentTab->objectName() == "tabOld25") ? "25O" : "25N")
                                       .arg(color)
                                       .arg(i);
            QLineEdit *lineEdit = currentTab->findChild<QLineEdit *>(lineEditName);

            // 获取值或设置为默认值
            QString value;
            if (lineEdit->text().isEmpty()) {
                value = "0000";
            }else{
                value = lineEdit->text().toUpper();
            }
            values.append(value);
        }

        // 写入一行数据
        out << values.join(" ") << "\n";
    }

    file.close();
    QMessageBox::information(parent, QStringLiteral("成功"), QStringLiteral("导出成功！"));
  }
  return true;
}
