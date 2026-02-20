#include "testoled.h"

#include <QApplication>
#include <QStyle>
#include <QScreen>

int main(int argc, char *argv[])
{

//  QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
//  QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

  QApplication a(argc, argv);
  MainWindow w;

  QFile file;
  file.setFileName(":/style/testoled.css");
  if (file.open(QFile::ReadOnly)) {
    w.setStyleSheet(file.readAll());
    file.close();
  }

  SYS_informationBox = new QMessageBox(QMessageBox::Information, QStringLiteral("提示"),
                                       QStringLiteral("提示"),QMessageBox::Ok);
  SYS_informationBox->setDefaultButton(QMessageBox::Ok);
  SYS_informationBox->setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
  SYS_questionBox = new QMessageBox(QMessageBox::Question, QStringLiteral("确认"),
                                      QStringLiteral("确认"),(QMessageBox::Yes | QMessageBox::No));
  SYS_questionBox->setDefaultButton(QMessageBox::No);
  SYS_questionBox->setButtonText(QMessageBox::Yes, QStringLiteral("确定"));
  SYS_questionBox->setButtonText(QMessageBox::No, QStringLiteral("取消"));
  SYS_warningBox = new QMessageBox(QMessageBox::Warning, QStringLiteral("错误"),
                                   QStringLiteral("错误"),QMessageBox::Ok);
  SYS_warningBox->setDefaultButton(QMessageBox::Ok);
  SYS_warningBox->setButtonText(QMessageBox::Ok, QStringLiteral("确定"));

  // Set screen center align
  w.setGeometry(QStyle::alignedRect(Qt::LeftToRight,
                                    Qt::AlignCenter,
                                    w.size(),
                                    QGuiApplication::primaryScreen()->geometry()));
  w.show();
  return a.exec();
}
