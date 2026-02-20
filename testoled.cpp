#include "testoled.h"
#include "ui_testoled.h"

//======== Application Base ======================================================
#pragma region Base {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
  SYS_AppPath = QCoreApplication::applicationDirPath();              //Must place here
  QTableWidget *t;
  int i,len;

  ui->setupUi(this);

  isInited = false;
  DSP_sstRunning = 0;
  DSP_sstConnected = 0;
  initHexTable();

  if(!CFG_ReadSYS_Config())
    CFG_SaveSYS_Config();

  if(SYS_Config.PanelName!="")
    CFG_ReadPanel();
  else{
    CFG_ReadDSP_Config(SYS_AppPath+"/sys/default.ini");
    CFG_SavePanel();
  }

  validatorDigi = new QRegularExpressionValidator(digiRegex, this);
  ui->txtPCLK->setValidator(validatorDigi);
  ui->txtI2C_ReadLen->setValidator(validatorDigi);
  ui->txtSPI_Speed->setValidator(validatorDigi);
  ui->txtSPI_ReadLen->setValidator(validatorDigi);
  ui->txtMIPI_LaneRate->setValidator(validatorDigi);
  ui->txtMIPI_ReadLen->setValidator(validatorDigi);

  validatorLE = new QRegularExpressionValidator(hexRegexLE, this);
  ui->txtI2C_DevAddress->setValidator(validatorLE);
  ui->txtI2C_RegAddress->setValidator(validatorLE);
  ui->txtSPI_RegAddress->setValidator(validatorLE);
  ui->txtMIPI_RegAddress->setValidator(validatorLE);
  ui->txtFrameStart->setValidator(validatorLE);
  ui->txtLineStart->setValidator(validatorLE);
  ui->txtLineHide->setValidator(validatorLE);
  for(i=0; i<18; i++){
    this->findChild<QLineEdit *>("LE18_LR"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE18_LG"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE18_LB"+QString::number(i))->setValidator(validatorLE);
    if(i){
      this->findChild<QLineEdit *>("LE18_RR"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE18_RG"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE18_RB"+QString::number(i))->setValidator(validatorLE);
    }
  }
  for(i=0; i<25; i++){
    this->findChild<QLineEdit *>("LE25O_LR"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE25O_LG"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE25O_LB"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE25N_LR"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE25N_LG"+QString::number(i))->setValidator(validatorLE);
    this->findChild<QLineEdit *>("LE25N_LB"+QString::number(i))->setValidator(validatorLE);
    if(i){
      this->findChild<QLineEdit *>("LE25O_RR"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE25O_RG"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE25O_RB"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE25N_RR"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE25N_RG"+QString::number(i))->setValidator(validatorLE);
      this->findChild<QLineEdit *>("LE25N_RB"+QString::number(i))->setValidator(validatorLE);
    }
  }

  validatorTXT = new QRegularExpressionValidator(hexRegexTXT, this);
  ui->txtI2C_Write->setValidator(validatorTXT);
  ui->txtSPI_Write->setValidator(validatorTXT);
  ui->txtMIPI_Write->setValidator(validatorTXT);

  ui->txtI2C_Reset->installEventFilter(this);
  ui->txtI2C_Test->installEventFilter(this);
  ui->txtI2C_Init->installEventFilter(this);
  ui->txtI2C_Exit->installEventFilter(this);
  ui->txtSPI_Reset->installEventFilter(this);
  ui->txtSPI_Test->installEventFilter(this);
  ui->txtSPI_Init->installEventFilter(this);
  ui->txtSPI_Exit->installEventFilter(this);
  ui->txtMIPI_Reset->installEventFilter(this);
  ui->txtMIPI_Test->installEventFilter(this);
  ui->txtMIPI_Init->installEventFilter(this);
  ui->txtMIPI_Exit->installEventFilter(this);
  ui->txtDSC_PPS->installEventFilter(this);

  tmrWait = new QTimer(this);
  tmrWait->setSingleShot(true);
  tmrWait->setTimerType(Qt::PreciseTimer);
  connect(tmrWait, SIGNAL(timeout()), this, SLOT(tmrWait_Tick()));

  tmrConnect = new QTimer(this);
  tmrConnect->setSingleShot(true);
  tmrConnect->setTimerType(Qt::PreciseTimer);
  connect(tmrConnect, SIGNAL(timeout()), this, SLOT(tmrConnect_Tick()));

  tmrCMD = new QTimer(this);
  tmrCMD->setSingleShot(true);
  tmrCMD->setTimerType(Qt::PreciseTimer);
  connect(tmrCMD, SIGNAL(timeout()), this, SLOT(tmrCMD_Tick()));

  tmrRST = new QTimer(this);
  tmrRST->setSingleShot(true);
  connect(tmrRST, SIGNAL(timeout()), this, SLOT(tmrRST_Tick()));

  tmrRMD = new QTimer(this);
  tmrRMD->setInterval(1000);
  tmrRMD->setTimerType(Qt::PreciseTimer);
  connect(tmrRMD, SIGNAL(timeout()), this, SLOT(tmrRMD_Tick()));

  DSP_pixGreenLed.load(":/image/green.png");
  DSP_pixRedLed.load(":/image/red.png");
  DSP_pixYellowLed.load(":/image/yellow.png");
  DSP_pixGreyLed.load(":/image/grey.png");
  DSP_pixBlueLed.load(":/image/blue.png");

  SYS_GTWAddr.setAddress(SYS_Config.GTWAddr);
  SYS_EBDAddr.setAddress(SYS_Config.EBDAddr);
  SYS_Socket = new QTcpSocket(this);

//  connect(SYS_Socket, &QTcpSocket::readyRead, this, &MainWindow::on_TCPReadData);
//  connect(SYS_Socket, SIGNAL(error(QAbstractSocket::SocketError)),
//          this, SLOT(on_TCPError(QAbstractSocket::SocketError)));
  connect(SYS_Socket, &QTcpSocket::connected, this, &MainWindow::on_TCPConnected);
  connect(SYS_Socket, &QTcpSocket::disconnected, this, &MainWindow::on_TCPDisconnected);

  QFont stbFont;
  stbFont.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
  stbFont.setPointSize(11);
  stbFont.setBold(false);

//  lblWelcome = new QLabel(QStringLiteral("欢迎使用微码电子通用OLED屏测试系统"),this);
  lblWelcome = new QLabel(QStringLiteral("欢迎使用国兆光电通用微型OLED屏测试系统"),this);
  lblWelcome->setFont(stbFont);
  lblWelcome->setFixedWidth(450);
  ui->stbMain->addPermanentWidget(lblWelcome);

  lblInfo = new QLabel(QStringLiteral("未连接测控板"), this);
  lblInfo->setFont(stbFont);
  lblInfo->setFixedWidth(850);
  ui->stbMain->addPermanentWidget(lblInfo);

  lblConnect = new QLabel(QStringLiteral("本机IP:")+getLocalIP(), this);
  SYS_LPCAddr.setAddress(lblConnect->text());
  lblConnect->setFont(stbFont);
  lblConnect->setFixedWidth(300);
  ui->stbMain->addPermanentWidget(lblConnect);

  for(i=0; i<DSP_GPIO.count(); i++){
    ui->cmbI2C_SDA->addItem(DSP_GPIO[i].PinName);
    ui->cmbI2C_SCL->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_MOSI->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_MISO->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_SCLK->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_CS->addItem(DSP_GPIO[i].PinName);
  }
  ui->tblwOutput->setColumnWidth(0,80);
  ui->tblwOutput->setColumnWidth(1,180);
  ui->tblwOutput->setColumnWidth(2,180);

  ui->tblwInput->setColumnWidth(0,80);
  ui->tblwInput->setColumnWidth(1,180);
  ui->tblwInput->setColumnWidth(2,180);

  is_tblwOutput_Move=false;
  is_tblwInput_Move=false;
  is_txtPPS_Edit=false;
  is_tblwPPS_Edit=false;
  is_tblwPPSBit_Edit=false;
  ui->tblwPPS->setColumnWidth(0,260);
  ui->tblwPPS->setColumnWidth(2,150);
  ui->tblwPPS->setColumnWidth(3,120);
  is_tblwPPS_Init=true;
  for(int row=0; row<81; row++){
    ui->tblwPPS->item(row,0)->setTextAlignment(Qt::AlignCenter);
    ui->tblwPPS->item(row,1)->setTextAlignment(Qt::AlignCenter);
    ui->tblwPPS->item(row,2)->setTextAlignment(Qt::AlignCenter);
    QTableWidgetItem *Byte = new QTableWidgetItem("0");
    Byte->setTextAlignment(Qt::AlignCenter);
    ui->tblwPPS->setItem(row,3,Byte);
    ui->tblwPPS->item(row,0)->setFlags(ui->tblwPPS->item(row,0)->flags() & ~Qt::ItemIsEditable);
    ui->tblwPPS->item(row,1)->setFlags(ui->tblwPPS->item(row,1)->flags() & ~Qt::ItemIsEditable);
    ui->tblwPPS->item(row,2)->setFlags(ui->tblwPPS->item(row,2)->flags() & ~Qt::ItemIsEditable);
//    ui->tblwPPS->setCurrentCell(row,3);
//    QModelIndex id = ui->tblwPPS->currentIndex();
//    QWidget *w = ui->tblwPPS->indexWidget(id);
//    if(w!=nullptr) {
//      QLineEdit *lineEdit = qobject_cast<QLineEdit*>(w);
//      if (lineEdit)
//        lineEdit->setValidator(validatorLE);
//    }
  }
  is_tblwPPS_Init=false;

  is_tblwPPSBit_Init=true;
  for(int row=0; row<128; row++){
    for(int j=1; j<9; j++){
      QTableWidgetItem *Bit = new QTableWidgetItem("0");
      Bit->setTextAlignment(Qt::AlignCenter);
      ui->tblwPPSBit->setItem(row,j,Bit);
    }
    QTableWidgetItem *Byte = new QTableWidgetItem("00");
    Byte->setTextAlignment(Qt::AlignCenter);
    ui->tblwPPSBit->setItem(row,0,Byte);
  }
  is_tblwPPSBit_Init=false;

  CFG_SetDSP_Config();

  CAP_BitsMode = CAP_HEX_FMT_H08;
  CAP_firstLine = 0;
  CAP_totalLines = 0;
  CAP_visibleLines = 100;
  CAP_bytesPerLine = 32;
  connect(ui->vsbCapture, &QScrollBar::valueChanged,
          this, &MainWindow::on_vsbCapture_valueChanged);
  ui->lblCSI_Port->hide();
  ui->cmbCSI_Port->hide();

  ui->btnDebug_toLP->hide();
  ui->btnDebug_toHS->hide();
  ui->btnDebug_CRTCOn->hide();
  ui->btnDebug_CRTCOff->hide();
  ui->btnDebug_Mode_0->hide();
  ui->btnDebug_Mode_1->hide();
  ui->btnDebug_Mode_2->hide();
}

MainWindow::~MainWindow()
{
  delete ui;
  if(SYS_Socket!=nullptr){
    if(SYS_Socket->isOpen())
      SYS_Socket->close();
    delete SYS_Socket;
    SYS_Socket=nullptr;
  }
}

void MainWindow::closeEvent( QCloseEvent * event )
{
  int ret;

  SYS_questionBox->setText(QStringLiteral("您确定要结束程序运行？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    lblInfo->setText(QStringLiteral("正在结束程序运行..."));
    emit DSP_sigControl(DSP_CTL_QUIT);
    while(DSP_sstRunning){
      qApp->processEvents(QEventLoop::AllEvents, 50);
    };
    if(SYS_Socket!=nullptr){
      if(SYS_Socket->isOpen())
        SYS_Socket->close();
      delete SYS_Socket;
      SYS_Socket=nullptr;
    }
    delete SYS_informationBox;
    delete SYS_questionBox;
    delete SYS_warningBox;
    event->accept();
  }else
    event->ignore();
}

bool MainWindow::eventFilter(QObject *obj, QEvent *e)
{
  if((obj == ui->txtI2C_Reset)
   ||(obj == ui->txtI2C_Test)
   ||(obj == ui->txtI2C_Init)
   ||(obj == ui->txtI2C_Exit)
   ||(obj == ui->txtSPI_Reset)
   ||(obj == ui->txtSPI_Test)
   ||(obj == ui->txtSPI_Init)
   ||(obj == ui->txtSPI_Exit)
   ||(obj == ui->txtMIPI_Reset)
   ||(obj == ui->txtMIPI_Test)
   ||(obj == ui->txtMIPI_Init)
   ||(obj == ui->txtMIPI_Exit)
   ||(obj == ui->txtDSC_PPS))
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
  return MainWindow::eventFilter(obj, e);
}

void MainWindow::on_DSPConnected(const quint32 type)
{
  DSP_sstConnected |= BIT(type);
}

void MainWindow::on_DSPRunning(const quint32 type)
{
  DSP_sstRunning |= BIT(type);
}

void MainWindow::on_DSPQuited(const quint32 type)
{
  DSP_sstRunning &= ~BIT(type);
}

#pragma endregion } //End Base

//======== System Utility ======================================================
#pragma region SystemUtility {

void MainWindow::initHexTable()
{
  // 预计算所有字节的十六进制表示
  for (int i = 0; i < 256; ++i) {
    SYS_hexTable[i] = QString("%1%2").arg(hexChars[i >> 4]).arg(hexChars[i & 0x0F]);
  }
}

void MainWindow::tmrWait_Tick()
{
  SYS_onTime=true;
}

void MainWindow::tmrConnect_Tick()
{
  if (SYS_Socket->state() != QAbstractSocket::ConnectedState) {
    SYS_Socket->abort();  // End connection
    lblConnect->setText(QStringLiteral("连接超时"));
    ui->lblLED_Connect->setPixmap(DSP_pixGreyLed);
    ui->btnConnect->setChecked(false);
    SYS_warningBox->setText(QStringLiteral("连接超时，请重试。"));
    SYS_warningBox->exec();
    ui->btnConnect->setEnabled(true);
  }
}

void MainWindow::tmrCMD_Tick()
{
  isOvtCMD = true;
}

void MainWindow::tmrRST_Tick()
{
  LOG_Append(QStringLiteral("测控板已复位，请重新连接"));
  ui->btnConnect->setEnabled(true);
}

void MainWindow::tmrRMD_Tick()
{
  if(RMD_NetOK) {
    RMD_NetOK = false;
    OVT_RMDTick = 0;
    if(ui->lblLED_Connect->property("Color")!=Color_GN) {
      ui->lblLED_Connect->setPixmap(DSP_pixGreenLed);
      ui->lblLED_Connect->setProperty("Color",Color_GN);
    }
  } else {
    switch(OVT_RMDTick){
      case DSP_DEF_NLED_DLY:
        ui->lblLED_Connect->setPixmap(DSP_pixBlueLed);
        ui->lblLED_Connect->setProperty("Color",Color_YL);
        OVT_RMDTick++;
        break;
      case DSP_DEF_NLED_OVT:
        ui->lblLED_Connect->setPixmap(DSP_pixRedLed);
        ui->lblLED_Connect->setProperty("Color",Color_RD);
        OVT_RMDTick++;
        break;
      case DSP_DEF_NLED_OVT+1:
        break;
      default:
        OVT_RMDTick++;
        break;
    }
  }
}

quint32 MainWindow::DSP_CalcuClock()
{
  quint32 hTootle, vTootle;
  quint32 val;

  hTootle=DSP_Time.HAP+DSP_Time.HFP+DSP_Time.HBP+DSP_Time.HSW;
  vTootle=DSP_Time.VAP+DSP_Time.VFP+DSP_Time.VBP+DSP_Time.VSW;
  val = hTootle*vTootle*DSP_Time.FPS/1000;
  val+=100;
  val = (val%10)*10;               //step to 10KHz
  return(val);
}

//void MainWindow::SYS_Enable()
//{
//  ui->tabPanel->setEnabled(true);
//  ui->tabIO->setEnabled(true);
//  ui->tabI2C_SPI->setEnabled(true);
//  ui->tabMIPI->setEnabled(true);
//  ui->tabGamma->setEnabled(true);
//  ui->tabCapture->setEnabled(true);
//}

//void MainWindow::SYS_Disable()
//{
//  ui->tabPanel->setEnabled(false);
//  ui->tabIO->setEnabled(false);
//  ui->tabI2C_SPI->setEnabled(false);
//  ui->tabMIPI->setEnabled(false);
//  ui->tabGamma->setEnabled(false);
//  ui->tabCapture->setEnabled(false);
//}

#pragma endregion } //End SystemUtility

//======== DSP Config ======================================================
#pragma region GetConfig {

void MainWindow::CFG_GetDSP_Base()
{
  DSP_Base.PanelName = ui->txtPanelName->text();
  DSP_Base.ConfigPort = ui->cmbConfigPort->currentIndex();
  DSP_Base.VideoPort = ui->cmbVideoPort->currentIndex();
}

void MainWindow::CFG_GetDSP_ChipData()
{
  bool isOK;
  QTableWidget *t;
  quint8 d;
  int len,row;
  int i,j;

  len = DSP_Eeprom.DataLen/16;
  for(i=0; i<4; i++){
    t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(i));
    DSP_Eeprom.ChipData[i]="";
    for(row=0; row<len; row++){
      for(j=1;j<17;j++){
        d = t->item(row,j)->text().toUShort(&isOK, 16);
        DSP_Eeprom.ChipData[i] += QString("%1").arg(d, 2, 16, QChar('0')).toUpper();
      }
    }
  }
}

void MainWindow::CFG_GetDSP_CSI()
{
//  DSP_CSI.Status = not used in WIN
//  DSP_CSI.Port = ui->cmbCSI_Port->currentIndex();
//  DSP_CSI.Lanes = 4;
//  DSP_CSI.BusFormat = ;
}

void MainWindow::CFG_GetDSP_DSC()
{
  DSP_DSC.Enabled = ui->ckbMIPI_UseDSC->isChecked();
  DSP_DSC.SliceWidth = ui->txtDSC_SliceWidth->text().toUInt();
  DSP_DSC.SliceHeight = ui->txtDSC_SliceHeight->text().toUInt();
  DSP_DSC.Major = ui->txtDSC_Major->text().toUShort();
  DSP_DSC.Minor = ui->txtDSC_Minor->text().toUShort();
  DSP_DSC.PPS = ui->txtDSC_PPS->toPlainText();
}

void MainWindow::CFG_GetDSP_DSI()
{
  DSP_DSI.Enabled = ui->ckbMIPI_Enable->isChecked();
  DSP_DSI.PortSwap = ui->ckbMIPI_PortSwap->isChecked();
  DSP_DSI.Port = ui->cmbMIPI_Port->currentIndex();
  DSP_DSI.Lanes = ui->cmbMIPI_Lanes->currentIndex();
  DSP_DSI.BusFormat = ui->cmbMIPI_BusFormat->currentIndex();
  DSP_DSI.BusMode=0;
  for(int i=0; i<MIPI_DSI_MODE_NUM; i++){
    if(this->findChild<QCheckBox *>("ckbMIPI_Mode"+QString::number(i))->isChecked())
      DSP_DSI.BusMode|=BIT(i);
  }
  DSP_DSI.LaneRate = ui->txtMIPI_LaneRate->text().toUInt();
  DSP_DSI.Reset = ui->txtMIPI_Reset->toPlainText();
  DSP_DSI.Init = ui->txtMIPI_Init->toPlainText();
  DSP_DSI.Exit = ui->txtMIPI_Exit->toPlainText();
  DSP_DSI.Test = ui->txtMIPI_Test->toPlainText();
}

void MainWindow::CFG_GetDSP_Gamma()
{
  QString s,name;
  int i;

  switch(DSP_Gamma.Type){
    case GMA_TYP_18P:
      name = "LE18_";
      break;
    case GMA_TYP_25O:
      name = "LE25O_";
      break;
    case GMA_TYP_25N:
      name = "LE25N_";
      break;
  }
  DSP_Gamma.Rexp=this->findChild<QLineEdit *>(name+"RR0")->text().toDouble();
  DSP_Gamma.Gexp=this->findChild<QLineEdit *>(name+"RG0")->text().toDouble();
  DSP_Gamma.Bexp=this->findChild<QLineEdit *>(name+"RB0")->text().toDouble();
  DSP_Gamma.RegR = "";
  DSP_Gamma.RegG = "";
  DSP_Gamma.RegB = "";
  for(i=0;i<DSP_Gamma.Len;i++){
    s = this->findChild<QLineEdit *>(name+"LR"+QString::number(i))->text().remove(' ');
    if(s=="")
      s="0000";
    DSP_Gamma.RegR += s + " ";
    s = this->findChild<QLineEdit *>(name+"LG"+QString::number(i))->text().remove(' ');
    if(s=="")
      s="0000";
    DSP_Gamma.RegG += s + " ";
    s = this->findChild<QLineEdit *>(name+"LB"+QString::number(i))->text().remove(' ');
    if(s=="")
      s="0000";
    DSP_Gamma.RegB += s + " ";
  }
}

void MainWindow::CFG_GetDSP_I2C()
{
  bool isOK;
  DSP_I2C.Enabled = ui->ckbI2C_Enable->isChecked();
  DSP_I2C.TENAddr = ui->cmbI2C_AddressMode->currentIndex();
  DSP_I2C.Port = ui->cmbI2C_Port->currentIndex();
  DSP_I2C.SDA = DSP_GPIO[ui->cmbI2C_SDA->currentIndex()].PinID;
  DSP_I2C.SCL = DSP_GPIO[ui->cmbI2C_SCL->currentIndex()].PinID;
  DSP_I2C.DevAddr = ui->txtI2C_DevAddress->text().toUShort(&isOK,16);
  DSP_I2C.Speed = ui->cmbI2C_Speed->currentText().toUShort();
  DSP_I2C.Reset = ui->txtI2C_Reset->toPlainText();
  DSP_I2C.Init = ui->txtI2C_Init->toPlainText();
  DSP_I2C.Exit = ui->txtI2C_Exit->toPlainText();
  DSP_I2C.Test = ui->txtI2C_Test->toPlainText();
}

void MainWindow::CFG_GetDSP_Input()
{
  _DSP_INPUT *p = new _DSP_INPUT;
  DSP_Input.clear();
  for(int i=0; i<ui->tblwInput->rowCount(); i++){
    p->PinID = ui->tblwInput->item(i,4)->text().toUShort();
    p->Level = PIO_LVL_NUL;
    DSP_Input.append(*p);
  }
}

void MainWindow::CFG_GetDSP_Output()
{
  _DSP_OUTPUT *p = new _DSP_OUTPUT;
  DSP_Output.clear();
  for(int i=0; i<ui->tblwOutput->rowCount(); i++){
    if(ui->tblwOutput->item(i,3)->text()=="H")
      p->Level = PIO_LVL_HGH;
    else
      p->Level = PIO_LVL_LOW;
    p->Delay = ui->tblwOutput->item(i,4)->text().toUShort();
    p->PinID = ui->tblwOutput->item(i,5)->text().toUShort();
    DSP_Output.append(*p);
  }
}

void MainWindow::CFG_GetDSP_Panel()
{
  DSP_Panel.ResetDelay = ui->sbxResetDelay->value();
  DSP_Panel.EnableDelay = ui->sbxEnableDelay->value();
  DSP_Panel.PrepareDelay = ui->sbxPrepareDelay->value();
  DSP_Panel.InitDelay = ui->sbxInitDelay->value();
  DSP_Panel.UnprepareDelay = ui->sbxUnprepareDelay->value();
  DSP_Panel.DisableDelay = ui->sbxDisableDelay->value();
}

void MainWindow::CFG_GetDSP_PHY()
{
  DSI_PHY.CNTL = ui->cmbMIPI_CNTL->currentIndex();
  DSI_PHY.VBG = ui->cmbMIPI_VBG->currentIndex();
  DSI_PHY.BGRV = ui->cmbMIPI_BGRV->currentIndex();
  DSI_PHY.LADDER = ui->cmbMIPI_LADDER->currentIndex();
  DSI_PHY.R325M = ui->cmbMIPI_325M->currentIndex();
  DSI_PHY.RLP400 = ui->cmbMIPI_LP400->currentIndex();
  DSI_PHY.R400M = ui->cmbMIPI_400M->currentIndex();
  DSI_PHY.R645M = ui->cmbMIPI_645M->currentIndex();
  DSI_PHY.CAP = 0;
  DSI_PHY.VOUT = 0;
  DSI_PHY.UPR = ui->cmbMIPI_DRU0->currentIndex();
  DSI_PHY.DNR = ui->cmbMIPI_DRD0->currentIndex();
  DSI_PHY.CRU = ui->cmbMIPI_CRU->currentIndex();
  DSI_PHY.CRD = ui->cmbMIPI_CRD->currentIndex();
  DSI_PHY.DRU0 = ui->cmbMIPI_DRU0->currentIndex();
  DSI_PHY.DRD0 = ui->cmbMIPI_DRD0->currentIndex();
  DSI_PHY.DRU1 = ui->cmbMIPI_DRU1->currentIndex();
  DSI_PHY.DRD1 = ui->cmbMIPI_DRD1->currentIndex();
  DSI_PHY.DRU2 = ui->cmbMIPI_DRU2->currentIndex();
  DSI_PHY.DRD2 = ui->cmbMIPI_DRD2->currentIndex();
  DSI_PHY.DRU3 = ui->cmbMIPI_DRU3->currentIndex();
  DSI_PHY.DRD3 = ui->cmbMIPI_DRD3->currentIndex();
  DSI_PHY.LPX = ui->txtMIPI_LPX->text().toUShort();
  DSI_PHY.ZERO = ui->txtMIPI_ZERO->text().toUShort();
  DSI_PHY.PREPARE = ui->txtMIPI_PREPARE->text().toUShort();
  DSI_PHY.TRAIL = ui->txtMIPI_TRAIL->text().toUShort();
  DSI_PHY.POST = ui->txtMIPI_POST->text().toUShort();
  DSI_PHY.EXIT = ui->txtMIPI_HSEXIT->text().toUShort();
}

void MainWindow::CFG_GetDSP_Play()
{
  DSP_Play.Loop = ui->ckbPlayLoop->isChecked();
  if(ui->rbtnVideo->isChecked())
    DSP_Play.Mode = PLY_MOD_VID;
  else if(ui->rbtnHDMI->isChecked())
    DSP_Play.Mode = PLY_MOD_HDM;
  else
    DSP_Play.Mode = PLY_MOD_IMG;
//  DSP_Play.ImageName = by btnPlayPicture
//  DSP_Play.VideoName = by btnPlayVideo
}

void MainWindow::CFG_GetDSP_QSPI()
{
  bool isOK;

  DSP_QSPI.SCLK = DSP_GPIO[ui->cmbSPI_SCLK->currentIndex()].PinID;
  DSP_QSPI.CS = DSP_GPIO[ui->cmbSPI_CS->currentIndex()].PinID;
  DSP_QSPI.PixelFormat = ui->cmbPixelFormat->currentIndex();
  DSP_QSPI.ColorOrder = ui->cmbColorOrder->currentIndex();
  DSP_QSPI.GreyBright = ui->sbxGreyBright->value();
  DSP_QSPI.GreyContrast = ui->sbxGreyContrast->value();
  DSP_QSPI.FrameStart = ui->txtFrameStart->text().toUShort(&isOK,16);
  DSP_QSPI.LineStart = ui->txtLineStart->text().toUShort(&isOK,16);
  DSP_QSPI.LineHide = ui->txtLineHide->text().toUShort(&isOK,16);
}

void MainWindow::CFG_GetDSP_SPI()
{
  DSP_SPI.Enabled = ui->ckbSPI_Enable->isChecked();
  DSP_SPI.Port = ui->cmbSPI_Port->currentIndex();
  DSP_SPI.MOSI = DSP_GPIO[ui->cmbSPI_MOSI->currentIndex()].PinID;
  DSP_SPI.MISO = DSP_GPIO[ui->cmbSPI_MISO->currentIndex()].PinID;
  DSP_SPI.SCLK = DSP_GPIO[ui->cmbSPI_SCLK->currentIndex()].PinID;
  DSP_SPI.CS = DSP_GPIO[ui->cmbSPI_CS->currentIndex()].PinID;
  DSP_SPI.Width = ui->cmbSPI_Width->currentIndex();
  DSP_SPI.LSB = ui->cmbSPI_BitOrder->currentIndex();
  DSP_SPI.Endian = ui->cmbSPI_WordOrder->currentIndex();
  if(ui->cmbSPI_Speed->currentText()==QStringLiteral("自定义"))
    DSP_SPI.Speed = ui->txtSPI_Speed->text().toUInt();
  else
    DSP_SPI.Speed = ui->cmbSPI_Speed->currentText().toUInt();
//  DSP_SPI.Protocol = ;
//  DSP_SPI.Speed = ;
//  DSP_SPI.Delay = ;
  DSP_SPI.Mode = ui->cmbSPI_ClockMode->currentIndex();
  DSP_SPI.Reset = ui->txtSPI_Reset->toPlainText();
  DSP_SPI.Init = ui->txtSPI_Init->toPlainText();
  DSP_SPI.Exit = ui->txtSPI_Exit->toPlainText();
  DSP_SPI.Test = ui->txtSPI_Test->toPlainText();
}

void MainWindow::CFG_GetDSP_Time()
{
  DSP_Time.HAP = ui->sbxHActive->value();
  DSP_Time.VAP = ui->sbxVActive->value();
  DSP_Time.HFP = ui->sbxHFPorch->value();
  DSP_Time.HBP = ui->sbxHBPorch->value();
  DSP_Time.HSW = ui->sbxHsyncLen->value();
  DSP_Time.VFP = ui->sbxVFPorch->value();
  DSP_Time.VBP = ui->sbxVBPorch->value();
  DSP_Time.VSW = ui->sbxVsyncLen->value();
  DSP_Time.PCLK = ui->txtPCLK->text().toUInt();
  DSP_Time.FPS = ui->sbxFPS->value();
  DSP_Time.HSA = ui->cmbHSActive->currentIndex();
  DSP_Time.VSA = ui->cmbVSActive->currentIndex();
  DSP_Time.DEA = ui->cmbDEActive->currentIndex();
  DSP_Time.PCA = ui->cmbPCActive->currentIndex();
}

void MainWindow::CFG_GetDSP_Config()
{
  CFG_GetDSP_Base();
  CFG_GetDSP_ChipData();
  CFG_GetDSP_CSI();  
  CFG_GetDSP_DSC();
  CFG_GetDSP_DSI();
  CFG_GetDSP_Gamma();
  CFG_GetDSP_I2C();
  CFG_GetDSP_Input();
  CFG_GetDSP_Output();
  CFG_GetDSP_Panel();
  CFG_GetDSP_PHY();
  CFG_GetDSP_Play();
  CFG_GetDSP_QSPI();
  CFG_GetDSP_SPI();
  CFG_GetDSP_Time();
}

#pragma endregion } //GetConfig

#pragma region SetConfig {

void MainWindow::CFG_SetDSP_Base()
{
  ui->cmbConfigPort->setCurrentIndex(DSP_Base.ConfigPort);
  ui->cmbVideoPort->setCurrentIndex(DSP_Base.VideoPort);
  ui->txtPanelName->setText(DSP_Base.PanelName);
}

void MainWindow::CFG_SetDSP_CSI()
{
  ui->ckbMIPI_UseDSC->setChecked(DSP_DSC.Enabled);
  ui->txtDSC_SliceWidth->setText(QString::number(DSP_DSC.SliceWidth));
  ui->txtDSC_SliceHeight->setText(QString::number(DSP_DSC.SliceHeight));
  ui->txtDSC_Major->setText(QString::number(DSP_DSC.Major));
  ui->txtDSC_Minor->setText(QString::number(DSP_DSC.Minor));
}

void MainWindow::CFG_SetDSP_ChipData()
{
  QTableWidget *t;
  QString s;
  int len,row;
  int i,j;

  if(DSP_Eeprom.DataLen != ui->tblwChip_0->rowCount()){
    switch(DSP_Eeprom.DataLen){
      case 128:
        len = 8;
        break;
      case 160:
        len = 10;
        break;
    }

    int h = 25*(len+1);                                      //25*row+5
    ui->sawcChip->setGeometry(0,0,1197,(h+5)*4+20);
    for(i=0;i<4;i++){
      t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(i));
      t->setColumnWidth(0,100);
      t->setRowCount(len);
      t->setGeometry(0,(h+5)*i,1190,h);
      QString headerStyle = "QHeaderView::section { background-color: rgb(220,220,220); }";
      t->horizontalHeader()->setStyleSheet(headerStyle);
      for(int row=0; row<len; row++){
        for(int j=1; j<17; j++){
          QTableWidgetItem *Byte = new QTableWidgetItem("00");
          Byte->setTextAlignment(Qt::AlignCenter);
          t->setItem(row,j,Byte);
        }
        QTableWidgetItem *Addr = new QTableWidgetItem(QString::number(row)+"X_0"+QString::number(i));
        Addr->setBackground(QBrush(QColor(220, 220, 220)));
        Addr->setTextAlignment(Qt::AlignCenter);
        t->setItem(row,0,Addr);
      }
    }
  }

  for(i=0;i<4;i++){
    t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(i));
    len = DSP_Eeprom.ChipData[i].count();
    row = 0;
    while(len>0){
      for(j=1;j<17;j++){
        s = DSP_Eeprom.ChipData[i].mid((row*16+j-1)<<1, 2);
        t->item(row,j)->setText(s);
        t->item(row,j)->setBackground(QBrush());
      }
      row++;
      len-=32;
    }
  }
}

void MainWindow::CFG_SetDSP_DSC()
{
  ui->ckbMIPI_UseDSC->setChecked(DSP_DSC.Enabled);
  ui->txtDSC_SliceWidth->setText(QString::number(DSP_DSC.SliceWidth));
  ui->txtDSC_SliceHeight->setText(QString::number(DSP_DSC.SliceHeight));
  ui->txtDSC_Major->setText(QString::number(DSP_DSC.Major));
  ui->txtDSC_Minor->setText(QString::number(DSP_DSC.Minor));
  ui->txtDSC_PPS->setPlainText(DSP_DSC.PPS);
}

void MainWindow::CFG_SetDSP_DSI()
{
  ui->ckbMIPI_Enable->setChecked(DSP_DSI.Enabled);
  ui->ckbMIPI_PortSwap->setEnabled(DSP_DSI.PortSwap);
  ui->cmbMIPI_Port->setCurrentIndex(DSP_DSI.Port);
  ui->cmbMIPI_Lanes->setCurrentIndex(DSP_DSI.Lanes);
  ui->cmbMIPI_BusFormat->setCurrentIndex(DSP_DSI.BusFormat);
  for(int i=0; i<MIPI_DSI_MODE_NUM; i++){
    if(DSP_DSI.BusMode&BIT(i))
      this->findChild<QCheckBox *>("ckbMIPI_Mode"+QString::number(i))->setChecked(true);
    else
      this->findChild<QCheckBox *>("ckbMIPI_Mode"+QString::number(i))->setChecked(false);
  }
  ui->txtMIPI_LaneRate->setText(QString::number(DSP_DSI.LaneRate));
  ui->txtMIPI_Reset->setPlainText(DSP_DSI.Reset);
  ui->txtMIPI_Init->setPlainText(DSP_DSI.Init);
  ui->txtMIPI_Exit->setPlainText(DSP_DSI.Exit);
  ui->txtMIPI_Test->setPlainText(DSP_DSI.Test);
}

void MainWindow::CFG_SetDSP_Gamma()
{
  QString name;
  int i;
  QStringList listR,listG,listB;

  listR = DSP_Gamma.RegR.split(' ');
  listG = DSP_Gamma.RegG.split(' ');
  listB = DSP_Gamma.RegB.split(' ');
  switch(DSP_Gamma.Type){
    case GMA_TYP_18P:
      name = "LE18_";
      break;
    case GMA_TYP_25O:
      name = "LE25O_";
      break;
    case GMA_TYP_25N:
      name = "LE25N_";
      break;
  }
  this->findChild<QLineEdit *>(name+"RR0")->setText(QString::number(DSP_Gamma.Rexp,'f',2));
  this->findChild<QLineEdit *>(name+"RG0")->setText(QString::number(DSP_Gamma.Gexp,'f',2));
  this->findChild<QLineEdit *>(name+"RB0")->setText(QString::number(DSP_Gamma.Bexp,'f',2));
  for(i=0;i<DSP_Gamma.Len;i++){
    if((i<listR.count())&&(listR[i]!=""))
      this->findChild<QLineEdit *>(name+"LR"+QString::number(i))->setText(listR[i]);
    else
      this->findChild<QLineEdit *>(name+"LR"+QString::number(i))->setText("0000");
    if((i<listG.count())&&(listG[i]!=""))
      this->findChild<QLineEdit *>(name+"LG"+QString::number(i))->setText(listG[i]);
    else
      this->findChild<QLineEdit *>(name+"LG"+QString::number(i))->setText("0000");
    if((i<listB.count())&&(listB[i]!=""))
      this->findChild<QLineEdit *>(name+"LB"+QString::number(i))->setText(listB[i]);
    else
      this->findChild<QLineEdit *>(name+"LB"+QString::number(i))->setText("0000");
  }
//  ui->tabGamma->setCurrentIndex(DSP_Gamma.Type);
//  on_btnGammaLtoR_clicked();
}

void MainWindow::CFG_SetDSP_I2C()
{
  ui->ckbI2C_Enable->setChecked(DSP_I2C.Enabled);
  ui->cmbI2C_AddressMode->setCurrentIndex(DSP_I2C.TENAddr);
  if(ui->cmbI2C_Port->currentIndex()==DSP_I2C.Port){
    for(int i=0; i<DSP_GPIO.count(); i++){
      if(DSP_I2C.SDA == DSP_GPIO[i].PinID){
        ui->cmbI2C_SDA->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
      if(DSP_I2C.SCL == DSP_GPIO[i].PinID){
        ui->cmbI2C_SCL->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
    }
  }else
    ui->cmbI2C_Port->setCurrentIndex(DSP_I2C.Port);
  ui->txtI2C_DevAddress->setText(QString::number(DSP_I2C.DevAddr,16));
  ui->cmbI2C_Speed->setCurrentText(QString::number(DSP_I2C.Speed));
  ui->txtI2C_Reset->setPlainText(DSP_I2C.Reset);
  ui->txtI2C_Init->setPlainText(DSP_I2C.Init);
  ui->txtI2C_Exit->setPlainText(DSP_I2C.Exit);
  ui->txtI2C_Test->setPlainText(DSP_I2C.Test);
}

void MainWindow::CFG_SetDSP_Input()
{
  int i, row =0;

  while (ui->tblwInput->rowCount()>0)
    ui->tblwInput->removeRow(0);
  for(const _DSP_INPUT &pin : DSP_Input){
    ui->tblwInput->insertRow(row);
    for(i=0; i<DSP_GPIO.count(); i++){
      if(pin.PinID == DSP_GPIO[i].PinID)
        break;
    }
    ui->tblwInput->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
    ui->tblwInput->setItem(row, 1, new QTableWidgetItem(DSP_GPIO[i].PinName));
    ui->tblwInput->setItem(row, 2, new QTableWidgetItem(DSP_GPIO[i].UserName));
    ui->tblwInput->setItem(row, 3, new QTableWidgetItem(""));
    ui->tblwInput->setItem(row, 4, new QTableWidgetItem(QString::number(pin.PinID)));
    for(i=0; i<5; i++){
      ui->tblwInput->item(row,i)->setTextAlignment(Qt::AlignCenter);
      if(i!=2)
        ui->tblwInput->item(row,i)->setFlags(ui->tblwInput->item(row,i)->flags() & ~Qt::ItemIsEditable);
    }
    row++;
  }
}

void MainWindow::CFG_SetDSP_Output()
{
  int i, row =0;

  while (ui->tblwOutput->rowCount()>0)
    ui->tblwOutput->removeRow(0);
  DSP_OutputPin.clear();
  for (const _DSP_OUTPUT &pin : DSP_Output) {
    ui->tblwOutput->insertRow(row);
    for(i=0; i<DSP_GPIO.count(); i++){
      if(pin.PinID == DSP_GPIO[i].PinID)
        break;
    }
    ui->tblwOutput->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
    ui->tblwOutput->setItem(row, 1, new QTableWidgetItem(DSP_GPIO[i].PinName));
    ui->tblwOutput->setItem(row, 2, new QTableWidgetItem(DSP_GPIO[i].UserName));
    switch(DSP_Output[row].Level){
      case PIO_LVL_HGH:
        ui->tblwOutput->setItem(row, 3, new QTableWidgetItem("H"));
        break;
      case PIO_LVL_LOW:
        ui->tblwOutput->setItem(row, 3, new QTableWidgetItem("L"));
        break;
    }
    ui->tblwOutput->setItem(row, 4, new QTableWidgetItem(QString::number(DSP_Output[row].Delay)));
    ui->tblwOutput->setItem(row, 5, new QTableWidgetItem(QString::number(pin.PinID)));
    for(int i=0; i<6; i++){
      ui->tblwOutput->item(row,i)->setTextAlignment(Qt::AlignCenter);
      if(i==0||i==1||i==5)
        ui->tblwOutput->item(row,i)->setFlags(ui->tblwOutput->item(row,i)->flags() & ~Qt::ItemIsEditable);
    }
    if(DSP_OutputPin.indexOf(pin.PinID)==-1){
      DSP_OutputPin.append(pin.PinID);
      if(DSP_OutputPin.size()<9){
        this->findChild<QLabel *>("lblLED_Output_"+QString::number(DSP_OutputPin.size()-1))->setEnabled(true);
      }
    }
    row++;
  }
}

void MainWindow::CFG_SetDSP_Panel()
{
  ui->sbxResetDelay->setValue(DSP_Panel.ResetDelay);
  ui->sbxEnableDelay->setValue(DSP_Panel.EnableDelay);
  ui->sbxPrepareDelay->setValue(DSP_Panel.PrepareDelay);
  ui->sbxInitDelay->setValue(DSP_Panel.InitDelay);
  ui->sbxUnprepareDelay->setValue(DSP_Panel.UnprepareDelay);
  ui->sbxDisableDelay->setValue(DSP_Panel.DisableDelay);
}

void MainWindow::CFG_SetDSP_PHY()
{
  ui->cmbMIPI_CNTL->setCurrentIndex(DSI_PHY.CNTL);
  ui->cmbMIPI_VBG->setCurrentIndex(DSI_PHY.VBG);
  ui->cmbMIPI_BGRV->setCurrentIndex(DSI_PHY.BGRV);
  ui->cmbMIPI_LADDER->setCurrentIndex(DSI_PHY.LADDER);
  ui->cmbMIPI_325M->setCurrentIndex(DSI_PHY.R325M);
  ui->cmbMIPI_LP400->setCurrentIndex(DSI_PHY.RLP400);
  ui->cmbMIPI_400M->setCurrentIndex(DSI_PHY.R400M);
  ui->cmbMIPI_645M->setCurrentIndex(DSI_PHY.R645M);
  ui->cmbMIPI_DRU0->setCurrentIndex(DSI_PHY.UPR);
  ui->cmbMIPI_DRD0->setCurrentIndex(DSI_PHY.DNR);
  ui->cmbMIPI_CRU->setCurrentIndex(DSI_PHY.CRU);
  ui->cmbMIPI_CRD->setCurrentIndex(DSI_PHY.CRD);
  ui->cmbMIPI_DRU0->setCurrentIndex(DSI_PHY.DRU0);
  ui->cmbMIPI_DRD0->setCurrentIndex(DSI_PHY.DRD0);
  ui->cmbMIPI_DRU1->setCurrentIndex(DSI_PHY.DRU1);
  ui->cmbMIPI_DRD1->setCurrentIndex(DSI_PHY.DRD1);
  ui->cmbMIPI_DRU2->setCurrentIndex(DSI_PHY.DRU2);
  ui->cmbMIPI_DRD2->setCurrentIndex(DSI_PHY.DRD2);
  ui->cmbMIPI_DRU3->setCurrentIndex(DSI_PHY.DRU3);
  ui->cmbMIPI_DRD3->setCurrentIndex(DSI_PHY.DRD3);
  ui->txtMIPI_LPX->setText(QString::number(DSI_PHY.LPX));
  ui->txtMIPI_ZERO->setText(QString::number(DSI_PHY.ZERO));
  ui->txtMIPI_PREPARE->setText(QString::number(DSI_PHY.PREPARE));
  ui->txtMIPI_TRAIL->setText(QString::number(DSI_PHY.TRAIL));
  ui->txtMIPI_POST->setText(QString::number(DSI_PHY.POST));
  ui->txtMIPI_HSEXIT->setText(QString::number(DSI_PHY.EXIT));
}

void MainWindow::CFG_SetDSP_Play()
{
  ui->ckbPlayLoop->setChecked(DSP_Play.Loop);
  switch(DSP_Play.Mode){
    case PLY_MOD_VID:
      ui->rbtnVideo->setChecked(true);
      break;
    case PLY_MOD_HDM:
      ui->rbtnHDMI->setChecked(true);
      break;
    default:  //PLY_MOD_IMG
      ui->rbtnPicture->setChecked(true);
      break;
  }
}

void MainWindow::CFG_SetDSP_QSPI()
{
  int i;

  if(ui->cmbVideoPort->currentIndex()==DSP_VOP_QSPI){
    ui->cmbSPI_Port->setCurrentIndex(2);
    for(int i=0; i<DSP_GPIO.count(); i++){
      if(DSP_QSPI.SCLK == DSP_GPIO[i].PinID){
        ui->cmbSPI_SCLK->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
      if(DSP_QSPI.CS == DSP_GPIO[i].PinID){
        ui->cmbSPI_CS->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
    }
  }
  ui->cmbPixelFormat->setCurrentIndex(DSP_QSPI.PixelFormat);
  ui->cmbColorOrder->setCurrentIndex(DSP_QSPI.ColorOrder);
  ui->sbxGreyBright->setValue(DSP_QSPI.GreyBright);
  ui->sbxGreyContrast->setValue(DSP_QSPI.GreyContrast);
  ui->txtFrameStart->setText(QString("%1")
                             .arg(DSP_QSPI.FrameStart,
                             4, 16, QChar('0')).toUpper());
  ui->txtLineStart->setText(QString("%1")
                            .arg(DSP_QSPI.LineStart,
                            4, 16, QChar('0')).toUpper());
  ui->txtLineHide->setText(QString("%1")
                           .arg(DSP_QSPI.LineHide,
                           4, 16, QChar('0')).toUpper());

}

void MainWindow::CFG_SetDSP_SPI()
{
  int i;

  ui->ckbSPI_Enable->setChecked(DSP_SPI.Enabled);
  if(ui->cmbSPI_Port->currentIndex()==DSP_SPI.Port){
    for(int i=0; i<DSP_GPIO.count(); i++){
      if(DSP_SPI.MOSI == DSP_GPIO[i].PinID){
        ui->cmbSPI_MOSI->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
      if(DSP_SPI.MISO == DSP_GPIO[i].PinID){
        ui->cmbSPI_MISO->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
      if(DSP_SPI.SCLK == DSP_GPIO[i].PinID){
        ui->cmbSPI_SCLK->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
      if(DSP_SPI.CS == DSP_GPIO[i].PinID){
        ui->cmbSPI_CS->setCurrentIndex(i);
        DSP_GPIO[i].Used = true;
      }
    }
  }else
    ui->cmbSPI_Port->setCurrentIndex(DSP_SPI.Port);
  for(i=0;i<ui->cmbSPI_Speed->count();i++){
    if(ui->cmbSPI_Speed->itemText(i)==QString::number(DSP_SPI.Speed)){
      ui->cmbSPI_Speed->setCurrentIndex(i);
      ui->txtSPI_Speed->setText("");
      break;
    }
  }
  if(i == ui->cmbSPI_Speed->count()){
    ui->cmbSPI_Speed->setCurrentText(QStringLiteral("自定义"));
    ui->txtSPI_Speed->setText(QString::number(DSP_SPI.Speed));
  }
  ui->txtSPI_Reset->setPlainText(DSP_SPI.Reset);
  ui->txtSPI_Init->setPlainText(DSP_SPI.Init);
  ui->txtSPI_Exit->setPlainText(DSP_SPI.Exit);
  ui->txtSPI_Test->setPlainText(DSP_SPI.Test);
}

void MainWindow::CFG_SetDSP_Time()
{
  ui->sbxHActive->setValue(DSP_Time.HAP);
  ui->sbxVActive->setValue(DSP_Time.VAP);
  ui->sbxHFPorch->setValue(DSP_Time.HFP);
  ui->sbxHBPorch->setValue(DSP_Time.HBP);
  ui->sbxHsyncLen->setValue(DSP_Time.HSW);
  ui->sbxVFPorch->setValue(DSP_Time.VFP);
  ui->sbxVBPorch->setValue(DSP_Time.VBP);
  ui->sbxVsyncLen->setValue(DSP_Time.VSW);
  ui->txtPCLK->setText(QString::number(DSP_Time.PCLK));
  ui->sbxFPS->setValue(DSP_Time.FPS);
  ui->cmbHSActive->setCurrentIndex(!!DSP_Time.HSA);
  ui->cmbVSActive->setCurrentIndex(!!DSP_Time.VSA);
  ui->cmbDEActive->setCurrentIndex(!!DSP_Time.DEA);
  ui->cmbPCActive->setCurrentIndex(!!DSP_Time.PCA);
}

void MainWindow::CFG_SetDSP_Config()
{
  CFG_SetDSP_Base();
  CFG_SetDSP_ChipData();
  CFG_SetDSP_CSI();
  CFG_SetDSP_DSC();
  CFG_SetDSP_DSI();
  CFG_SetDSP_Gamma();
  CFG_SetDSP_I2C();
  CFG_SetDSP_Input();
  CFG_SetDSP_Output();
  CFG_SetDSP_Panel();
  CFG_SetDSP_PHY();
  CFG_SetDSP_Play();
  CFG_SetDSP_QSPI();
  CFG_SetDSP_SPI();
  CFG_SetDSP_Time();
}

#pragma endregion } //SetConfig

//======== Net Process ============================================================
#pragma region Net {

QString MainWindow::getLocalIP()
{
  QString hostName=QHostInfo::localHostName();                                 //本地主机名
  QHostInfo   hostInfo=QHostInfo::fromName(hostName);
  QString   localIP="";
  QList<QHostAddress> addrList=hostInfo.addresses();                           //可能有个地址

  if (!addrList.isEmpty())
  {
    for (int i=0;i<addrList.count();i++)
    {
      QHostAddress host=addrList.at(i);
      if (QAbstractSocket::IPv4Protocol==host.protocol())
      {
        localIP=host.toString();
        break;
      }
    }
  }
  return localIP;
}

void MainWindow::on_TCPConnected()
{
  WORD_BYTE tmpI;
  uchar SndBuf[14];
  QDateTime cnTime;
  qint32 ret;

  tmrConnect->stop();
  LOG_Append(QStringLiteral("测控板已连接"));
  ui->lblLED_Connect->setPixmap(DSP_pixGreenLed);
  lblConnect->setText(QStringLiteral("已连接测控板"));
  if(!SYS_SyncRTC){
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=8;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_SET_RTC;
    cnTime = QDateTime::currentDateTime();
    tmpI.W = cnTime.date().year();
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SndBuf[NMC_SND_ARG+2]=cnTime.date().month();
    SndBuf[NMC_SND_ARG+3]=cnTime.date().day();
    SndBuf[NMC_SND_ARG+4]=cnTime.time().hour();
    SndBuf[NMC_SND_ARG+5]=cnTime.time().minute();
    SndBuf[NMC_SND_ARG+6]=cnTime.time().second();
    tmpI.W=CRC_CalcuStr((uchar *)&SndBuf[NMC_SND_CMD],8);
    SndBuf[NMC_SND_ARG+7]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+8]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf, sizeof(SndBuf));
    LOG_Append(QStringLiteral("同步测控板实时时钟指令已发送"));
    ret = TCP_WaitOK();
    if(!ret){
      SYS_SyncRTC = true;
      LOG_Append(QStringLiteral("测控板实时时钟已与PC机同步"));
    }else{
      LOG_Append(QStringLiteral("未能同步测控板实时时钟，请重新连接"));
      return;
    }
  }
  ui->btnConnect->setEnabled(true);
  ui->btnConfig->setEnabled(true);
  ui->btnReset->setEnabled(true);
  ui->btnAutoTest->setEnabled(true);                                 //may be after Config
  if(DSP_Base.AutoConfig&&(ui->txtPanelName->text()!=""))
    on_btnConfig_clicked();                                          //ckbAutoConfig.isChecked()
}

void MainWindow::on_TCPDisconnected()
{
  int i;

  LOG_Append(QStringLiteral("与测控板的连接已断开"));
  lblConnect->setText(QStringLiteral("未连接测控板"));
  isInited=false;
  ui->btnConnect->setChecked(false);
  ui->btnConfig->setEnabled(false);
  ui->btnPower->setChecked(false);
  ui->btnPower->setEnabled(false);
  ui->btnInit->setEnabled(false);
  ui->btnReset->setEnabled(false);
  ui->btnAutoTest->setEnabled(false);
  ui->btnShow->setChecked(false);
  ui->btnShow->setEnabled(false);
  ui->btnBIST->setChecked(false);
  ui->btnBIST->setEnabled(false);
  ui->btnPlayPicture->setEnabled(false);
  ui->btnPlayVideo->setEnabled(false);
  ui->btnPlay->setEnabled(false);
  ui->btnStopPlay->setEnabled(false);
  ui->ckbPlayLoop->setEnabled(false);
  ui->rbtnPicture->setEnabled(false);
  ui->rbtnVideo->setEnabled(false);
  ui->rbtnHDMI->setEnabled(false);
  ui->btnMIPI_Read->setEnabled(false);
  for(i=0;i<8;i++){
    this->findChild<QLabel *>("lblLED_Input_"+QString::number(i))->setPixmap(DSP_pixGreyLed);
    this->findChild<QLabel *>("lblLED_Output_"+QString::number(i))->setPixmap(DSP_pixGreyLed);
  }
  ui->lblLED_Connect->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Config->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Reset->setPixmap(DSP_pixGreyLed);
  ui->lblLED_AutoTest->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
  ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
  ui->btnConnect->setEnabled(true);
}

void MainWindow::on_TCPError(QAbstractSocket::SocketError error)
{
  Q_UNUSED(error)

  LOG_Append(QStringLiteral("网络故障"));
  SYS_warningBox->setText(QStringLiteral("网络发生错误!") + SYS_Socket->errorString());
  SYS_warningBox->exec();
  ui->lblLED_Connect->setPixmap(DSP_pixRedLed);
}

qint32 MainWindow::TCP_WaitOK()
{
  QByteArray rcvDat;
  WORD_BYTE tmpI;
  qint32 len,ret = -1;

  if(SYS_Socket->waitForReadyRead(NMC_OVT_RCV)){
    SYS_RcvBuf.clear();
    SYS_RcvBuf = SYS_Socket->readAll();
    ret = SYS_RcvBuf.indexOf("\x7E\x7F");
    if(ret!=-1){
      SYS_RcvBuf.remove(0,ret);
      tmpI.WB.L=SYS_RcvBuf[NMC_RCV_LNL];
      tmpI.WB.H=SYS_RcvBuf[NMC_RCV_LNH];
      len=tmpI.W;
      rcvDat = SYS_RcvBuf.mid(NMC_RCV_CLS, len);
      tmpI.WB.L=SYS_RcvBuf[len+4];
      tmpI.WB.H=SYS_RcvBuf[len+5];
      if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len)){
        if(SYS_RcvBuf.indexOf("OK")){
          LOG_Append(QStringLiteral("指令已执行"));
          ret = 0;
        }else if(SYS_RcvBuf.indexOf("DIS")){
          LOG_Append(QStringLiteral("指令不支持"));
          SYS_warningBox->setText(QStringLiteral("指令不支持"));
          SYS_warningBox->exec();
        }else if(SYS_RcvBuf.indexOf("ERR")){
          LOG_Append(QStringLiteral("指令错误"));
          SYS_warningBox->setText(QStringLiteral("指令错误，请检查"));
          SYS_warningBox->exec();
        }else{
          SYS_warningBox->setText(QStringLiteral("发生未知错误"));
          SYS_warningBox->exec();
        }
      }else{
        LOG_Append(QStringLiteral("回码CRC错误"));
        SYS_warningBox->setText(QStringLiteral("回码CRC错误"));
        SYS_warningBox->exec();
      }
    }else{
      LOG_Append(QStringLiteral("回码错误"));
      SYS_warningBox->setText(QStringLiteral("回码错误"));
      SYS_warningBox->exec();
    }
  }else{
    LOG_Append(QStringLiteral("指令超时或未连接测控板"));
    SYS_warningBox->setText(QStringLiteral("指令超时或未连接测控板，请检查"));
    SYS_warningBox->exec();
  }
  return ret;
}

qint32 MainWindow::TCP_WaitU8(quint8 &Dat)
{
  QByteArray rcvDat;
  WORD_BYTE tmpI;
  qint32 len,ret = -1;

  if(SYS_Socket->waitForReadyRead(NMC_OVT_RCV)){
    SYS_RcvBuf.clear();
    SYS_RcvBuf = SYS_Socket->readAll();
    ret = SYS_RcvBuf.indexOf("\x7E\x7F");
    if(ret!=-1){
      SYS_RcvBuf.remove(0,ret);
      tmpI.WB.L=SYS_RcvBuf[NMC_RCV_LNL];
      tmpI.WB.H=SYS_RcvBuf[NMC_RCV_LNH];
      len=tmpI.W;
      rcvDat = SYS_RcvBuf.mid(NMC_RCV_CLS, len);
      tmpI.WB.L=SYS_RcvBuf[len+4];
      tmpI.WB.H=SYS_RcvBuf[len+5];
      if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len)){
        Dat = SYS_RcvBuf[ret + NMC_RCV_DAT];
        ret = 0;
      }else{
        LOG_Append(QStringLiteral("回码CRC错误"));
        SYS_warningBox->setText(QStringLiteral("回码CRC错误"));
        SYS_warningBox->exec();
      }
    }else{
      LOG_Append(QStringLiteral("回码格式错误"));
      SYS_warningBox->setText(QStringLiteral("回码格式错误"));
      SYS_warningBox->exec();
    }
  }else{
    LOG_Append(QStringLiteral("指令超时或未连接测控板"));
    SYS_warningBox->setText(QStringLiteral("指令超时或未连接测控板，请检查"));
    SYS_warningBox->exec();
  }
  return ret;
}

qint32 MainWindow::TCP_WaitU16(quint16 &Dat)
{
  QByteArray rcvDat;
  WORD_BYTE tmpI;
  qint32 len,ret = -1;

  if(SYS_Socket->waitForReadyRead(NMC_OVT_RCV)){
    SYS_RcvBuf.clear();
    SYS_RcvBuf = SYS_Socket->readAll();
    ret = SYS_RcvBuf.indexOf("\x7E\x7F");
    if(ret!=-1){
      SYS_RcvBuf.remove(0,ret);
      tmpI.WB.L=SYS_RcvBuf[NMC_RCV_LNL];
      tmpI.WB.H=SYS_RcvBuf[NMC_RCV_LNH];
      len=tmpI.W;
      rcvDat = SYS_RcvBuf.mid(NMC_RCV_CLS, len);
      tmpI.WB.L=SYS_RcvBuf[len+4];
      tmpI.WB.H=SYS_RcvBuf[len+5];
      if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len)){
        tmpI.WB.L=SYS_RcvBuf[NMC_RCV_DAT];
        tmpI.WB.H=SYS_RcvBuf[NMC_RCV_DAT+1];
        Dat = tmpI.W;
        ret = 0;
      }else{
        LOG_Append(QStringLiteral("回码CRC错误"));
        SYS_warningBox->setText(QStringLiteral("回码CRC错误"));
        SYS_warningBox->exec();
      }
    }else{
      LOG_Append(QStringLiteral("回码格式错误"));
      SYS_warningBox->setText(QStringLiteral("回码格式错误"));
      SYS_warningBox->exec();
    }
  }else{
    LOG_Append(QStringLiteral("指令超时或未连接测控板"));
    SYS_warningBox->setText(QStringLiteral("指令超时或未连接测控板，请检查"));
    SYS_warningBox->exec();
  }
  return ret;
}

qint32 MainWindow::TCP_WaitU32(quint32 &Dat)
{
  QByteArray rcvDat;
  WORD_BYTE tmpI;
  DWORD_BYTE tmpD;
  qint32 len,ret = -1;

  if(SYS_Socket->waitForReadyRead(NMC_OVT_RCV)){
    SYS_RcvBuf.clear();
    SYS_RcvBuf = SYS_Socket->readAll();
    ret = SYS_RcvBuf.indexOf("\x7E\x7F");
    if(ret!=-1){
      SYS_RcvBuf.remove(0,ret);
      tmpI.WB.L=SYS_RcvBuf[NMC_RCV_LNL];
      tmpI.WB.H=SYS_RcvBuf[NMC_RCV_LNH];
      len=tmpI.W;
      rcvDat = SYS_RcvBuf.mid(NMC_RCV_CLS, len);
      tmpI.WB.L=SYS_RcvBuf[len+4];
      tmpI.WB.H=SYS_RcvBuf[len+5];
      if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len)){
        for(int i=0; i<4; i++)
          tmpD.B[i]=SYS_RcvBuf[NMC_RCV_DAT+i];
        Dat = tmpD.D;
        ret = 0;
      }else{
        LOG_Append(QStringLiteral("回码CRC错误"));
        SYS_warningBox->setText(QStringLiteral("回码CRC错误"));
        SYS_warningBox->exec();
      }
    }else{
      LOG_Append(QStringLiteral("回码格式错误"));
      SYS_warningBox->setText(QStringLiteral("回码格式错误"));
      SYS_warningBox->exec();
    }
  }else{
    LOG_Append(QStringLiteral("指令超时或未连接测控板"));
    SYS_warningBox->setText(QStringLiteral("指令超时或未连接测控板，请检查"));
    SYS_warningBox->exec();
  }
  return ret;
}

qint32 MainWindow::TCP_WaitData(QByteArray &Dat, quint16 count)
{
  QByteArray rcvDat;
  WORD_BYTE tmpI;
  qint32 len,ret = -1;

  if(SYS_Socket->waitForReadyRead(NMC_OVT_DAT)){
    SYS_RcvBuf.clear();
    SYS_RcvBuf.append(SYS_Socket->readAll());
    while(SYS_RcvBuf.size()<count+7){
      SYS_RcvBuf.append(SYS_Socket->readAll());
    }
    ret = SYS_RcvBuf.indexOf("\x7E\x7F");
    if(ret!=-1){
      SYS_RcvBuf.remove(0,ret);
      tmpI.WB.L=SYS_RcvBuf[NMC_RCV_LNL];
      tmpI.WB.H=SYS_RcvBuf[NMC_RCV_LNH];
      len=tmpI.W;
      rcvDat = SYS_RcvBuf.mid(NMC_RCV_CLS, len);
      tmpI.WB.L=SYS_RcvBuf[len+4];
      tmpI.WB.H=SYS_RcvBuf[len+5];
      if(tmpI.W==CRC_CalcuStr((uchar *)rcvDat.data(),len)){
        Dat=SYS_RcvBuf.remove(0,5);
        ret = 0;
      }else{
        LOG_Append(QStringLiteral("回码CRC错误"));
        SYS_warningBox->setText(QStringLiteral("回码CRC错误"));
        SYS_warningBox->exec();
      }
    }else{
      LOG_Append(QStringLiteral("回码格式错误"));
      SYS_warningBox->setText(QStringLiteral("回码格式错误"));
      SYS_warningBox->exec();
    }
  }else{
    LOG_Append(QStringLiteral("指令超时或未连接测控板"));
    SYS_warningBox->setText(QStringLiteral("指令超时或未连接测控板，请检查"));
    SYS_warningBox->exec();
  }
  return ret;
}

#pragma endregion } //End Net

#pragma region RMD {

void MainWindow::on_RMDDatReady()
{
  QLabel *led;
  uchar b;
  int i;

  for(i=0;i<16;i++)
  {
    b=(DAT_Input>>(i<<1))&0x03;
    if(i<DSP_Input.count()){
      switch(b){
        case PIO_LVL_LOW:
          ui->tblwInput->item(i,3)->setText("L");
          break;
        case PIO_LVL_HGH:
          ui->tblwInput->item(i,3)->setText("H");
          break;
        case PIO_LVL_NUL:
          ui->tblwInput->item(i,3)->setText("");
          break;
      }
      if(i<8){
        led = this->findChild<QLabel *>("lblLED_Input_"+QString::number(i));
        led->setEnabled(true);
        switch(b){
          case PIO_LVL_LOW:
            led->setPixmap(DSP_pixGreenLed);
            break;
          case PIO_LVL_HGH:
            led->setPixmap(DSP_pixYellowLed);
            break;
          case PIO_LVL_NUL:
            led->setPixmap(DSP_pixGreyLed);
            break;
        }
      }
    }else{
      if(i<8){
        led = this->findChild<QLabel *>("lblLED_Input_"+QString::number(i));
        led->setEnabled(false);
        led->setPixmap(DSP_pixGreyLed);
      }else
        break;
    }
  }

  for(i=0;i<8;i++)
  {
    b=(DAT_Output>>(i<<1))&0x03;
    if(i<DSP_OutputPin.count()){
      led = this->findChild<QLabel *>("lblLED_Output_"+QString::number(i));
      led->setEnabled(true);
      switch(b){
        case PIO_LVL_LOW:
          led->setPixmap(DSP_pixGreenLed);
          break;
        case PIO_LVL_HGH:
          led->setPixmap(DSP_pixYellowLed);
          break;
        default:
          led->setPixmap(DSP_pixGreyLed);
          break;
      }
    }else{
      led = this->findChild<QLabel *>("lblLED_Output_"+QString::number(i));
      led->setEnabled(false);
      led->setPixmap(DSP_pixGreyLed);
    }
  }
}

void MainWindow::on_RMDInfReady(const uchar info, const qint32 arg)
{
  QTableWidget * t;
  QString s;
  DWORD_BYTE tmpD;
  int i, j;

  switch(info){
    case SYS_INF_CAP_STA:
      LOG_Append(QStringLiteral("开始捕获操作"));
      break;
    case SYS_INF_CAP_STP :
      if(!arg){
        LOG_Append(QStringLiteral("捕获操作完成，图像数据已保存"));
        CAP_loadCapture();
        ui->tabMain->setCurrentIndex(7);
        ui->lblCapture->show();
      } else {
        LOG_Append(QStringLiteral("捕获操作发生故障并结束，没有捕获数据"));
      }
      break;

    case SYS_INF_DSI_RST:
      LOG_Append(QStringLiteral("DSI通道Reset指令执行完毕"));
      break;
    case SYS_INF_DSI_INI:
      LOG_Append(QStringLiteral("DSI通道Init指令执行完毕"));
      break;
    case SYS_INF_DSI_EXT:
      LOG_Append(QStringLiteral("DSI通道Exit指令执行完毕"));
      break;
    case SYS_INF_DSI_TST:
      LOG_Append(QStringLiteral("DSI通道Test指令执行完毕"));
      break;
    case SYS_INF_DSI_USR:
      LOG_Append(QStringLiteral("DSI通道User指令执行完毕"));
      break;
    case SYS_INF_GMA_SET_STP:
      LOG_Append(QStringLiteral("设置GAMMA指令执行完毕"));
      break;
    case SYS_INF_GMA_PRG_STP:
      LOG_Append(QStringLiteral("烧写GAMMA指令执行完毕"));
      break;
    case SYS_INF_I2C_RST:
      LOG_Append(QStringLiteral("I2C通道Reset指令执行完毕"));
      break;
    case SYS_INF_I2C_INI:
      LOG_Append(QStringLiteral("I2C通道Init指令执行完毕"));
      break;
    case SYS_INF_I2C_EXT:
      LOG_Append(QStringLiteral("I2C通道Exit指令执行完毕"));
      break;
    case SYS_INF_I2C_TST:
      LOG_Append(QStringLiteral("I2C通道Test指令执行完毕"));
      break;
    case SYS_INF_I2C_USR:
      LOG_Append(QStringLiteral("I2C通道User指令执行完毕"));
      break;

    case SYS_INF_PLY_STA:
      ui->btnStopPlay->setEnabled(true);
      ui->btnPlay->setEnabled(false);
      ui->btnPlayPicture->setEnabled(false);
      ui->btnPlayVideo->setEnabled(false);
      ui->ckbPlayLoop->setEnabled(false);
      ui->rbtnPicture->setEnabled(false);
      ui->rbtnVideo->setEnabled(false);
      ui->rbtnHDMI->setEnabled(false);
      switch(arg){
        case PLY_MOD_IMG:
          s=QStringLiteral("开始播放图片");
          break;
        case PLY_MOD_VID:
          s=QStringLiteral("视频播放开始");
          break;
        case PLY_MOD_HDM:
          ui->btnCapture->setEnabled(true);
          s=QStringLiteral("HDMI直播开始");
          break;
      }
      LOG_Append(s);
      break;
    case SYS_INF_PLY_PHS:
      LOG_Append(QStringLiteral("暂停播放"));
      break;
    case SYS_INF_PLY_STP:
      switch(arg){
        case PLY_MOD_IMG:
          s=QStringLiteral("图片播放已停止，返回主界面");
          break;
        case PLY_MOD_VID:
          s=QStringLiteral("视频播放已停止，返回主界面");
          break;
        case PLY_MOD_HDM:
          ui->btnCapture->setEnabled(false);
          s=QStringLiteral("HDMI直播已停止，返回主界面");
          break;
      }
      LOG_Append(s);
      break;
    case SYS_INF_PLY_END:
      ui->btnStopPlay->setEnabled(false);
      ui->btnPlay->setEnabled(true);
      ui->rbtnPicture->setEnabled(true);
      ui->rbtnVideo->setEnabled(true);
      ui->rbtnHDMI->setEnabled(true);
      if(!ui->rbtnHDMI->isChecked()){
        ui->btnPlayPicture->setEnabled(true);
        ui->btnPlayVideo->setEnabled(true);
        ui->ckbPlayLoop->setEnabled(true);
      }
      LOG_Append(QStringLiteral("播放结束"));
      break;

    case SYS_INF_SPI_RST:
      LOG_Append(QStringLiteral("SPI通道Reset指令执行完毕"));
      break;
    case SYS_INF_SPI_INI:
      LOG_Append(QStringLiteral("SPI通道Init指令执行完毕"));
      break;
    case SYS_INF_SPI_EXT:
      LOG_Append(QStringLiteral("SPI通道Exit指令执行完毕"));
      break;
    case SYS_INF_SPI_TST:
      LOG_Append(QStringLiteral("SPI通道Test指令执行完毕"));
      break;
    case SYS_INF_SPI_USR:
      LOG_Append(QStringLiteral("SPI通道User指令执行完毕"));
      break;

    case SYS_INF_TST_INI_STP:
      s = arg ? QStringLiteral("被测屏已初始化")
              : QStringLiteral("被测屏已反初始化");
      LOG_Append(s);
      break;
    case SYS_INF_TST_CFG:
      switch(arg){
        case SYS_INF_EBD_STA:
          LOG_Append(QStringLiteral("开始读取被测屏配置"));
          break;
        case SYS_INF_EBD_STP:
          LOG_Append(QStringLiteral("被测屏配置已读取"));
          break;
        case SYS_INF_EBD_RST:
          LOG_Append(QStringLiteral("被测屏配置已读取，正在切换显示链..."));
          QThread::msleep(3000);
          ui->btnConnect->setChecked(true);
          on_btnConnect_clicked();
          break;
      }
      break;
    case SYS_INF_TST_PWR_STP:
      s = arg ? QStringLiteral("被测屏电源已打开")
              : QStringLiteral("被测屏电源已关闭");
      LOG_Append(s);
      break;
    case SYS_INF_TST_SHW:
      s = arg ? QStringLiteral("被测屏进入消隐")
              : QStringLiteral("被测屏正常显示");
      LOG_Append(s);
      break;
    case SYS_INF_TST_BST:
      s = arg ? QStringLiteral("被测屏进入BIST模式")
              : QStringLiteral("被测屏进入正常模式");
      LOG_Append(s);
      break;
    case SYS_INF_TST_CTL_STA:
      switch(arg){
        case 0:
          ui->btnAutoTest->setEnabled(false);
          ui->btnPower->setEnabled(false);
          ui->btnInit->setEnabled(false);
          ui->btnPower->setChecked(true);
          ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
          ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
          ui->lblLED_AutoTest->setPixmap(DSP_pixBlueLed);
          LOG_Append(QStringLiteral("自动测试指令开始执行"));
          break;
        case 1:
          ui->lblLED_Power->setPixmap(DSP_pixGreenLed);
          ui->btnPower->setChecked(true);
          LOG_Append(QStringLiteral("被测屏配置已同步"));
          break;
        case 2:
          ui->lblLED_Init->setPixmap(DSP_pixGreenLed);
          LOG_Append(QStringLiteral("被测屏电源已打开"));
          break;
        case 3:
          isInited=true;
          ui->btnAutoTest->setEnabled(true);
          ui->btnPower->setEnabled(true);
          ui->btnInit->setEnabled(true);
          ui->btnShow->setChecked(false);
          ui->btnShow->setEnabled(true);
          ui->btnBIST->setChecked(false);
          ui->btnBIST->setEnabled(true);
          ui->rbtnPicture->setEnabled(true);
          ui->rbtnVideo->setEnabled(true);
          ui->rbtnHDMI->setEnabled(true);
          if(!ui->rbtnHDMI->isChecked()){
            ui->btnPlayPicture->setEnabled(true);
            ui->btnPlayVideo->setEnabled(true);
            ui->ckbPlayLoop->setEnabled(true);
          }
          if((ui->rbtnHDMI->isChecked()) ||
             (ui->rbtnVideo->isChecked()&&DSP_Play.VideoName!="") ||
             (ui->rbtnPicture->isChecked()&&DSP_Play.ImageName!=""))
            ui->btnPlay->setEnabled(true);
          ui->lblLED_Init->setPixmap(DSP_pixGreenLed);
          ui->lblLED_AutoTest->setPixmap(DSP_pixGreenLed);
          if(!ui->txtMIPI_ReadLen->text().isEmpty())
            ui->btnMIPI_Read->setEnabled(true);
          LOG_Append(QStringLiteral("被测屏已初始化"));
          LOG_Append(QStringLiteral("TestOLED自动测试指令执行完毕"));
          break;
      }
      break;
    case SYS_INF_TST_CTL_STP:
      LOG_Append(QStringLiteral("TestOLED操作已被用户停止"));
      break;
    case SYS_INF_REG_SET_ERR:
      tmpD.D=arg;
      t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(tmpD.B[0]));
      i = tmpD.B[1]/16;
      j = tmpD.B[1]%16+1;
      t->item(i,j)->setBackground(QBrush(QColor(255, 170, 0)));
      s = QStringLiteral("全片寄存器写错误，地址: 0x")
          + QString("%1").arg(tmpD.B[1], 2, 16, QChar('0')).toUpper()
          + QString("%1").arg(tmpD.B[0], 2, 16, QChar('0')).toUpper()
          + QStringLiteral(" 写入: 0x")
          + QString("%1").arg(tmpD.B[2], 2, 16, QChar('0')).toUpper()
          + QStringLiteral(" 回读: 0x")
          + QString("%1").arg(tmpD.B[3], 2, 16, QChar('0')).toUpper();
      LOG_Append(s);
      break;
    case SYS_INF_REG_SET_STP:
      LOG_Append(QStringLiteral("设置全片寄存器指令执行完毕"));
      break;
    case SYS_INF_ERM_SET_ERR:
      tmpD.D=arg;
      t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(tmpD.B[0]));
      i = tmpD.B[1]/16;
      j = tmpD.B[1]%16+1;
      t->item(i,j)->setBackground(QBrush(QColor(255, 170, 0)));
      s = QStringLiteral("全片EEPROM烧写错误，地址: 0x")
          + QString("%1").arg(tmpD.B[1], 2, 16, QChar('0')).toUpper()
          + QString("%1").arg(tmpD.B[0], 2, 16, QChar('0')).toUpper()
          + QStringLiteral(" 写入: 0x")
          + QString("%1").arg(tmpD.B[2], 2, 16, QChar('0')).toUpper()
          + QStringLiteral(" 回读: 0x")
          + QString("%1").arg(tmpD.B[3], 2, 16, QChar('0')).toUpper();
      LOG_Append(s);
      break;
    case SYS_INF_ERM_SET_STP:
      LOG_Append(QStringLiteral("烧写全片EEPROM指令执行完毕"));
      break;
  }
}

void MainWindow::on_RMDGetReady(const uchar info)
{
  QString s;

  switch(info){
    case SYS_INF_DSI_GET:
      s=QStringLiteral("DSI通道回读数据：\n")+QString::fromLatin1(DAT_InfGet.toHex(' ').toUpper());
    case SYS_INF_I2C_GET:
      s=QStringLiteral("I2C通道回读数据：\n")+QString::fromLatin1(DAT_InfGet.toHex(' ').toUpper());
    case SYS_INF_SPI_GET:
      s=QStringLiteral("SPI通道回读数据：\n")+QString::fromLatin1(DAT_InfGet.toHex(' ').toUpper());
    default:
      return;
      break;
  }
  LOG_Append(s);
}

#pragma endregion } //End RMD

//======== Main Menu ==========================================================
#pragma region MainMenu {

void MainWindow::on_actionNew_triggered()
{
  qint32 ret;

  class create createDialog(this);
  ret = createDialog.exec();
  if(ret == QDialog::Accepted){
    CFG_SetDSP_Config();
    CFG_SavePanel();
    CFG_SaveDSP_Config(SYS_AppPath+"/panel/"+DSP_Base.PanelName+".ini");
    SYS_Config.PanelName=DSP_Base.PanelName;
    CFG_SaveSYS_Config();
    SYS_informationBox->setText(QStringLiteral("已保存被测屏配置"));
    SYS_informationBox->exec();
    qDebug()<<"Accept";
  }
}

void MainWindow::on_actionOpen_triggered()
{
  int ret;

  SYS_questionBox->setText(QStringLiteral("打开新的被测屏配置将覆盖当前设置！"));
  ret = SYS_questionBox->exec();

  if(ret == QMessageBox::Yes){
    QString filePath = QFileDialog::getOpenFileName(this, QStringLiteral("打开被测屏配置"), SYS_AppPath+"/panel", "Panel Files (*.ini)");
    if (!filePath.isEmpty()) {
      CFG_ReadDSP_Config(filePath);      
      CFG_SetDSP_Config();
      CFG_SavePanel();
      SYS_Config.PanelName=DSP_Base.PanelName;
      CFG_SaveSYS_Config();
      SYS_informationBox->setText(QStringLiteral("已加载被测屏配置"));
      SYS_informationBox->exec();
    }
  }
}

void MainWindow::on_actionImport_triggered()
{
  int ret;
  QString name;

  SYS_questionBox->setText(QStringLiteral("导入新的被测屏配置将覆盖当前设置！"));
  ret = SYS_questionBox->exec();

  if(ret == QMessageBox::Yes){
    QString filePath = QFileDialog::getOpenFileName(this, QStringLiteral("导入被测屏配置"), SYS_AppPath+"/panel", "Panel Files (*.ini)");
    if (!filePath.isEmpty()) {
      name = DSP_Base.PanelName;
      CFG_ReadDSP_Config(filePath);
      DSP_Base.PanelName = name;
      CFG_SetDSP_Config();
      SYS_informationBox->setText(QStringLiteral("已导入被测屏配置"));
      SYS_informationBox->exec();
    }
  }
}

void MainWindow::on_actionSave_triggered()
{
  CFG_GetDSP_Config();
  if(DSP_Base.PanelName!=""){
    CFG_SavePanel();
    CFG_SaveDSP_Config(SYS_AppPath+"/panel/"+DSP_Base.PanelName+".ini");
    SYS_Config.PanelName=DSP_Base.PanelName;
    CFG_SaveSYS_Config();
    SYS_informationBox->setText(QStringLiteral("已保存被测屏配置"));
    SYS_informationBox->exec();
  }else{
    SYS_warningBox->setText(QStringLiteral("被测屏没有命名，请输入"));
    SYS_warningBox->exec();
    ui->txtPanelName->setFocus();
  }
}

void MainWindow::on_actionSaveAs_triggered()
{
  QString filePath = QFileDialog::getSaveFileName(this, QStringLiteral("另存被测屏配置"), SYS_AppPath+"/panel", "Panel Files (*.ini)");
  if (!filePath.isEmpty()) {
    CFG_GetDSP_Config();
    CFG_SavePanel();
    CFG_SaveDSP_Config(filePath);
    SYS_informationBox->setText(QStringLiteral("已保存被测屏配置"));
    SYS_informationBox->exec();
  }
}

void MainWindow::on_actionExit_triggered()
{
  this->close();
}

void MainWindow::on_actionPanel_triggered()
{
  SYS_OptionSaved = false;
  PanelBase dlg(this);
  dlg.exec();
  if(SYS_OptionSaved)
    CFG_SetDSP_ChipData();
}

void MainWindow::on_actionPanelCMD_triggered()
{
  PanelCMD dlg(this);
  dlg.exec();
  ui->txtI2C_Reset->setPlainText(DSP_I2C.Reset);
  ui->txtI2C_Init->setPlainText(DSP_I2C.Init);
  ui->txtI2C_Exit->setPlainText(DSP_I2C.Exit);
  ui->txtSPI_Reset->setPlainText(DSP_SPI.Reset);
  ui->txtSPI_Init->setPlainText(DSP_SPI.Init);
  ui->txtSPI_Exit->setPlainText(DSP_SPI.Exit);
  ui->txtMIPI_Reset->setPlainText(DSP_DSI.Reset);
  ui->txtMIPI_Init->setPlainText(DSP_DSI.Init);
  ui->txtMIPI_Exit->setPlainText(DSP_DSI.Exit);
}

void MainWindow::on_actionUserCMD_triggered()
{
  int i;
  bool b;

  UserCMD dlg(this);
  dlg.exec();
  b=false;
  for(i=0;i<3;i++)
  if(DSP_I2C.User[i]!=""){
    b=true;
    break;
  }
  ui->btnI2C_User->setEnabled(b);
  b=false;
  for(i=0;i<3;i++)
  if(DSP_SPI.User[i]!=""){
    b=true;
    break;
  }
  ui->btnSPI_User->setEnabled(b);
  b=false;
  for(i=0;i<3;i++)
  if(DSP_DSI.User[i]!=""){
    b=true;
    break;
  }
  ui->btnMIPI_User->setEnabled(b);
}

void MainWindow::on_actionSetupEBD_triggered()
{
  SYS_OptionSaved = false;
  SetupEBD dlg(this);
  dlg.exec();
  if(SYS_OptionSaved){
    SYS_OptionSaved=false;
    SYS_Socket->abort();                                                      // Cancel existing connection
  }
}

void MainWindow::on_actionOption_triggered()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  SYS_OptionSaved = false;
  Option dlg(this);
  dlg.exec();

  if(SYS_OptionSaved){
    SYS_OptionSaved = false;
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_SET_OPT;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("正在更新测试系统设置..."));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_actionAbout_triggered()
{
  About dlg(this);
  dlg.exec();
}

#pragma endregion } //End MainMenu

//======== Main Control =======================================================
#pragma region MainControl {

void MainWindow::on_tabMain_currentChanged(int index)
{
  if(index==7){
    ui->btnCapImage->setEnabled(true);
    ui->btnCapHEX8->setEnabled(true);
    ui->btnCapHEX16->setEnabled(true);
    ui->btnCapHEX24->setEnabled(true);
    ui->btnCapHEX32->setEnabled(true);
    ui->btnClearCapture->setEnabled(true);
  }else{
    ui->btnCapImage->setEnabled(false);
    ui->btnCapHEX8->setEnabled(false);
    ui->btnCapHEX16->setEnabled(false);
    ui->btnCapHEX24->setEnabled(false);
    ui->btnCapHEX32->setEnabled(false);
    ui->btnClearCapture->setEnabled(false);
  }
  if(index==2){
    if(DSP_I2C.User[ui->cmbI2C_User->currentIndex()]=="")
      ui->btnI2C_User->setEnabled(false);
    else
      ui->btnI2C_User->setEnabled(ui->ckbI2C_Enable->isEnabled());
    if(DSP_SPI.User[ui->cmbSPI_User->currentIndex()]=="")
      ui->btnSPI_User->setEnabled(false);
    else
      ui->btnSPI_User->setEnabled(ui->ckbSPI_Enable->isEnabled());
  }
  if(index==3){
    if(DSP_DSI.User[ui->cmbMIPI_User->currentIndex()]=="")
      ui->btnMIPI_User->setEnabled(false);
    else
      ui->btnMIPI_User->setEnabled(ui->ckbMIPI_Enable->isEnabled());
  }
  if(index==5){
    switch(DSP_Gamma.Type){
      case GMA_TYP_18P:
        ui->tabGamma->setCurrentIndex(0);
        break;
      case GMA_TYP_25O:
        ui->tabGamma->setCurrentIndex(1);
        break;
      case GMA_TYP_25N:
        ui->tabGamma->setCurrentIndex(2);
      break;
    }
  }
}

void MainWindow::on_btnConnect_clicked()
{
  ui->btnConnect->setEnabled(false);
  if(ui->btnConnect->isChecked()){
    ui->lblLED_Connect->setPixmap(DSP_pixBlueLed);

    // Start connection
    SYS_Socket->abort();                                                       // Cancel existing connection
    SYS_Socket->connectToHost(SYS_EBDAddr, SYS_Config.CMDPort);                        // Connect to server
    lblConnect->setText(QStringLiteral("尝试连接中..."));                        // Show try connect state
    tmrConnect->start(3000);

    RMD_Thread = new RMD_DatThread(this);
    connect(RMD_Thread, SIGNAL(RMD_sigRunning(const quint32)), this, SLOT(on_DSPRunning(const quint32)));
    connect(RMD_Thread, SIGNAL(RMD_sigQuited(const quint32)), this, SLOT(on_DSPQuited(const quint32)));
    connect(RMD_Thread, SIGNAL(RMD_sigConnected(const quint32)), this, SLOT(on_DSPConnected(const quint32)));
    connect(RMD_Thread, SIGNAL(RMD_sigDatReady()), this, SLOT(on_RMDDatReady()));
    connect(RMD_Thread, SIGNAL(RMD_sigInfReady(const uchar, const qint32)), this, SLOT(on_RMDInfReady(const uchar, const qint32)));
    connect(RMD_Thread, SIGNAL(RMD_sigGetReady(const uchar)), this, SLOT(on_RMDGetReady(const uchar)));
    connect(this, SIGNAL(DSP_sigControl(const quint32)), RMD_Thread, SLOT(on_DSPControl(const quint32)));
    connect(this, SIGNAL(RMD_sigControl(const quint32)), RMD_Thread, SLOT(on_RMDControl(const quint32)));
    RMD_Thread->start();
  }else
    SYS_Socket->disconnectFromHost();    // Cancel existing connection
  ui->lblLED_Config->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Reset->setPixmap(DSP_pixGreyLed);
  ui->lblLED_AutoTest->setPixmap(DSP_pixGreyLed);
  ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
  ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
  ui->btnConnect->setEnabled(true);
}

void MainWindow::on_btnConfig_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

//  SYS_questionBox->setText(QStringLiteral("您要下发被测屏参数吗？"));
//  ret = SYS_questionBox->exec();
//  if(ret == QMessageBox::Yes){
    ui->lblLED_Config->setPixmap(DSP_pixBlueLed);
    lblInfo->setText(QStringLiteral("正在下发被测屏参数..."));
    CFG_GetDSP_Config();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_SET_CFG;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("下发参数指令已发送"));
    ret = TCP_WaitOK();
    lblInfo->clear();
    if(!ret){
      ui->lblLED_Config->setPixmap(DSP_pixGreenLed);
      ui->btnPower->setEnabled(true);
    }
    else{
      isInited = false;
      ui->lblLED_Config->setPixmap(DSP_pixGreyLed);
      ui->btnPower->setChecked(false);
      ui->btnPower->setEnabled(false);
      ui->btnInit->setEnabled(false);
      ui->btnShow->setChecked(false);
      ui->btnShow->setEnabled(false);
      ui->btnBIST->setChecked(false);
      ui->btnBIST->setEnabled(false);
      ui->btnPlayPicture->setEnabled(false);
      ui->btnPlayVideo->setEnabled(false);
      ui->btnMIPI_Read->setEnabled(false);
    }
//  }
}

void MainWindow::on_btnPower_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  if(ui->btnPower->isChecked()){
    if(DSP_Output.count())
      str=QStringLiteral("您要打开被测屏的电源吗？");
    else{
      SYS_warningBox->setText(QStringLiteral("请先在IO界面添加被测屏的电源控制引脚"));
      SYS_warningBox->exec();
      ui->btnPower->setChecked(false);
      return;
    }
  }
  else
    str=QStringLiteral("您要关闭被测屏的电源吗？");
  SYS_questionBox->setText(str);
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    ui->lblLED_Power->setPixmap(DSP_pixBlueLed);
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_CTL_PWR;
    SndBuf[NMC_SND_ARG]=(!!ui->btnPower->isChecked());
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if(ui->btnPower->isChecked())
      LOG_Append(QStringLiteral("打开被测屏电源指令已发出"));
    else
      LOG_Append(QStringLiteral("关闭被测屏电源指令已发出"));
    ret = TCP_WaitOK();
    if(!ret){
      if(ui->btnPower->isChecked()){
        ui->lblLED_Power->setPixmap(DSP_pixGreenLed);
        ui->btnInit->setEnabled(true);
      }else{
        isInited=false;
        ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
        ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
        ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
        ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
        ui->btnPower->setChecked(false);
        ui->btnInit->setEnabled(false);
        ui->btnShow->setChecked(false);
        ui->btnShow->setEnabled(false);
        ui->btnBIST->setChecked(false);
        ui->btnBIST->setEnabled(false);
        ui->btnPlayPicture->setEnabled(false);
        ui->btnPlayVideo->setEnabled(false);
        ui->btnStopPlay->setEnabled(false);
        ui->btnPlay->setEnabled(false);
        ui->ckbPlayLoop->setEnabled(false);
        ui->rbtnPicture->setEnabled(false);
        ui->rbtnVideo->setEnabled(false);
        ui->rbtnHDMI->setEnabled(false);
        ui->btnMIPI_Read->setEnabled(false);
      }
    }
//    else{
//      isInited = false;
//      ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
//      ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
//      ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
//      ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
//      ui->btnPower->setChecked(false);
//      ui->btnInit->setEnabled(false);
//      ui->btnShow->setChecked(false);
//      ui->btnShow->setEnabled(false);
//      ui->btnBIST->setChecked(false);
//      ui->btnBIST->setEnabled(false);
//      ui->btnPlayPicture->setEnabled(false);
//      ui->btnPlayVideo->setEnabled(false);
//      ui->btnMIPI_Read->setEnabled(false);
//    }
  }else
    ui->btnPower->toggle();
}

void MainWindow::on_btnInit_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

//  SYS_questionBox->setText(QStringLiteral("您要初始化被测屏吗？"));
//  ret = SYS_questionBox->exec();
//  if(ret == QMessageBox::Yes){
    ui->lblLED_Init->setPixmap(DSP_pixBlueLed);
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_CTL_INI;
    SndBuf[NMC_SND_ARG] = 1;
//    SndBuf[NMC_SND_ARG]=(!!ui->btnInit->isChecked());
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("初始化被测屏指令已发出"));
    ret = TCP_WaitOK();
    if(!ret){
      isInited = true;
      ui->lblLED_Init->setPixmap(DSP_pixGreenLed);
      ui->btnShow->setChecked(false);
      ui->btnShow->setEnabled(true);
      ui->btnBIST->setChecked(false);
      ui->btnBIST->setEnabled(true);
      ui->rbtnPicture->setEnabled(true);
      ui->rbtnVideo->setEnabled(true);
      ui->rbtnHDMI->setEnabled(true);      
      if(!ui->rbtnHDMI->isChecked()){
        ui->btnPlayPicture->setEnabled(true);
        ui->btnPlayVideo->setEnabled(true);
        ui->ckbPlayLoop->setEnabled(true);
      }
      if((ui->rbtnHDMI->isChecked()) ||
         (ui->rbtnVideo->isChecked()&&DSP_Play.VideoName!="") ||
         (ui->rbtnPicture->isChecked()&&DSP_Play.ImageName!=""))
        ui->btnPlay->setEnabled(true);
      if(!ui->txtMIPI_ReadLen->text().isEmpty())
        ui->btnMIPI_Read->setEnabled(true);
    }
    else
      ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
//  }
}

void MainWindow::on_btnReset_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;
  int i;

  SYS_questionBox->setText(QStringLiteral("您要复位测控板吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    ui->lblLED_Reset->setPixmap(DSP_pixBlueLed);
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_SYS_RST;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    ret = TCP_WaitOK();
    if(!ret){
      LOG_Append(QStringLiteral("正在复位测控板，请稍等"));
      lblConnect->setText(QStringLiteral("未连接测控板"));
      isInited = false;
      ui->btnConnect->setChecked(false);
      ui->btnConnect->setEnabled(false);
      ui->btnConfig->setEnabled(false);
      ui->btnPower->setChecked(false);
      ui->btnPower->setEnabled(false);
      ui->btnInit->setEnabled(false);
      ui->btnReset->setEnabled(false);
      ui->btnAutoTest->setEnabled(false);
      ui->btnShow->setChecked(false);
      ui->btnShow->setEnabled(false);
      ui->btnBIST->setChecked(false);
      ui->btnBIST->setEnabled(false);
      ui->btnPlayPicture->setEnabled(false);
      ui->btnPlayVideo->setEnabled(false);
      ui->btnPlay->setEnabled(false);
      ui->btnPlay->setEnabled(false);
      ui->btnMIPI_Read->setEnabled(false);
      for(i=0;i<8;i++){
        this->findChild<QLabel *>("lblLED_Input_"+QString::number(i))->setPixmap(DSP_pixGreyLed);
        this->findChild<QLabel *>("lblLED_Output_"+QString::number(i))->setPixmap(DSP_pixGreyLed);
      }
      ui->lblLED_Connect->setPixmap(DSP_pixGreyLed);
      ui->lblLED_Config->setPixmap(DSP_pixGreyLed);
      ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
      ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
      ui->lblLED_Reset->setPixmap(DSP_pixGreyLed);
      ui->lblLED_AutoTest->setPixmap(DSP_pixGreyLed);
      ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
      ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
      tmrRST->start(15000);
    }
    else
      ui->lblLED_Reset->setPixmap(DSP_pixRedLed);
  }
}

void MainWindow::on_btnAutoTest_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  ui->lblLED_AutoTest->setPixmap(DSP_pixBlueLed);
  CFG_GetDSP_Config();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_CTL_STA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("自动测试指令已发出"));
  ret = TCP_WaitOK();
//  if(!ret){
//    ui->btnPower->setChecked(false);
//    ui->lblLED_Power->setPixmap(DSP_pixGreyLed);
//    ui->lblLED_Init->setPixmap(DSP_pixGreyLed);
//    ui->lblLED_AutoTest->setPixmap(DSP_pixBlueLed);
//  }
//  else
  if(ret)
    ui->lblLED_AutoTest->setPixmap(DSP_pixGreyLed);
}

void MainWindow::on_btnShow_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  ui->lblLED_Show->setPixmap(DSP_pixBlueLed);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_CTL_SHW;
  SndBuf[NMC_SND_ARG] = (!ui->btnShow->isChecked());
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  ret = TCP_WaitOK();
  if(ret)
    ui->btnShow->toggle();
  if(ui->btnShow->isChecked())
    ui->lblLED_Show->setPixmap(DSP_pixGreenLed);
  else
    ui->lblLED_Show->setPixmap(DSP_pixGreyLed);
}

void MainWindow::on_btnBIST_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

//  if(ui->btnBIST->isChecked())
//    SYS_questionBox->setText(QStringLiteral("您要切换到BIST显示状态吗？"));
//  else
//    SYS_questionBox->setText(QStringLiteral("您要切换到正常显示状态吗？"));
//  ret = SYS_questionBox->exec();
//  if(ret == QMessageBox::Yes){
    ui->lblLED_BIST->setPixmap(DSP_pixBlueLed);
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;    
    SndBuf[NMC_SND_CMD]=NMC_TST_CTL_BST;                             //0x01=BIST, 0x00=Normal
    SndBuf[NMC_SND_ARG]=(!!ui->btnBIST->isChecked());
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    ret = TCP_WaitOK();
    if(ret)
      ui->btnBIST->toggle();
    if(ui->btnBIST->isChecked())
      ui->lblLED_BIST->setPixmap(DSP_pixGreenLed);
    else
      ui->lblLED_BIST->setPixmap(DSP_pixGreyLed);
//  }
}

#pragma region Play {

void MainWindow::on_rbtnPicture_clicked()
{
  ui->ckbPlayLoop->setEnabled(true);
  ui->btnPlayPicture->setEnabled(true);
  ui->btnPlayVideo->setEnabled(true);
  if(DSP_Play.ImageName!="")
    ui->btnPlay->setEnabled(true);
  else
    ui->btnPlay->setEnabled(false);
}

void MainWindow::on_rbtnVideo_clicked()
{
  ui->ckbPlayLoop->setEnabled(true);
  ui->btnPlayPicture->setEnabled(true);
  ui->btnPlayVideo->setEnabled(true);
  if(DSP_Play.VideoName!="")
    ui->btnPlay->setEnabled(true);
  else
    ui->btnPlay->setEnabled(false);
}

void MainWindow::on_rbtnHDMI_clicked()
{
  ui->ckbPlayLoop->setEnabled(false);
  ui->btnPlayPicture->setEnabled(false);
  ui->btnPlayVideo->setEnabled(false);
  ui->btnPlay->setEnabled(true);
}

void MainWindow::on_btnPlayPicture_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  QString fileName =
      QFileDialog::getOpenFileName(this,
                                   QStringLiteral("选择图片文件"),
                                   SYS_AppPath+"/picture",
                                   QStringLiteral("图片文件(*.jpg);;All Files (*)"));

  if(!fileName.isEmpty()){
    ui->rbtnPicture->setChecked(true);
    CFG_GetDSP_Play();
    DSP_Play.ImageName=fileName.remove(SYS_AppPath);
    CFG_SavePanel();
    ui->btnPlay->setEnabled(true);
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_PLY_IMG;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("图片播放指令已发出"));
//    ret = TCP_WaitOK();
//    if(!ret){
//      ui->btnStopPlay->setEnabled(true);
//      ui->btnPlay->setEnabled(false);
//      ui->btnPlayPicture->setEnabled(false);
//      ui->btnPlayVideo->setEnabled(false);
//      ui->ckbPlayLoop->setEnabled(false);
//      ui->rbtnPicture->setEnabled(false);
//      ui->rbtnVideo->setEnabled(false);
//      ui->rbtnHDMI->setEnabled(false);
//    }
  }
}

void MainWindow::on_btnPlayVideo_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  QString fileName =
      QFileDialog::getOpenFileName(this,
                                   QStringLiteral("选择视频文件"),
                                   SYS_AppPath+"/video",
                                   QStringLiteral("视频文件(*.mp4);;All Files (*)"));

  if(!fileName.isEmpty()){
    ui->rbtnVideo->setChecked(true);
    CFG_GetDSP_Play();
    DSP_Play.VideoName=fileName.remove(SYS_AppPath);
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_PLY_VID;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("视频播放指令已发出"));
//    ret = TCP_WaitOK();
//    if(!ret){
//      ui->btnStopPlay->setEnabled(true);
//      ui->btnPlay->setEnabled(false);
//      ui->btnPlayPicture->setEnabled(false);
//      ui->btnPlayVideo->setEnabled(false);
//      ui->ckbPlayLoop->setEnabled(false);
//      ui->rbtnPicture->setEnabled(false);
//      ui->rbtnVideo->setEnabled(false);
//      ui->rbtnHDMI->setEnabled(false);
//    }
  }
}

void MainWindow::on_btnPlay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;
  QString s;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;  
  CFG_GetDSP_Play();
  CFG_SavePanel();
  if(ui->rbtnPicture->isChecked()){
    SndBuf[NMC_SND_CMD]=NMC_TST_PLY_IMG;
    s = QStringLiteral("图片播放指令已发出");
  }
  if(ui->rbtnVideo->isChecked()){
    SndBuf[NMC_SND_CMD]=NMC_TST_PLY_VID;
    s = QStringLiteral("视频播放指令已发出");
  }
  if(ui->rbtnHDMI->isChecked()){
    SndBuf[NMC_SND_CMD]=NMC_TST_PLY_HDM;
    s = QStringLiteral("HDMI直播指令已发出，请等待主机同步EDID信息");
  }
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(s);
//  ret = TCP_WaitOK();
//  if(!ret){
//    ui->btnStopPlay->setEnabled(true);
//    ui->btnPlay->setEnabled(false);
//    ui->btnPlayPicture->setEnabled(false);
//    ui->btnPlayVideo->setEnabled(false);
//    ui->ckbPlayLoop->setEnabled(false);
//    ui->rbtnPicture->setEnabled(false);
//    ui->rbtnVideo->setEnabled(false);
//    ui->rbtnHDMI->setEnabled(false);
//  }
}

void MainWindow::on_btnStopPlay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_PLY_STP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("停止播放指令已发出"));
  ret = TCP_WaitOK();
  if(!ret){
    ui->btnStopPlay->setEnabled(false);
    ui->btnPlay->setEnabled(true);
    ui->rbtnPicture->setEnabled(true);
    ui->rbtnVideo->setEnabled(true);
    ui->rbtnHDMI->setEnabled(true);
    if(!ui->rbtnHDMI->isChecked()){
      ui->btnPlayPicture->setEnabled(true);
      ui->btnPlayVideo->setEnabled(true);
      ui->ckbPlayLoop->setEnabled(true);
    }else{
      ui->btnCapture->setEnabled(false);
    }
  }
}

#pragma endregion } //End Play

#pragma region Capture {

void MainWindow::on_vsbCapture_valueChanged(int value)
{
  // 确保值在有效范围内
  int validValue = qBound(0, value, CAP_totalLines - 1);

  if (validValue != CAP_firstLine) {
    CAP_firstLine = validValue;
    if (CAP_Data.isEmpty())
      return;
    CAP_updateVisibleContent();
  }
}

bool MainWindow::CAP_loadCapture()
{
  QDir dir(SYS_AppPath + "/capture");
  QStringList fileNames = dir.entryList(QDir::Files);;

  fileNames.sort();
  QFile file(SYS_AppPath + "/capture/" + fileNames.last());

  if (!file.open(QIODevice::ReadOnly)) {
    SYS_warningBox->setText(QStringLiteral("无法打开捕获文件: ")+ file.errorString());
    SYS_warningBox->exec();
    return false;
  }

  // 直接读取整个文件到内存
  CAP_Data = file.readAll();
  file.close();

  if (CAP_Data.isEmpty()) {
    SYS_warningBox->setText(QStringLiteral("捕获文件为空或读取失败"));
    SYS_warningBox->exec();
    return false;
  }

  QPixmap p(SYS_AppPath + "/capture/" + fileNames.last());
  ui->lblCapture->setPixmap(p);

  CAP_updateDisplay();
  return true;
}

void MainWindow::CAP_updateDisplay()
{
  if (CAP_Data.isEmpty())
    return;

  // 计算总行数
  CAP_totalLines = (CAP_Data.size() + CAP_bytesPerLine - 1) / CAP_bytesPerLine;

  // 设置滚动条
  ui->vsbCapture->setRange(0, qMax(0, CAP_totalLines - 1));
  ui->vsbCapture->setPageStep(CAP_visibleLines);
  ui->vsbCapture->setSingleStep(1);

  CAP_firstLine = 0;
  ui->vsbCapture->setValue(0);

  CAP_updateVisibleContent();
}

// 格式化当前可见的行
void MainWindow::CAP_updateVisibleContent()
{
  int endLine = qMin(CAP_firstLine + CAP_visibleLines, CAP_totalLines);

  QString content;
  content.reserve(CAP_visibleLines * 120); //addr+32*3

  for (int i = CAP_firstLine; i < endLine; i++) {
    content += CAP_formatLine(i);
  }
  ui->txtCapture->setPlainText(content);
}

// 格式化一行
QString MainWindow::CAP_formatLine(int lineNumber)
{
  int offset = lineNumber * CAP_bytesPerLine;
  int size = qMin(CAP_bytesPerLine, CAP_Data.size() - offset);

  const uchar *data = reinterpret_cast<const uchar*>(CAP_Data.constData() + offset);

  QString line;
  line.reserve(120);

  // 地址显示
  line += QString("%1: ").arg(offset, 8, 16, QChar('0'));

  // 十六进制数据
  switch (CAP_BitsMode) {
    case CAP_HEX_FMT_H16:
      line += CAP_formatHex16(data, size);
      break;
    case CAP_HEX_FMT_H24:
      line += CAP_formatHex24(data, size);
      break;
    case CAP_HEX_FMT_H32:
      line += CAP_formatHex32(data, size);
      break;
    default:
      line += CAP_formatHex8(data, size);
      break;
  }

  line += "\n";
  return line;
}

QString MainWindow::CAP_formatHex8(const uchar *data, int size)
{
  QString result;
  result.reserve(size * 3);

  for (int i = 0; i < size; ++i) {
    result += SYS_hexTable[data[i]];
    if (i < size - 1) result += ' ';
  }

  // 填充剩余空间以保持对齐
  for (int i = size; i < CAP_bytesPerLine; ++i) {
    result += "   ";
  }

  return result;
}

QString MainWindow::CAP_formatHex16(const uchar *data, int size)
{
  QString result;
  result.reserve((size + 1) / 2 * 5);

  for (int i = 0; i < size; i += 2) {
    if (i + 1 < size) {
      // 小端序：低位字节在前
      quint16 value = data[i] | (data[i + 1] << 8);
      result += SYS_hexTable[value & 0xFF];         // 低位字节
      result += SYS_hexTable[(value >> 8) & 0xFF];  // 高位字节
    } else {
      // 最后一个不完整的字节
      result += SYS_hexTable[data[i]];
      result += "00"; // 补零
    }
    if (i < size - 2) result += ' ';
  }

  // 填充剩余空间以保持对齐
  int groupsDisplayed = (size + 1) / 2;
  int totalGroups = CAP_bytesPerLine / 2;
  for (int i = groupsDisplayed; i < totalGroups; ++i) {
    result += "     ";
  }

  return result;
}

QString MainWindow::CAP_formatHex24(const uchar *data, int size)
{
  QString result;
  result.reserve((size + 2) / 3 * 7);

  for (int i = 0; i < size; i += 3) {
    if (i + 2 < size) {
      // 小端序：低位字节在前
      quint32 value = data[i] | (data[i + 1] << 8) | (data[i + 2] << 16);
      result += SYS_hexTable[value & 0xFF];         // 最低位字节
      result += SYS_hexTable[(value >> 8) & 0xFF];  // 中间字节
      result += SYS_hexTable[(value >> 16) & 0xFF]; // 最高位字节
    } else {
      int remaining = size - i;
      // 处理不完整的情况
      for (int j = 0; j < remaining; ++j) {
        result += SYS_hexTable[data[i + j]];
      }
      // 补零
      for (int j = remaining; j < 3; ++j) {
        result += "00";
      }
    }
    if (i < size - 3) result += ' ';
  }

  // 填充剩余空间以保持对齐
  int groupsDisplayed = (size + 2) / 3;
  int totalGroups = CAP_bytesPerLine / 3;
  for (int i = groupsDisplayed; i < totalGroups; ++i) {
    result += "       ";
  }

  return result;
}

QString MainWindow::CAP_formatHex32(const uchar *data, int size)
{
  QString result;
  result.reserve((size + 3) / 4 * 9);

  for (int i = 0; i < size; i += 4) {
    if (i + 3 < size) {
      // 小端序：低位字节在前
      quint32 value = data[i] | (data[i + 1] << 8) | (data[i + 2] << 16) | (data[i + 3] << 24);
      result += SYS_hexTable[value & 0xFF];         // 最低位字节
      result += SYS_hexTable[(value >> 8) & 0xFF];
      result += SYS_hexTable[(value >> 16) & 0xFF];
      result += SYS_hexTable[(value >> 24) & 0xFF]; // 最高位字节
    } else {
      int remaining = size - i;
      // 处理不完整的情况
      for (int j = 0; j < remaining; ++j) {
        result += SYS_hexTable[data[i + j]];
      }
      // 补零
      for (int j = remaining; j < 4; ++j) {
        result += "00";
      }
    }
    if (i < size - 4) result += ' ';
  }

  // 填充剩余空间以保持对齐
  int groupsDisplayed = (size + 3) / 4;
  int totalGroups = CAP_bytesPerLine / 4;
  for (int i = groupsDisplayed; i < totalGroups; ++i) {
    result += "         ";
  }

  return result;
}

void MainWindow::on_btnCapImage_clicked()
{
  ui->lblCapture->show(); 
}

void MainWindow::on_btnCapHEX8_clicked()
{
  ui->lblCapture->hide();
  CAP_BitsMode = CAP_HEX_FMT_H08;
  if (!CAP_Data.isEmpty()) {
    CAP_updateDisplay();
  }
}

void MainWindow::on_btnCapHEX16_clicked()
{
  ui->lblCapture->hide();
  CAP_BitsMode = CAP_HEX_FMT_H16;
  if (!CAP_Data.isEmpty()) {
    CAP_updateDisplay();
  }
}

void MainWindow::on_btnCapHEX24_clicked()
{
  ui->lblCapture->hide();
  CAP_BitsMode = CAP_HEX_FMT_H24;
  if (!CAP_Data.isEmpty()) {
    CAP_updateDisplay();
  }
}

void MainWindow::on_btnCapHEX32_clicked()
{
  ui->lblCapture->hide();
  CAP_BitsMode = CAP_HEX_FMT_H32;
  if (!CAP_Data.isEmpty()) {
    CAP_updateDisplay();
  }
}

void MainWindow::on_btnCapture_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

//  ui->tabMain->setCurrentIndex(7);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_CAP_HDM;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("捕获单帧HDMI图像指令已发送"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnClearCapture_clicked()
{
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要清空捕获数据吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    ui->lblCapture->clear();
    ui->lblCapture->setText(QStringLiteral("暂无捕获数据"));
    ui->lblCapture->show();
    QFile file(SYS_AppPath + "/capture/capture.png");
    if(file.exists())
      file.remove();
    ui->txtCapture->clear();
    CAP_Data.clear();
    CAP_firstLine = 0;
    CAP_totalLines = 0;
    ui->vsbCapture->setValue(0);
  }
}

#pragma endregion } //End Capture

#pragma region Log{

void MainWindow::LOG_Append(const QString &message)
{
  QTime time = QTime::currentTime();
  QString timePrefix = QString("[%1.%2] ")
                       .arg(time.toString("HH:mm:ss"))
                       .arg(time.msec(), 3, 10, QLatin1Char('0'));             // Millionsecond to 3 decimal

  ui->txtLog->moveCursor(QTextCursor::Start);
  ui->txtLog->insertPlainText(timePrefix + message +"\n");                     // Insert log to Begin
  //  ui->txtLog->appendPlainText(timePrefix + message);                       // Append log to End
  qApp->processEvents(QEventLoop::AllEvents, 10);
}

void MainWindow::on_txtLog_textChanged()
{
  if(ui->txtLog->toPlainText().isEmpty()){
    ui->btnClearLog->setEnabled(false);
    ui->btnSaveLog->setEnabled(false);
  }else{
    ui->btnClearLog->setEnabled(true);
    ui->btnSaveLog->setEnabled(true);
  }
}

void MainWindow::on_btnClearLog_clicked()
{
//  qint32 ret;

//  SYS_questionBox->setText(QStringLiteral("要清空所有日志吗？"));
//  ret = SYS_questionBox->exec();
//  if(ret == QMessageBox::Yes)
    ui->txtLog->clear();
}

void MainWindow::on_btnSaveLog_clicked()
{
  QString fileName = QFileDialog::getSaveFileName(this, QStringLiteral("保存日志"), SYS_AppPath+"/log", QStringLiteral("文本文件 (*.txt)"));
  if(!fileName.isEmpty()){
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
      QTextStream stream(&file);
      stream << ui->txtLog->toPlainText();
      file.close();
      SYS_informationBox->setText(QStringLiteral("文件 ")
                                  + fileName + QStringLiteral(" 已保存"));
      SYS_informationBox->exec();
    } else {
      SYS_warningBox->setText(QStringLiteral("无法保存文件 ") + fileName);
      SYS_warningBox->exec();
    }
  }
}

#pragma endregion }//End Log

#pragma region Config {

void MainWindow::on_btnImportConfig_clicked()
{
  on_actionImport_triggered();
}

void MainWindow::on_btnSaveConfig_clicked()
{
  on_actionSave_triggered();
}

void MainWindow::on_btnSaveAs_clicked()
{
  on_actionSaveAs_triggered();
}

void MainWindow::on_btnClearConfig_clicked()
{
  int ret;

  SYS_questionBox->setText(QStringLiteral("被测屏配置将被恢复成初始值，当前工作参数无法恢复，请确认！"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    if(DSP_Base.PanelName!="")
      CFG_ReadDSP_Config(SYS_AppPath+DSP_Base.PanelName+".ini");
    else
      CFG_ReadDSP_Config(SYS_AppPath+"/sys/default.ini");
    CFG_SavePanel();
    //CFG_SaveSYS_Config();
    CFG_SetDSP_Config();
    LOG_Append(QStringLiteral("被测屏配置被恢复成初始值"));
    SYS_informationBox->setText(QStringLiteral("被测屏配置已恢复为初始值"));
    SYS_informationBox->exec();
  }
}

#pragma endregion } //End Config

#pragma endregion } //End MainControl

//======== TabPanel ===========================================================
#pragma region TabPanel {

void MainWindow::on_btnGetResetDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_RST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxResetDelay->setValue(d);
}

void MainWindow::on_btnSetResetDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_RST;
  tmpI.W=ui->sbxResetDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.ResetDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetEnableDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_ENB;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxEnableDelay->setValue(d);
}

void MainWindow::on_btnSetEnableDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_ENB;
  tmpI.W=ui->sbxEnableDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.EnableDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetPrepareDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_PRP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxPrepareDelay->setValue(d);
}

void MainWindow::on_btnSetPrepareDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_PRP;
  tmpI.W=ui->sbxPrepareDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.PrepareDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetInitDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_INI;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxInitDelay->setValue(d);
}

void MainWindow::on_btnSetInitDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_INI;
  tmpI.W=ui->sbxInitDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.InitDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetUnprepareDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_UPR;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxUnprepareDelay->setValue(d);
}

void MainWindow::on_btnSetUnprepareDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_UPR;
  tmpI.W=ui->sbxUnprepareDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.UnprepareDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetDisableDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_DIS;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxDisableDelay->setValue(d);
}

void MainWindow::on_btnSetDisableDelay_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_DIS;
  tmpI.W=ui->sbxDisableDelay->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Panel.DisableDelay=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetPixelClock_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint32 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_CLK;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU32(d))
    ui->txtPCLK->setText(QString::number(d));
}

void MainWindow::on_btnSetPixelClock_clicked()
{
  DWORD_BYTE tmpD;
  WORD_BYTE tmpI;
  uchar SndBuf[12];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_CLK;
  tmpD.D=ui->txtPCLK->text().toUInt();
  DSP_Time.PCLK=tmpD.D;
  CFG_SavePanel();
  for(int i=0;i<4;i++)
    SndBuf[NMC_SND_ARG+1+i]=tmpD.B[i];
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],5);
  SndBuf[NMC_SND_ARG+5]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+6]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetFPS_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_FPS;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->sbxFPS->setValue(d);
}

void MainWindow::on_btnSetFPS_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_FPS;
  SndBuf[NMC_SND_ARG+1]=ui->sbxFPS->value();
  DSP_Time.FPS=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetHActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HAP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxHActive->setValue(d);
}

void MainWindow::on_btnSetHActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HAP;
  tmpI.W=ui->sbxHActive->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.HAP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetVActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VAP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxVActive->setValue(d);
}

void MainWindow::on_btnSetVActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VAP;
  tmpI.W=ui->sbxVActive->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.VAP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetHFPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HFP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxHFPorch->setValue(d);
}

void MainWindow::on_btnSetHFPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HFP;
  tmpI.W=ui->sbxHFPorch->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.HFP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetHsyncLen_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HSW;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxHsyncLen->setValue(d);
}

void MainWindow::on_btnSetHsyncLen_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HSW;
  tmpI.W=ui->sbxHsyncLen->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.HSW=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetHBPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HBP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxHBPorch->setValue(d);
}

void MainWindow::on_btnSetHBPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HBP;
  tmpI.W=ui->sbxHBPorch->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.HBP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetVFPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VFP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxVFPorch->setValue(d);
}

void MainWindow::on_btnSetVFPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VFP;
  tmpI.W=ui->sbxVFPorch->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.VFP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetVsyncLen_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VSW;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxVsyncLen->setValue(d);
}

void MainWindow::on_btnSetVsyncLen_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VSW;
  tmpI.W=ui->sbxVsyncLen->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.VSW=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetVBPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VBP;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->sbxVBPorch->setValue(d);
}

void MainWindow::on_btnSetVBPorch_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VBP;
  tmpI.W=ui->sbxVBPorch->value();
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  DSP_Time.VBP=tmpI.W;
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetHSActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HSA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbHSActive->setCurrentIndex(!!d);
}

void MainWindow::on_btnSetHSActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_HSA;
  SndBuf[NMC_SND_ARG+1]=ui->cmbHSActive->currentIndex();
  DSP_Time.HSA=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetVSActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VSA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbVSActive->setCurrentIndex(!!d);
}

void MainWindow::on_btnSetVSActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_VSA;
  SndBuf[NMC_SND_ARG+1]=ui->cmbVSActive->currentIndex();
  DSP_Time.VSA=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetDEActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_DEA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbDEActive->setCurrentIndex(!!d);
}

void MainWindow::on_btnSetDEActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_DEA;
  SndBuf[NMC_SND_ARG+1]=ui->cmbDEActive->currentIndex();
  DSP_Time.DEA=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetPCActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_PCA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbPCActive->setCurrentIndex(!!d);
}

void MainWindow::on_btnSetPCActive_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_PCA;
  SndBuf[NMC_SND_ARG+1]=ui->cmbPCActive->currentIndex();
  DSP_Time.PCA=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_cmbVideoPort_currentIndexChanged(int index)
{
  switch(index){
    case 1:
      ui->cmbPixelFormat->setEnabled(true);
      switch(ui->cmbPixelFormat->currentIndex()){
        case 0: //RGB
          ui->cmbColorOrder->setEnabled(true);
          break;
        default:
          ui->cmbColorOrder->setEnabled(false);
          break;
      }
      ui->sbxGreyBright->setEnabled(true);
      ui->sbxGreyContrast->setEnabled(true);
      ui->txtFrameStart->setEnabled(true);
      ui->txtLineStart->setEnabled(true);
      ui->txtLineHide->setEnabled(true);
      ui->btnGetPixelFormat->setEnabled(true);
      ui->btnSetPixelFormat->setEnabled(true);
      ui->btnGetColorOrder->setEnabled(true);
      ui->btnSetColorOrder->setEnabled(true);
      ui->btnGetGreyBright->setEnabled(true);
      ui->btnSetGreyBright->setEnabled(true);
      ui->btnGetGreyContrast->setEnabled(true);
      ui->btnSetGreyContrast->setEnabled(true);
      ui->btnGetFrameStart->setEnabled(true);
      ui->btnSetFrameStart->setEnabled(true);
      ui->btnGetLineStart->setEnabled(true);
      ui->btnSetLineStart->setEnabled(true);
      ui->btnGetLineHide->setEnabled(true);
      ui->btnSetLineHide->setEnabled(true);
      break;
    default:
      ui->cmbPixelFormat->setEnabled(false);
      ui->cmbColorOrder->setEnabled(false);
      ui->sbxGreyBright->setEnabled(false);
      ui->sbxGreyContrast->setEnabled(false);
      ui->txtFrameStart->setEnabled(false);
      ui->txtLineStart->setEnabled(false);
      ui->txtLineHide->setEnabled(false);
      ui->btnGetPixelFormat->setEnabled(false);
      ui->btnSetPixelFormat->setEnabled(false);
      ui->btnGetColorOrder->setEnabled(false);
      ui->btnSetColorOrder->setEnabled(false);
      ui->btnGetGreyBright->setEnabled(false);
      ui->btnSetGreyBright->setEnabled(false);
      ui->btnGetGreyContrast->setEnabled(false);
      ui->btnSetGreyContrast->setEnabled(false);
      ui->btnGetFrameStart->setEnabled(false);
      ui->btnSetFrameStart->setEnabled(false);
      ui->btnGetLineStart->setEnabled(false);
      ui->btnSetLineStart->setEnabled(false);
      ui->btnGetLineHide->setEnabled(false);
      ui->btnSetLineHide->setEnabled(false);
      break;
  }
}

void MainWindow::on_cmbPixelFormat_currentIndexChanged(int index)
{
  switch(index){
    case 0:  //RGB
      ui->cmbColorOrder->setEnabled(true);
      break;
    default:
      ui->cmbColorOrder->setEnabled(false);
      break;
  }
}

void MainWindow::on_btnGetPixelFormat_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QPF;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbPixelFormat->setCurrentIndex(d);
}

void MainWindow::on_btnSetPixelFormat_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QPF;
  SndBuf[NMC_SND_ARG+1]=ui->cmbPixelFormat->currentIndex();
  DSP_QSPI.PixelFormat=SndBuf[NMC_SND_ARG+1];
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetColorOrder_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QCO;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbColorOrder->setCurrentIndex(d);
}

void MainWindow::on_btnSetColorOrder_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QCO;
  SndBuf[NMC_SND_ARG+1]=ui->cmbColorOrder->currentIndex();
  DSP_QSPI.ColorOrder=SndBuf[NMC_SND_ARG+1];
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetGreyBright_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QGB;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->sbxGreyBright->setValue(d);
}

void MainWindow::on_btnSetGreyBright_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QGB;
  SndBuf[NMC_SND_ARG+1]=ui->sbxGreyBright->value();
  DSP_QSPI.GreyBright=SndBuf[NMC_SND_ARG+1];
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetGreyContrast_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QGC;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->sbxGreyContrast->setValue(d);
}

void MainWindow::on_btnSetGreyContrast_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QGC;
  SndBuf[NMC_SND_ARG+1]=ui->sbxGreyContrast->value();
  DSP_QSPI.GreyContrast=SndBuf[NMC_SND_ARG+1];
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetFrameStart_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QFS;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->txtFrameStart->setText(QString("%1")
                               .arg(d, 4, 16, QChar('0')).toUpper());
}

void MainWindow::on_btnSetFrameStart_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QFS;
  tmpI.W=ui->txtFrameStart->text().toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+1]=
  SndBuf[NMC_SND_ARG+2]=
  DSP_QSPI.FrameStart=tmpI.W;
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetLineStart_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QLS;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->txtLineStart->setText(QString("%1")
                              .arg(d, 4, 16, QChar('0')).toUpper());
}

void MainWindow::on_btnSetLineStart_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QLS;
  tmpI.W=ui->txtLineStart->text().toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+1]=
  SndBuf[NMC_SND_ARG+2]=
  DSP_QSPI.LineStart=tmpI.W;
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnGetLineHide_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint16 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QLH;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU16(d))
    ui->txtLineHide->setText(QString("%1")
                             .arg(d, 4, 16, QChar('0')).toUpper());
}

void MainWindow::on_btnSetLineHide_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  uchar SndBuf[10];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x04;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PAR;
  SndBuf[NMC_SND_ARG]=NMC_PNL_PAR_QLH;
  tmpI.W=ui->txtLineHide->text().toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+1]=
  SndBuf[NMC_SND_ARG+2]=
  DSP_QSPI.LineHide=tmpI.W;
  CFG_SaveDSP_QSPI();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

#pragma endregion } //End TabPanel

//======== TabIO ==============================================================
#pragma region TabIO {

void MainWindow::on_tblwOutput_itemSelectionChanged()
{
  bool b = ui->tblwOutput->selectionModel()->hasSelection();

  ui->btnOutput_Remove->setEnabled(b);
  if(ui->tblwOutput->currentRow()==0)
    ui->btnOutput_Up->setEnabled(false);
  else
    ui->btnOutput_Up->setEnabled(b);
  if(ui->tblwOutput->currentRow()==(ui->tblwOutput->rowCount()-1))
    ui->btnOutput_Down->setEnabled(false);
  else
    ui->btnOutput_Down->setEnabled(b);
  ui->btnOutput_High->setEnabled(b);
  ui->btnOutput_Low->setEnabled(b);
}

void MainWindow::on_tblwOutput_cellChanged(int row, int column)
{
  int i;

  if(!is_tblwOutput_Move){
    if(column==2){
      for(i=0; i<DSP_GPIO.count(); i++){
        if(DSP_GPIO[i].PinName==ui->tblwOutput->item(row,1)->text())
          break;
      }
      DSP_GPIO[i].UserName=ui->tblwOutput->item(row,2)->text();
    }
  }
}

void MainWindow::on_btnOutput_Add_clicked()
{
  int i,row;

  gpio dialog(this, false);
  if (dialog.exec() == QDialog::Accepted) {
    QList<struct _IO_GPIO> selectedPins = dialog.selectedPins();
    for (const auto &pin : selectedPins) {
      // 添加到 tblwOutput
      row = ui->tblwOutput->rowCount();
      ui->tblwOutput->insertRow(row);
      ui->tblwOutput->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
      ui->tblwOutput->setItem(row, 1, new QTableWidgetItem(pin.PinName));
      ui->tblwOutput->setItem(row, 2, new QTableWidgetItem(pin.UserName));
      ui->tblwOutput->setItem(row, 3, new QTableWidgetItem("H"));
      ui->tblwOutput->setItem(row, 4, new QTableWidgetItem("0"));
      ui->tblwOutput->setItem(row, 5, new QTableWidgetItem(QString::number(pin.PinID)));
      for(int i=0; i<6; i++){
        ui->tblwOutput->item(row,i)->setTextAlignment(Qt::AlignCenter);
        if(i==0||i==1||i==5)
          ui->tblwOutput->item(row,i)->setFlags(ui->tblwOutput->item(row,i)->flags() & ~Qt::ItemIsEditable);
      }
      // 更新引脚状态为已用
      for (auto &gpio : DSP_GPIO) {
        if (gpio.PinID == pin.PinID) {
          gpio.Used = true;
          break;
        }
      }
      if(DSP_OutputPin.indexOf(pin.PinID)==-1){
        DSP_OutputPin.append(pin.PinID);
        if(DSP_OutputPin.size()<9){
          this->findChild<QLabel *>("lblLED_Output_"+QString::number(DSP_OutputPin.size()-1))->setEnabled(true);
        }
      }
    }
    CFG_GetDSP_Output();
    CFG_SavePanel();
  }
}

void MainWindow::on_btnOutput_Remove_clicked()
{
  qint32 ret;
  int i, row;
  quint16 pinID;

  SYS_questionBox->setText(QStringLiteral("您要删除当前输出引脚分配吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    pinID = ui->tblwOutput->item(ui->tblwOutput->currentRow(),5)->text().toUShort();
    ui->tblwOutput->removeRow(ui->tblwOutput->currentRow());
    row = ui->tblwOutput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwOutput->item(i, 0)->setText(QString::number(i+1));
    i = DSP_OutputPin.indexOf(pinID);
    if(i!=-1)
      DSP_OutputPin.remove(i,1);
    for(i=0; i<8; i++) {
      if(i<DSP_OutputPin.size()-1)
        this->findChild<QLabel *>("lblLED_Output_"+QString::number(i))->setEnabled(true);
      else
        this->findChild<QLabel *>("lblLED_Output_"+QString::number(i))->setEnabled(false);
    }
    if(!ui->tblwOutput->rowCount())
      ui->btnOutput_Remove->setEnabled(false);
    for (auto &gpio : DSP_GPIO) {
      if (gpio.PinID == pinID) {
        gpio.Used = false;
        break;
      }
    }
    CFG_GetDSP_Output();
    CFG_SavePanel();
  }
}

void MainWindow::on_btnOutput_Up_clicked()
{
  QList<QTableWidgetItem*> items;
  int i, col;
  int row = ui->tblwOutput->currentRow();

  if(row){
    is_tblwOutput_Move=true;
    for (col=0; col<ui->tblwOutput->columnCount(); ++col)
      items.append(ui->tblwOutput->takeItem(row, col));
    ui->tblwOutput->removeRow(row);
    row--;
    ui->tblwOutput->insertRow(row);
    ui->tblwOutput->selectRow(row);
    for (col=0; col<ui->tblwOutput->columnCount(); ++col)
      ui->tblwOutput->setItem(row, col, items.at(col));
    row = ui->tblwOutput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwOutput->item(i, 0)->setText(QString::number(i+1));
    is_tblwOutput_Move=false;
  }
}

void MainWindow::on_btnOutput_Down_clicked()
{
  QList<QTableWidgetItem*> items;
  int i, col;
  int row = ui->tblwOutput->currentRow();

  if(row < (ui->tblwOutput->rowCount()-1)){
    is_tblwOutput_Move=true;
    for (col = 0; col < ui->tblwOutput->columnCount(); ++col)
      items.append(ui->tblwOutput->takeItem(row, col));
    ui->tblwOutput->removeRow(row);
    row++;
    ui->tblwOutput->insertRow(row);
    ui->tblwOutput->selectRow(row);
    for (col = 0; col < ui->tblwOutput->columnCount(); ++col)
      ui->tblwOutput->setItem(row, col, items.at(col));
    row = ui->tblwOutput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwOutput->item(i, 0)->setText(QString::number(i+1));
    is_tblwOutput_Move=false;
  }
}

void MainWindow::on_btnOutput_High_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  bool hasSelected = ui->tblwOutput->selectionModel()->hasSelection();

  if (hasSelected) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x03;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_SET_PIN;
    SndBuf[NMC_SND_ARG]=ui->tblwOutput->item(ui->tblwOutput->currentRow(),5)->text().toUShort();
    SndBuf[NMC_SND_ARG+1]=PIO_LVL_HGH;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if(!TCP_WaitOK()){
      //--set Output Led
    }
  }
}

void MainWindow::on_btnOutput_Low_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  bool hasSelected = ui->tblwOutput->selectionModel()->hasSelection();

  if (hasSelected) {
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x03;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_SET_PIN;
    SndBuf[NMC_SND_ARG]=ui->tblwOutput->item(ui->tblwOutput->currentRow(),5)->text().toUShort();
    SndBuf[NMC_SND_ARG+1]=PIO_LVL_LOW;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if(!TCP_WaitOK()){
      //--set Output Led
    }
  }
}

void MainWindow::on_tblwInput_itemSelectionChanged()
{
  bool b = ui->tblwInput->selectionModel()->hasSelection();

  ui->btnInput_Remove->setEnabled(b);
  if(ui->tblwInput->currentRow()==0)
    ui->btnInput_Up->setEnabled(false);
  else
    ui->btnInput_Up->setEnabled(b);
  if(ui->tblwInput->currentRow()==(ui->tblwInput->rowCount()-1))
    ui->btnInput_Down->setEnabled(false);
  else
    ui->btnInput_Down->setEnabled(b);
  ui->btnInput_Read->setEnabled(b);
}

void MainWindow::on_tblwInput_cellChanged(int row, int column)
{
  int i;

  if(!is_tblwInput_Move){
    if(column==2){
      for(i=0; i<DSP_GPIO.count(); i++){
        if(DSP_GPIO[i].PinName==ui->tblwInput->item(row,1)->text())
          break;
      }
      DSP_GPIO[i].UserName=ui->tblwInput->item(row,2)->text();
    }
  }
}

void MainWindow::on_btnInput_Add_clicked()
{
  int i,row;

  gpio dialog(this);
  if (dialog.exec() == QDialog::Accepted) {
    QList<struct _IO_GPIO> selectedPins = dialog.selectedPins();
    for (const auto &pin : selectedPins) {
      // 添加到 tblwInput
      row = ui->tblwInput->rowCount();
      ui->tblwInput->insertRow(row);

      ui->tblwInput->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
      ui->tblwInput->setItem(row, 1, new QTableWidgetItem(pin.PinName));
      ui->tblwInput->setItem(row, 2, new QTableWidgetItem(pin.UserName));
      ui->tblwInput->setItem(row, 3, new QTableWidgetItem(""));
      ui->tblwInput->setItem(row, 4, new QTableWidgetItem(QString::number(pin.PinID)));
      for(int i=0; i<5; i++){
        ui->tblwInput->item(row,i)->setTextAlignment(Qt::AlignCenter);
        if(i!=2)
          ui->tblwInput->item(row,i)->setFlags(ui->tblwInput->item(row,i)->flags() & ~Qt::ItemIsEditable);
      }
      // 更新引脚状态为已用
      for (auto &gpio : DSP_GPIO) {
        if (gpio.PinID == pin.PinID) {
          gpio.Used = true;
          break;
        }
      }
    }
    if(row<8)
      this->findChild<QLabel *>("lblLED_Input_"+QString::number(row))->setEnabled(true);
    CFG_GetDSP_Input();
    CFG_SavePanel();
  }
}

void MainWindow::on_btnInput_Remove_clicked()
{
  qint32 ret;
  int i, row;
  quint16 pinID;

  SYS_questionBox->setText(QStringLiteral("您要删除当前输入引脚分配吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    pinID = ui->tblwInput->item(ui->tblwInput->currentRow(),4)->text().toUShort();
    ui->tblwInput->removeRow(ui->tblwInput->currentRow());
    row = ui->tblwInput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwInput->item(i, 0)->setText(QString::number(i+1));    
    for(i=0;i<8;i++){
      if(i<row)
        this->findChild<QLabel *>("lblLED_Input_"+QString::number(row))->setEnabled(true);
      else
        this->findChild<QLabel *>("lblLED_Input_"+QString::number(row))->setEnabled(false);
    }
    if(!ui->tblwInput->rowCount())
      ui->btnInput_Remove->setEnabled(false);
    for (auto &gpio : DSP_GPIO) {
      if (gpio.PinID == pinID) {
        gpio.Used = false;
        break;
      }
    }
    CFG_GetDSP_Input();
    CFG_SavePanel();
  }  
}

void MainWindow::on_btnInput_Up_clicked()
{
  QList<QTableWidgetItem*> items;
  int i, col;
  int row = ui->tblwInput->currentRow();

  if(row){
    is_tblwInput_Move=true;
    for (col = 0; col < ui->tblwInput->columnCount(); ++col)
      items.append(ui->tblwInput->takeItem(row, col));
    ui->tblwInput->removeRow(row);
    row--;
    ui->tblwInput->insertRow(row);
    ui->tblwInput->selectRow(row);
    for (col = 0; col < ui->tblwInput->columnCount(); ++col)
      ui->tblwInput->setItem(row, col, items.at(col));
    row = ui->tblwInput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwInput->item(i, 0)->setText(QString::number(i+1));
    is_tblwInput_Move=false;
    CFG_GetDSP_Input();
    CFG_SavePanel();
  }
}

void MainWindow::on_btnInput_Down_clicked()
{
  QList<QTableWidgetItem*> items;
  int i, col;
  int row = ui->tblwInput->currentRow();

  if(row < (ui->tblwInput->rowCount()-1)){
    is_tblwInput_Move=true;
    for (col = 0; col < ui->tblwInput->columnCount(); ++col)
      items.append(ui->tblwInput->takeItem(row, col));
    ui->tblwInput->removeRow(row);
    row++;
    ui->tblwInput->insertRow(row);
    ui->tblwInput->selectRow(row);
    for (col = 0; col < ui->tblwInput->columnCount(); ++col)
      ui->tblwInput->setItem(row, col, items.at(col));
    row = ui->tblwInput->rowCount();
    for (i=0; i<row; i++)
      ui->tblwInput->item(i, 0)->setText(QString::number(i+1));
    is_tblwInput_Move=false;
  }
}

void MainWindow::on_btnInput_Read_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;
  char row;

  bool hasSelected = ui->tblwInput->selectionModel()->hasSelection();

  if (hasSelected) {
    row=ui->tblwInput->currentRow();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_INF_PIN;
    SndBuf[NMC_SND_ARG]=ui->tblwInput->item(row,4)->text().toUShort();
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    if(!TCP_WaitU8(d)){
      ui->tblwInput->item(row,3)->setText(d?"H":"L");
      if(row<8){
        if(d)
          this->findChild<QLabel *>("lblLED_Input_"+QString::number(row))->setPixmap(DSP_pixGreenLed);
        else
          this->findChild<QLabel *>("lblLED_Input_"+QString::number(row))->setPixmap(DSP_pixGreyLed);
      }
    }
  }
}

void MainWindow::on_btnMIPI_GetCNTL_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CNTL;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_CNTL->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetCNTL_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CNTL;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_CNTL->currentIndex();
  DSI_PHY.CNTL=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetVBG_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_VBG;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_VBG->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetVBG_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_VBG;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_VBG->currentIndex();
  DSI_PHY.VBG=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetBGRV_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_BGRV;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_BGRV->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetBGRV_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_BGRV;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_BGRV->currentIndex();
  DSI_PHY.BGRV=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetLADDER_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LAD;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_LADDER->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetLADDER_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LAD;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_LADDER->currentIndex();
  DSI_PHY.LADDER=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Get325M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_325M;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_325M->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_Set325M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_325M;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_325M->currentIndex();
  DSI_PHY.R325M=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetLP400_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LP400;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_LP400->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetLP400_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LP400;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_LP400->currentIndex();
  DSI_PHY.RLP400=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Get400M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_400M;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_400M->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_Set400M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_400M;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_400M->currentIndex();
  DSI_PHY.R400M=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Get645M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_645M;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_645M->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_Set645M_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_645M;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_645M->currentIndex();
  DSI_PHY.R645M=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetMUX_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_VOUT;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_MUX->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetMUX_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_VOUT;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_MUX->currentIndex();
  DSI_PHY.VOUT=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetCRU_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CRU;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_CRU->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetCRU_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CRU;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_CRU->currentIndex();
  DSI_PHY.CRU=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetCRD_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CRD;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_CRD->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetCRD_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_CRD;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_CRD->currentIndex();
  DSI_PHY.CRD=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRU0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU0;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRU0->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRU0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU0;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRU0->currentIndex();
  DSI_PHY.DRU0=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRD0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD0;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRD0->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRD0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD0;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRD0->currentIndex();
  DSI_PHY.DRD0=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRU1_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU1;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRU1->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRU1_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU1;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRU1->currentIndex();
  DSI_PHY.DRU1=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRD1_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD1;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRD1->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRD1_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD1;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRD1->currentIndex();
  DSI_PHY.DRD1=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRU2_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU2;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRU2->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRU2_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU2;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRU2->currentIndex();
  DSI_PHY.DRU2=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRD2_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD2;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRD2->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRD2_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD2;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRD2->currentIndex();
  DSI_PHY.DRD2=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRU3_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU3;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRU3->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRU3_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRU3;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRU3->currentIndex();
  DSI_PHY.DRU3=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetDRD3_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD3;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->cmbMIPI_DRD3->setCurrentIndex(d);
}

void MainWindow::on_btnMIPI_SetDRD3_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_DRD3;
  SndBuf[NMC_SND_ARG+1]=ui->cmbMIPI_DRD3->currentIndex();
  DSI_PHY.DRD3=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetLPX_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LPX;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_LPX->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetLPX_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_LPX;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_LPX->text().toUInt();
  DSI_PHY.LPX=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetZERO_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_ZERO;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_ZERO->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetZERO_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_ZERO;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_ZERO->text().toUInt();
  DSI_PHY.ZERO=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetPREPARE_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_PREPARE;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_PREPARE->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetPREPARE_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_PREPARE;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_PREPARE->text().toUInt();
  DSI_PHY.PREPARE=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetHSEXIT_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_EXIT;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_HSEXIT->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetHSEXIT_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_EXIT;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_HSEXIT->text().toUInt();
  DSI_PHY.EXIT=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetTRAIL_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_TRAIL;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_TRAIL->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetTRAIL_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_TRAIL;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_TRAIL->text().toUInt();
  DSI_PHY.TRAIL=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnMIPI_GetPOST_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  quint8 d;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_INF_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_POST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  if(!TCP_WaitU8(d))
    ui->txtMIPI_POST->setText(QString::number(d));
}

void MainWindow::on_btnMIPI_SetPOST_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[9];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x03;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_SET_PHY;
  SndBuf[NMC_SND_ARG]=NMC_PHY_PAR_POST;
  SndBuf[NMC_SND_ARG+1]=ui->txtMIPI_POST->text().toUInt();
  DSI_PHY.POST=SndBuf[NMC_SND_ARG+1];
  CFG_SavePanel();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],3);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

#pragma endregion } //End TabIO

//======== TabI2C_SPI =========================================================
#pragma region TabI2C_SPI {

#pragma region I2C {

void MainWindow::I2C_SetPort(int index)
{
  int i;

  for(i=0; i<DSP_GPIO.count(); i++){
    if(DSP_I2C.SDA == DSP_GPIO[i].PinID)
      DSP_GPIO[i].Used = false;
    if(DSP_I2C.SCL == DSP_GPIO[i].PinID)
      DSP_GPIO[i].Used = false;
  }
  switch(index){
    case 0:                                                          //"PORT-I2C3-M0"
      DSP_I2C.SDA = I2C_PT0_SDA;
      DSP_I2C.SCL = I2C_PT0_SCL;
      ui->cmbI2C_SDA->setEnabled(false);
      ui->cmbI2C_SCL->setEnabled(false);
      ui->cmbI2C_Speed->setEnabled(true);
      break;
    case 1:                                                          //"PORT-I2C6-M0"
      DSP_I2C.SDA = I2C_PT1_SDA;
      DSP_I2C.SCL = I2C_PT1_SCL;
      ui->cmbI2C_SDA->setEnabled(false);
      ui->cmbI2C_SCL->setEnabled(false);
      ui->cmbI2C_Speed->setEnabled(true);
      break;
    case 2:                                                          //"PORT-I2C8-M4"
      DSP_I2C.SDA = I2C_PT2_SDA;
      DSP_I2C.SCL = I2C_PT2_SCL;
      ui->cmbI2C_SDA->setEnabled(false);
      ui->cmbI2C_SCL->setEnabled(false);
      ui->cmbI2C_Speed->setEnabled(true);
      break;
    case 3:                                                          //"GPIO-I2C"
//      DSP_I2C.SDA = I2C_PT3_SDA;
//      DSP_I2C.SCL = I2C_PT3_SCL;
      ui->cmbI2C_SDA->setEnabled(true);
      ui->cmbI2C_SCL->setEnabled(true);
      ui->cmbI2C_Speed->setCurrentIndex(0);
      ui->cmbI2C_Speed->setEnabled(false);
      break;
  }
  for(i=0; i<DSP_GPIO.count(); i++){
    if(DSP_I2C.SDA == DSP_GPIO[i].PinID){
      ui->cmbI2C_SDA->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
    if(DSP_I2C.SCL == DSP_GPIO[i].PinID){
      ui->cmbI2C_SCL->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
  }
}

void MainWindow::on_cmbI2C_User_currentIndexChanged(int index)
{
  if(DSP_I2C.User[index]=="")
    ui->btnI2C_User->setEnabled(false);
  else
    ui->btnI2C_User->setEnabled(true);
}

void MainWindow::on_txtI2C_Reset_textChanged()
{
  if(ui->txtI2C_Reset->toPlainText().isEmpty())
    ui->btnI2C_Reset->setEnabled(false);
  else
    ui->btnI2C_Reset->setEnabled(true);
}

void MainWindow::on_txtI2C_Test_textChanged()
{
  if(ui->txtI2C_Test->toPlainText().isEmpty())
    ui->btnI2C_Test->setEnabled(false);
  else
    ui->btnI2C_Test->setEnabled(true);
}

void MainWindow::on_txtI2C_Init_textChanged()
{
  if(ui->txtI2C_Init->toPlainText().isEmpty())
    ui->btnI2C_Init->setEnabled(false);
  else
    ui->btnI2C_Init->setEnabled(true);
}

void MainWindow::on_txtI2C_Exit_textChanged()
{
  if(ui->txtI2C_Exit->toPlainText().isEmpty())
    ui->btnI2C_Exit->setEnabled(false);
  else
    ui->btnI2C_Exit->setEnabled(true);
}

void MainWindow::on_txtI2C_RegAddress_textChanged(const QString &arg1)
{
  if(ui->txtI2C_RegAddress->text().isEmpty()){
    ui->btnI2C_Read->setEnabled(false);
    ui->btnI2C_Write->setEnabled(false);
  }else{
    if(!ui->txtI2C_ReadLen->text().isEmpty())
      ui->btnI2C_Read->setEnabled(true);
    if(!ui->txtI2C_Write->text().isEmpty())
      ui->btnI2C_Write->setEnabled(true);
  }
}

void MainWindow::on_txtI2C_ReadLen_textChanged(const QString &arg1)
{
  if(ui->txtI2C_ReadLen->text().isEmpty())
    ui->btnI2C_Read->setEnabled(false);
  else if(!ui->txtI2C_RegAddress->text().isEmpty())
    ui->btnI2C_Read->setEnabled(true);
}

void MainWindow::on_txtI2C_Write_textChanged(const QString &arg1)
{
  if(ui->txtI2C_Write->text().isEmpty())
    ui->btnI2C_Write->setEnabled(false);
  else
    if(!ui->txtI2C_RegAddress->text().isEmpty())
      ui->btnI2C_Write->setEnabled(true);
}

void MainWindow::on_ckbI2C_Enable_stateChanged(int arg1)
{
    bool b = !!arg1;

    ui->cmbI2C_Port->setEnabled(b);
    I2C_SetPort(ui->cmbI2C_Port->currentIndex());
    ui->cmbI2C_AddressMode->setEnabled(b);
    ui->txtI2C_DevAddress->setEnabled(b);
    ui->cmbI2C_User->setEnabled(b);
    ui->txtI2C_Reset->setEnabled(b);
    ui->txtI2C_Test->setEnabled(b);
    ui->txtI2C_Init->setEnabled(b);
    ui->txtI2C_Exit->setEnabled(b);
    ui->txtI2C_RegAddress->setEnabled(b);
    ui->txtI2C_ReadLen->setEnabled(b);
    ui->txtI2C_Write->setEnabled(b);
    ui->btnI2C_Setup->setEnabled(b);
    if(DSP_I2C.User[ui->cmbI2C_User->currentIndex()]=="")
      ui->btnI2C_User->setEnabled(false);
    else
      ui->btnI2C_User->setEnabled(b);
    ui->btnI2C_InitEdit->setEnabled(b);
    ui->btnI2C_ExitEdit->setEnabled(b);
    if((b)&&(!ui->txtI2C_Reset->toPlainText().isEmpty()))
      ui->btnI2C_Reset->setEnabled(true);
    else
      ui->btnI2C_Reset->setEnabled(false);
    if((b)&&(!ui->txtI2C_Test->toPlainText().isEmpty()))
      ui->btnI2C_Test->setEnabled(true);
    else
      ui->btnI2C_Test->setEnabled(false);
    if((b)&&(!ui->txtI2C_Init->toPlainText().isEmpty()))
      ui->btnI2C_Init->setEnabled(true);
    else
      ui->btnI2C_Init->setEnabled(false);
    if((b)&&(!ui->txtI2C_Exit->toPlainText().isEmpty()))
      ui->btnI2C_Exit->setEnabled(true);
    else
      ui->btnI2C_Exit->setEnabled(false);
    if((b)&&(!ui->txtI2C_RegAddress->text().isEmpty())){
      if(ui->txtI2C_ReadLen->text().isEmpty())
        ui->btnI2C_Read->setEnabled(false);
      else
        ui->btnI2C_Read->setEnabled(true);
     if(ui->txtI2C_Write->text().isEmpty())
       ui->btnI2C_Write->setEnabled(false);
     else
       ui->btnI2C_Write->setEnabled(true);
    }else{
      ui->btnI2C_Read->setEnabled(false);
      ui->btnI2C_Write->setEnabled(false);
    }
}

void MainWindow::on_cmbI2C_Port_currentIndexChanged(int index)
{
  I2C_SetPort(index);
}

void MainWindow::on_btnI2C_Setup_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  CFG_GetDSP_I2C();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_CTL_SYN;
  SndBuf[NMC_SND_ARG]=NMC_TST_SYN_I2C;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_Reset_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_I2C.Reset=ui->txtI2C_Reset->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_I2C_CMD_RST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("I2C通道Reset指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_Test_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_I2C.Test=ui->txtI2C_Test->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_I2C_CMD_TST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("I2C通道Test指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_User_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_I2C_CMD_USR+ui->cmbI2C_User->currentIndex();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("I2C通道User指令") +
             QString::number(ui->cmbSPI_User->currentIndex()) +
             QStringLiteral("已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_InitEdit_clicked()
{
  QString cnText = ui->txtI2C_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtI2C_Init->setPlainText(newText);
  }
}

void MainWindow::on_btnI2C_Init_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_I2C.Init=ui->txtI2C_Init->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_I2C_CMD_INI;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("I2C通道Init指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_ExitEdit_clicked()
{
  QString cnText = ui->txtI2C_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtI2C_Exit->setPlainText(newText);
  }
}

void MainWindow::on_btnI2C_Exit_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_I2C.Exit=ui->txtI2C_Exit->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_I2C_CMD_EXT;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("I2C通道Exit指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnI2C_Read_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[12];
  QByteArray RcvBuf;
  QString regAddr;
  quint16 len;
  qint32 ret;
  bool isOK;

  regAddr = ui->txtI2C_RegAddress->text();
  switch(regAddr.size()){
    case 2:
      SndBuf[NMC_SND_ARG]=REG_ADS_ONE;
      break;
    case 4:
      SndBuf[NMC_SND_ARG]=REG_ADS_TWO;
      break;
    default:
      SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
      SYS_warningBox->exec();
      return;
      break;
  }
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=6;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_RDC;
  tmpI.W=ui->txtI2C_ReadLen->text().toUShort();
  len=tmpI.W;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  tmpI.W=regAddr.toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  tmpI.W=CRC_CalcuStr((uchar *)&SndBuf[NMC_SND_CMD],6);
  SndBuf[NMC_SND_ARG+5]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+6]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf, sizeof(SndBuf));
  ret = TCP_WaitData(RcvBuf,len);
  if(!ret){
    QString s = RcvBuf.left(len).toHex().toUpper();
    if(len>1)
      s.replace(QRegularExpression("(.{2})"), "\\1 ").trimmed();
    LOG_Append(QStringLiteral("I2C读出数据为：")+ s);
  }else
    LOG_Append(QStringLiteral("I2C读操作失败，请重试"));
}

void MainWindow::on_btnI2C_Write_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  QByteArray SndBuf, dat;
  qint32 ret, len;

  dat.clear();
  dat.append(ui->txtI2C_RegAddress->text());
  if((dat.size()==2)||(dat.size()==4)){
    dat.append(ui->txtI2C_Write->text().remove(nonHexRegex));
    len=dat.size();
    if(len%2==0){
      len>>=1;
      SndBuf[0]=NMC_COD_STA;
      SndBuf[1]=NMC_COD_STB;
      tmpI.W=len+1;
      SndBuf[NMC_SND_LNL]=tmpI.WB.L;
      SndBuf[NMC_SND_LNH]=tmpI.WB.H;
      SndBuf[NMC_SND_CMD]=NMC_I2C_CTL_WRC;
      for(int i=0; i<len; i++)
        SndBuf[NMC_SND_ARG+i]=dat.mid((i<<1),2).toUShort(&isOK,16);
      tmpI.W=CRC_CalcuStr((uchar *)SndBuf.mid(NMC_SND_CMD).data(), (len+1));
      SndBuf[NMC_SND_CMD+len+1]=tmpI.WB.L;
      SndBuf[NMC_SND_CMD+len+2]=tmpI.WB.H;
      SYS_Socket->write((const char *)SndBuf,SndBuf.size());
      ret = TCP_WaitOK();
    }else{
      SYS_warningBox->setText(QStringLiteral("指令格式有误，请检查！"));
      SYS_warningBox->exec();
    }
  }else{
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
  }
}

#pragma endregion } //End I2C

#pragma region SPI {

void MainWindow::SPI_SetPort(int index)
{
  int i;

  for(i=0; i<DSP_GPIO.count(); i++){
    if(DSP_SPI.MOSI == DSP_GPIO[i].PinID){
      ui->cmbSPI_MOSI->setCurrentIndex(i);
      DSP_GPIO[i].Used = false;
    }
    if(DSP_SPI.MISO == DSP_GPIO[i].PinID){
      ui->cmbSPI_MISO->setCurrentIndex(i);
      DSP_GPIO[i].Used = false;
    }
    if(DSP_SPI.SCLK == DSP_GPIO[i].PinID){
      ui->cmbSPI_SCLK->setCurrentIndex(i);
      DSP_GPIO[i].Used = false;
    }
    if(DSP_SPI.CS == DSP_GPIO[i].PinID){
      ui->cmbSPI_CS->setCurrentIndex(i);
      DSP_GPIO[i].Used = false;
    }
  }
  switch(index){
    case 0:                                                          //PORT-SPI1-M2
      DSP_SPI.MOSI=SPI_PT0_MOSI;
      DSP_SPI.MISO=SPI_PT0_MISO;
      DSP_SPI.SCLK=SPI_PT0_SCLK;
      DSP_SPI.CS=SPI_PT0_CS;
      ui->cmbSPI_MOSI->setEnabled(false);
      ui->cmbSPI_MISO->setEnabled(false);
      ui->cmbSPI_SCLK->setEnabled(false);
      ui->cmbSPI_CS->setEnabled(false);
      break;
    case 1:                                                          //GPIO-SPI
      ui->cmbSPI_MOSI->setEnabled(true);
      ui->cmbSPI_MISO->setEnabled(true);
      ui->cmbSPI_SCLK->setEnabled(true);
      ui->cmbSPI_CS->setEnabled(true);
      break;
    case 2:                                                          //GPIO-QSPI
      ui->cmbSPI_MOSI->setEnabled(false);
      ui->cmbSPI_MISO->setEnabled(false);
      ui->cmbSPI_SCLK->setEnabled(true);
      ui->cmbSPI_CS->setEnabled(true);
      break;
  }
  for(i=0; i<DSP_GPIO.count(); i++){
    if(DSP_SPI.MOSI == DSP_GPIO[i].PinID){
      ui->cmbSPI_MOSI->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
    if(DSP_SPI.MISO == DSP_GPIO[i].PinID){
      ui->cmbSPI_MISO->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
    if(DSP_SPI.SCLK == DSP_GPIO[i].PinID){
      ui->cmbSPI_SCLK->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
    if(DSP_SPI.CS == DSP_GPIO[i].PinID){
      ui->cmbSPI_CS->setCurrentIndex(i);
      DSP_GPIO[i].Used = true;
    }
  }
}

void MainWindow::on_cmbSPI_User_currentIndexChanged(int index)
{
  if(DSP_SPI.User[index]=="")
    ui->btnSPI_User->setEnabled(false);
  else
    ui->btnSPI_User->setEnabled(true);
}

void MainWindow::on_txtSPI_Reset_textChanged()
{
  if(ui->txtSPI_Reset->toPlainText().isEmpty())
    ui->btnSPI_Reset->setEnabled(false);
  else
    ui->btnSPI_Reset->setEnabled(true);
}

void MainWindow::on_txtSPI_Test_textChanged()
{
  if(ui->txtSPI_Test->toPlainText().isEmpty())
    ui->btnSPI_Test->setEnabled(false);
  else
    ui->btnSPI_Test->setEnabled(true);
}

void MainWindow::on_txtSPI_Init_textChanged()
{
  if(ui->txtSPI_Init->toPlainText().isEmpty())
    ui->btnSPI_Init->setEnabled(false);
  else
    ui->btnSPI_Init->setEnabled(true);
}

void MainWindow::on_txtSPI_Exit_textChanged()
{
  if(ui->txtSPI_Exit->toPlainText().isEmpty())
    ui->btnSPI_Exit->setEnabled(false);
  else
    ui->btnSPI_Exit->setEnabled(true);
}

void MainWindow::on_txtSPI_RegAddress_textChanged(const QString &arg1)
{
  if(ui->txtSPI_RegAddress->text().isEmpty()){
    ui->btnSPI_Read->setEnabled(false);
    ui->btnSPI_Write->setEnabled(false);
  }else{
    if(!ui->txtSPI_ReadLen->text().isEmpty())
      ui->btnSPI_Read->setEnabled(true);
    if(!ui->txtSPI_Write->text().isEmpty())
      ui->btnSPI_Write->setEnabled(true);
  }
}

void MainWindow::on_txtSPI_ReadLen_textChanged(const QString &arg1)
{
  if(ui->txtSPI_ReadLen->text().isEmpty())
    ui->btnSPI_Read->setEnabled(false);
  else if(!ui->txtSPI_RegAddress->text().isEmpty())
    ui->btnSPI_Read->setEnabled(true);
}

void MainWindow::on_txtSPI_Write_textChanged(const QString &arg1)
{
  if(ui->txtSPI_Write->text().isEmpty())
    ui->btnSPI_Write->setEnabled(false);
  else
    if(!ui->txtSPI_RegAddress->text().isEmpty())
      ui->btnSPI_Write->setEnabled(true);
}

void MainWindow::on_ckbSPI_Enable_stateChanged(int arg1)
{
  bool b = !!arg1;

  ui->cmbSPI_Port->setEnabled(b);
  SPI_SetPort(ui->cmbSPI_Port->currentIndex());
  ui->cmbSPI_Width->setEnabled(b);
  if(ui->cmbSPI_Width->currentIndex())
    ui->cmbSPI_WordOrder->setEnabled(true);
  else
    ui->cmbSPI_WordOrder->setEnabled(false);
  ui->cmbSPI_BitOrder->setEnabled(b);
  ui->cmbSPI_Speed->setEnabled(b);
  if(ui->cmbSPI_Speed->currentText()==QStringLiteral("自定义"))
    ui->txtSPI_Speed->setEnabled(b);
  else
    ui->txtSPI_Speed->setEnabled(false);
  ui->cmbSPI_ClockMode->setEnabled(b);

  ui->cmbSPI_User->setEnabled(b);
  ui->txtSPI_Reset->setEnabled(b);
  ui->txtSPI_Test->setEnabled(b);
  ui->txtSPI_Init->setEnabled(b);
  ui->txtSPI_Exit->setEnabled(b);
  ui->txtSPI_RegAddress->setEnabled(b);
  ui->txtSPI_ReadLen->setEnabled(b);
  ui->txtSPI_Write->setEnabled(b);
  ui->btnSPI_Setup->setEnabled(b);
  if(DSP_SPI.User[ui->cmbSPI_User->currentIndex()]=="")
    ui->btnSPI_User->setEnabled(false);
  else
    ui->btnSPI_User->setEnabled(b);
  ui->btnSPI_InitEdit->setEnabled(b);
  ui->btnSPI_ExitEdit->setEnabled(b);
  if((b)&&(!ui->txtSPI_Reset->toPlainText().isEmpty()))
    ui->btnSPI_Reset->setEnabled(true);
  else
    ui->btnSPI_Reset->setEnabled(false);
  if((b)&&(!ui->txtSPI_Test->toPlainText().isEmpty()))
    ui->btnSPI_Test->setEnabled(true);
  else
    ui->btnSPI_Test->setEnabled(false);
  if((b)&&(!ui->txtSPI_Init->toPlainText().isEmpty()))
    ui->btnSPI_Init->setEnabled(true);
  else
    ui->btnSPI_Init->setEnabled(false);
  if((b)&&(!ui->txtSPI_Exit->toPlainText().isEmpty()))
    ui->btnSPI_Exit->setEnabled(true);
  else
    ui->btnSPI_Exit->setEnabled(false);
  if((b)&&(!ui->txtSPI_RegAddress->text().isEmpty())){
    if(ui->txtSPI_ReadLen->text().isEmpty())
      ui->btnSPI_Read->setEnabled(false);
    else
      ui->btnSPI_Read->setEnabled(true);
   if(ui->txtSPI_Write->text().isEmpty())
     ui->btnSPI_Write->setEnabled(false);
   else
     ui->btnSPI_Write->setEnabled(true);
  }else{
    ui->btnSPI_Read->setEnabled(false);
    ui->btnSPI_Write->setEnabled(false);
  }
}

void MainWindow::on_cmbSPI_Port_currentIndexChanged(int index)
{
  SPI_SetPort(index);
}

void MainWindow::on_cmbSPI_Width_currentIndexChanged(const QString &arg1)
{
  if(ui->cmbSPI_Width->currentIndex())
    ui->cmbSPI_WordOrder->setEnabled(true);
  else
    ui->cmbSPI_WordOrder->setEnabled(false);
}

void MainWindow::on_cmbSPI_Speed_currentIndexChanged(const QString &arg1)
{
  if(arg1==QStringLiteral("自定义"))
    ui->txtSPI_Speed->setEnabled(true);
  else
    ui->txtSPI_Speed->setEnabled(false);
}

void MainWindow::on_btnSPI_Setup_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_SPI.Reset=ui->txtSPI_Reset->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_RST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_Reset_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_SPI.Reset=ui->txtSPI_Reset->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_RST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("SPI通道Reset指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_Test_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_SPI.Test=ui->txtSPI_Test->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_TST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("SPI通道Test指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_User_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_USR+ui->cmbSPI_User->currentIndex();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("SPI通道User指令") +
             QString::number(ui->cmbSPI_User->currentIndex()) +
             QStringLiteral("已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_InitEdit_clicked()
{
  QString cnText = ui->txtSPI_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtSPI_Init->setPlainText(newText);
  }
}

void MainWindow::on_btnSPI_Init_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_SPI.Init=ui->txtSPI_Init->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_INI;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("SPI通道Init指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_ExitEdit_clicked()
{
  QString cnText = ui->txtSPI_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtSPI_Exit->setPlainText(newText);
  }
}

void MainWindow::on_btnSPI_Exit_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_SPI.Exit=ui->txtSPI_Exit->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_SPI_CMD_EXT;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("SPI通道Exit指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnSPI_Read_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];
  QByteArray rcvBuf;
  QString regAddr;
  quint16 len;
  qint32 ret;
  bool isOK;

  regAddr = ui->txtSPI_RegAddress->text();
  if(regAddr.size()!=2){
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
    return;
  }
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=4;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_RDC;
  tmpI.W=ui->txtSPI_ReadLen->text().toUShort();
  len = tmpI.W;
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  tmpI.W=regAddr.toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  tmpI.W=CRC_CalcuStr((uchar *)&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf, sizeof(SndBuf));
  ret = TCP_WaitData(rcvBuf,len);
  if(!ret){
    QString s = rcvBuf.left(len).toHex().toUpper();
    if(len>1)
      s.replace(QRegularExpression("(.{2})"), "\\1 ").trimmed();
    LOG_Append(QStringLiteral("SPI读出数据为：")+s);
  }else
    LOG_Append(QStringLiteral("SPI读操作失败，请重试"));
}

void MainWindow::on_btnSPI_Write_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  QByteArray SndBuf, dat;
  qint32 ret, len;

  dat.clear();
  dat.append(ui->txtSPI_RegAddress->text());
  if(dat.size()==2){
    dat.append(ui->txtSPI_Write->text().remove(nonHexRegex));
    len=dat.size();
    if(len%2==0){
      len>>=1;
      SndBuf[0]=NMC_COD_STA;
      SndBuf[1]=NMC_COD_STB;
      tmpI.W=len+1;
      SndBuf[NMC_SND_LNL]=tmpI.WB.L;
      SndBuf[NMC_SND_LNH]=tmpI.WB.H;
      SndBuf[NMC_SND_CMD]=NMC_SPI_CTL_WRC;
      for(int i=0; i<len; i++)
        SndBuf[NMC_SND_ARG+i]=dat.mid((i<<1),2).toUShort(&isOK,16);
      tmpI.W=CRC_CalcuStr((uchar *)SndBuf.mid(NMC_SND_CMD).data(), (len+1));
      SndBuf[NMC_SND_CMD+len+1]=tmpI.WB.L;
      SndBuf[NMC_SND_CMD+len+2]=tmpI.WB.H;
      SYS_Socket->write((const char *)SndBuf,SndBuf.size());
      ret = TCP_WaitOK();
    }else{
      SYS_warningBox->setText(QStringLiteral("指令格式有误，请检查！"));
      SYS_warningBox->exec();
    }
  }else{
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
  }
}

#pragma endregion } //SPI

#pragma endregion } //End TabI2C_SPI

//======== TabMIPI ============================================================
#pragma region TabMIPI {

void MainWindow::on_cmbMIPI_User_currentIndexChanged(int index)
{
  if(DSP_DSI.User[index]=="")
    ui->btnMIPI_User->setEnabled(false);
  else
    ui->btnMIPI_User->setEnabled(true);
}

void MainWindow::on_txtMIPI_Reset_textChanged()
{
  if(ui->txtMIPI_Reset->toPlainText().isEmpty())
    ui->btnMIPI_Reset->setEnabled(false);
  else
    ui->btnMIPI_Reset->setEnabled(true);
}

void MainWindow::on_txtMIPI_Test_textChanged()
{
  if(ui->txtMIPI_Test->toPlainText().isEmpty())
    ui->btnMIPI_Test->setEnabled(false);
  else
    ui->btnMIPI_Test->setEnabled(true);
}

void MainWindow::on_txtMIPI_Init_textChanged()
{
  if(ui->txtMIPI_Init->toPlainText().isEmpty())
    ui->btnMIPI_Init->setEnabled(false);
  else
    ui->btnMIPI_Init->setEnabled(true);
}

void MainWindow::on_txtMIPI_Exit_textChanged()
{
  if(ui->txtMIPI_Exit->toPlainText().isEmpty())
    ui->btnMIPI_Exit->setEnabled(false);
  else
    ui->btnMIPI_Exit->setEnabled(true);
}

void MainWindow::on_txtMIPI_RegAddress_textChanged(const QString &arg1)
{
  if(ui->txtMIPI_RegAddress->text().isEmpty()){
    ui->btnMIPI_Read->setEnabled(false);
    ui->btnMIPI_Write->setEnabled(false);
  }else{
    if(isInited&&(!ui->txtMIPI_ReadLen->text().isEmpty()))
      ui->btnMIPI_Read->setEnabled(true);
    if(!ui->txtMIPI_Write->text().isEmpty())
      ui->btnMIPI_Write->setEnabled(true);
  }
}

void MainWindow::on_txtMIPI_ReadLen_textChanged(const QString &arg1)
{
  if(ui->txtMIPI_ReadLen->text().isEmpty())
    ui->btnMIPI_Read->setEnabled(false);
  else if(!ui->txtMIPI_RegAddress->text().isEmpty())
    ui->btnMIPI_Read->setEnabled(true);
}

void MainWindow::on_txtMIPI_Write_textChanged(const QString &arg1)
{
  if(ui->txtMIPI_Write->text().isEmpty())
    ui->btnMIPI_Write->setEnabled(false);
  else
    if(!ui->txtMIPI_RegAddress->text().isEmpty())
      ui->btnMIPI_Write->setEnabled(true);
}

void MainWindow::on_ckbMIPI_Enable_stateChanged(int arg1)
{
  bool b = !!arg1;

  ui->cmbMIPI_CNTL->setEnabled(b);
  ui->btnMIPI_GetCNTL->setEnabled(b);
  ui->btnMIPI_SetCNTL->setEnabled(b);
  ui->cmbMIPI_VBG->setEnabled(b);
  ui->btnMIPI_GetVBG->setEnabled(b);
  ui->btnMIPI_SetVBG->setEnabled(b);
  ui->cmbMIPI_BGRV->setEnabled(b);
  ui->btnMIPI_GetBGRV->setEnabled(b);
  ui->btnMIPI_SetBGRV->setEnabled(b);
  ui->cmbMIPI_LADDER->setEnabled(b);
  ui->btnMIPI_GetLADDER->setEnabled(b);
  ui->btnMIPI_SetLADDER->setEnabled(b);
  ui->cmbMIPI_325M->setEnabled(b);
  ui->btnMIPI_Get325M->setEnabled(b);
  ui->btnMIPI_Set325M->setEnabled(b);
  ui->cmbMIPI_LP400->setEnabled(b);
  ui->btnMIPI_GetLP400->setEnabled(b);
  ui->btnMIPI_SetLP400->setEnabled(b);
  ui->cmbMIPI_400M->setEnabled(b);
  ui->btnMIPI_Get400M->setEnabled(b);
  ui->btnMIPI_Set400M->setEnabled(b);
  ui->cmbMIPI_645M->setEnabled(b);
  ui->btnMIPI_Get645M->setEnabled(b);
  ui->btnMIPI_Set645M->setEnabled(b);
  ui->cmbMIPI_MUX->setEnabled(b);
  ui->btnMIPI_GetMUX->setEnabled(b);
  ui->btnMIPI_SetMUX->setEnabled(b);
  ui->cmbMIPI_CRU->setEnabled(b);
  ui->btnMIPI_GetCRU->setEnabled(b);
  ui->btnMIPI_SetCRU->setEnabled(b);
  ui->cmbMIPI_CRD->setEnabled(b);
  ui->btnMIPI_GetCRD->setEnabled(b);
  ui->btnMIPI_SetCRD->setEnabled(b);
  ui->cmbMIPI_DRU0->setEnabled(b);
  ui->btnMIPI_GetDRU0->setEnabled(b);
  ui->btnMIPI_SetDRU0->setEnabled(b);
  ui->cmbMIPI_DRD0->setEnabled(b);
  ui->btnMIPI_GetDRD0->setEnabled(b);
  ui->btnMIPI_SetDRD0->setEnabled(b);
  ui->cmbMIPI_DRU1->setEnabled(b);
  ui->btnMIPI_GetDRU1->setEnabled(b);
  ui->btnMIPI_SetDRU1->setEnabled(b);
  ui->cmbMIPI_DRD1->setEnabled(b);
  ui->btnMIPI_GetDRD1->setEnabled(b);
  ui->btnMIPI_SetDRD1->setEnabled(b);
  ui->cmbMIPI_DRU2->setEnabled(b);
  ui->btnMIPI_GetDRU2->setEnabled(b);
  ui->btnMIPI_SetDRU2->setEnabled(b);
  ui->cmbMIPI_DRD2->setEnabled(b);
  ui->btnMIPI_GetDRD2->setEnabled(b);
  ui->btnMIPI_SetDRD2->setEnabled(b);
  ui->cmbMIPI_DRU3->setEnabled(b);
  ui->btnMIPI_GetDRU3->setEnabled(b);
  ui->btnMIPI_SetDRU3->setEnabled(b);
  ui->cmbMIPI_DRD3->setEnabled(b);
  ui->btnMIPI_GetDRD3->setEnabled(b);
  ui->btnMIPI_SetDRD3->setEnabled(b);
  ui->txtMIPI_LPX->setEnabled(b);
  ui->btnMIPI_GetLPX->setEnabled(b);
  ui->btnMIPI_SetLPX->setEnabled(b);
  ui->txtMIPI_ZERO->setEnabled(b);
  ui->btnMIPI_GetZERO->setEnabled(b);
  ui->btnMIPI_SetZERO->setEnabled(b);
  ui->txtMIPI_PREPARE->setEnabled(b);
  ui->btnMIPI_GetPREPARE->setEnabled(b);
  ui->btnMIPI_SetPREPARE->setEnabled(b);
  ui->txtMIPI_HSEXIT->setEnabled(b);
  ui->btnMIPI_GetHSEXIT->setEnabled(b);
  ui->btnMIPI_SetHSEXIT->setEnabled(b);
  ui->txtMIPI_TRAIL->setEnabled(b);
  ui->btnMIPI_GetTRAIL->setEnabled(b);
  ui->btnMIPI_SetTRAIL->setEnabled(b);
  ui->txtMIPI_POST->setEnabled(b);
  ui->btnMIPI_GetPOST->setEnabled(b);
  ui->btnMIPI_SetPOST->setEnabled(b);
//  ui->txtMIPI_ULPSEXIT->setEnabled(b);
//  ui->btnMIPI_GetULPSEXIT->setEnabled(b);
//  ui->btnMIPI_SetULPSEXIT->setEnabled(b);

  ui->cmbMIPI_Port->setEnabled(b);
  if(ui->cmbMIPI_Port->currentIndex() == 2)
    ui->ckbMIPI_PortSwap->setEnabled(b);
  else
    ui->ckbMIPI_PortSwap->setEnabled(false);
  ui->cmbMIPI_BusFormat->setEnabled(b);
  ui->cmbMIPI_Lanes->setEnabled(b);
  ui->txtMIPI_LaneRate->setEnabled(b);
  ui->scaMIPI_Mode->setEnabled(b);
  ui->ckbMIPI_UseDSC->setEnabled(b);
  ui->cmbMIPI_User->setEnabled(b);
  ui->txtMIPI_Reset->setEnabled(b);
  ui->txtMIPI_Test->setEnabled(b);
  ui->txtMIPI_RegAddress->setEnabled(b);
  ui->txtMIPI_ReadLen->setEnabled(b);
  ui->txtMIPI_Write->setEnabled(b);
  ui->txtMIPI_Init->setEnabled(b);
  ui->txtMIPI_Exit->setEnabled(b);
  ui->btnMIPI_Setup->setEnabled(b);
  if(DSP_DSI.User[ui->cmbMIPI_User->currentIndex()]=="")
    ui->btnMIPI_User->setEnabled(false);
  else
    ui->btnMIPI_User->setEnabled(b);
  ui->btnMIPI_InitEdit->setEnabled(b);
  ui->btnMIPI_ExitEdit->setEnabled(b);
  if((b)&&(!ui->txtMIPI_Reset->toPlainText().isEmpty()))
    ui->btnMIPI_Reset->setEnabled(true);
  else
    ui->btnMIPI_Reset->setEnabled(false);
  if((b)&&(!ui->txtMIPI_Test->toPlainText().isEmpty()))
    ui->btnMIPI_Test->setEnabled(true);
  else
    ui->btnMIPI_Test->setEnabled(false);
  if((b)&&(!ui->txtMIPI_Init->toPlainText().isEmpty()))
    ui->btnMIPI_Init->setEnabled(true);
  else
    ui->btnMIPI_Init->setEnabled(false);
  if((b)&&(!ui->txtMIPI_Exit->toPlainText().isEmpty()))
    ui->btnMIPI_Exit->setEnabled(true);
  else
    ui->btnMIPI_Exit->setEnabled(false);
  if((b)&&(!ui->txtMIPI_RegAddress->text().isEmpty())){
    if(ui->txtMIPI_ReadLen->text().isEmpty())
      ui->btnMIPI_Read->setEnabled(false);
    else
      ui->btnMIPI_Read->setEnabled(true);
   if(ui->txtMIPI_Write->text().isEmpty())
     ui->btnMIPI_Write->setEnabled(false);
   else
     ui->btnMIPI_Write->setEnabled(true);
  }else{
    ui->btnMIPI_Read->setEnabled(false);
    ui->btnMIPI_Write->setEnabled(false);
  }


  b=ui->ckbMIPI_UseDSC->isChecked();
  ui->txtDSC_SliceHeight->setEnabled(b);
  ui->txtDSC_SliceWidth->setEnabled(b);
  ui->txtDSC_Major->setEnabled(b);
  ui->txtDSC_Minor->setEnabled(b);
  ui->txtDSC_PPS->setEnabled(b);
  ui->btnMIPI_SetPPS->setEnabled(b);
  ui->btnMIPI_ImportPPS->setEnabled(b);
  ui->btnMIPI_ExportPPS->setEnabled(b);
  ui->tblwPPS->setEnabled(b);
  ui->tblwPPSBit->setEnabled(b);
}

void MainWindow::on_ckbMIPI_UseDSC_stateChanged(int arg1)
{
  bool b = !!arg1;

  ui->txtDSC_SliceHeight->setEnabled(b);
  ui->txtDSC_SliceWidth->setEnabled(b);
  ui->txtDSC_Major->setEnabled(b);
  ui->txtDSC_Minor->setEnabled(b);
  ui->txtDSC_PPS->setEnabled(b);
  ui->btnMIPI_SetPPS->setEnabled(b);
  ui->btnMIPI_ImportPPS->setEnabled(b);
  ui->btnMIPI_ExportPPS->setEnabled(b);
  ui->tblwPPS->setEnabled(b);
  ui->tblwPPSBit->setEnabled(b);
}

void MainWindow::on_cmbMIPI_Port_currentIndexChanged(int index)
{
  if (index == 2){
    ui->ckbMIPI_PortSwap->setEnabled(true);
  }else{
    ui->ckbMIPI_PortSwap->setEnabled(false);
    ui->ckbMIPI_PortSwap->setChecked(false);
  }
}

void MainWindow::on_btnMIPI_Setup_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  CFG_GetDSP_DSC();
  CFG_GetDSP_DSI();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_TST_CTL_SYN;
  SndBuf[NMC_SND_ARG]=NMC_TST_SYN_DSI;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Reset_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_DSI.Reset=ui->txtMIPI_Reset->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_DSI_CMD_RST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("DSI通道Reset指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Test_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_DSI.Test=ui->txtMIPI_Test->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_DSI_CMD_TST;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("DSI通道Test指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_User_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_DSI_CMD_USR+ui->cmbMIPI_User->currentIndex();
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("DSI通道User指令") +
             QString::number(ui->cmbSPI_User->currentIndex()) +
             QStringLiteral("已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_InitEdit_clicked()
{
  QString cnlText = ui->txtMIPI_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnlText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtMIPI_Init->setPlainText(newText);
  }
}

void MainWindow::on_btnMIPI_Init_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_DSI.Init=ui->txtMIPI_Init->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_DSI_CMD_INI;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("DSI通道Init指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_ExitEdit_clicked()
{
  QString cnText = ui->txtMIPI_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtMIPI_Exit->setPlainText(newText);
  }
}

void MainWindow::on_btnMIPI_Exit_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  DSP_DSI.Init=ui->txtMIPI_Init->toPlainText();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CMD;
  SndBuf[NMC_SND_ARG]=NMC_DSI_CMD_EXT;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("DSI通道Exit指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_Read_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];
  QByteArray rcvBuf;
  QString regAddr;
  quint16 len;
  qint32 ret;
  bool isOK;

  regAddr = ui->txtMIPI_RegAddress->text();
  if(regAddr.size()!=2){
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
    return;
  }
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=4;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_RDC;
  tmpI.W=ui->txtMIPI_ReadLen->text().toUShort();
  len = tmpI.W;
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  tmpI.W=regAddr.toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  tmpI.W=CRC_CalcuStr((uchar *)&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf, sizeof(SndBuf));
  ret = TCP_WaitData(rcvBuf,len);
  if(!ret){
    QString s = rcvBuf.left(len).toHex().toUpper();
    if(len>1)
      s.replace(QRegularExpression("(.{2})"), "\\1 ").trimmed();
    LOG_Append(QStringLiteral("MIPI-DSI读出数据为：")+s);
  }else
    LOG_Append(QStringLiteral("MIPI-DSI读操作失败，请重试"));
}

void MainWindow::on_btnMIPI_Write_clicked()
{
  bool isOK;
  WORD_BYTE tmpI;
  QByteArray SndBuf, dat;
  qint32 ret, len;

  dat.clear();
  dat.append(ui->txtMIPI_RegAddress->text());
  if(dat.size()==2){
    dat.append(ui->txtMIPI_Write->text().remove(nonHexRegex));
    len=dat.size();
    if(len%2==0){
      len>>=1;
      SndBuf[0]=NMC_COD_STA;
      SndBuf[1]=NMC_COD_STB;
      tmpI.W=len+1;
      SndBuf[NMC_SND_LNL]=tmpI.WB.L;
      SndBuf[NMC_SND_LNH]=tmpI.WB.H;
      SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_WRC;
      for(int i=0; i<len; i++)
        SndBuf[NMC_SND_ARG+i]=dat.mid((i<<1),2).toUShort(&isOK,16);
      tmpI.W=CRC_CalcuStr((uchar *)SndBuf.mid(NMC_SND_CMD).data(), (len+1));
      SndBuf[NMC_SND_CMD+len+1]=tmpI.WB.L;
      SndBuf[NMC_SND_CMD+len+2]=tmpI.WB.H;
      SYS_Socket->write((const char *)SndBuf,SndBuf.size());
      ret = TCP_WaitOK();
    }else{
      SYS_warningBox->setText(QStringLiteral("指令格式有误，请检查！"));
      SYS_warningBox->exec();
    }
  }else{
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
  }
}

void MainWindow::on_btnMIPI_SetPPS_clicked()
{
  WORD_BYTE tmpI;
  QByteArray SndBuf(136,0), pps;
  qint32 ret, len;
  int i;
  bool isOK;

  CFG_GetDSP_DSC();
  CFG_SavePanel();
  pps.append(ui->txtDSC_PPS->toPlainText().remove(nonHexRegex));
  len=pps.size();
  pps.append(256-len, 0);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=len+1;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_PPS;
  for(i=0;i<128;i++)
    SndBuf[NMC_SND_ARG+i]=pps.mid((i<<1),2).toUShort(&isOK,16);
  tmpI.W=CRC_CalcuStr((uchar *)SndBuf.mid(NMC_SND_CMD).data(), (128+1));
  SndBuf[NMC_SND_CMD+128+1]=tmpI.WB.L;
  SndBuf[NMC_SND_CMD+128+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,(128+7));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnMIPI_ImportPPS_clicked()
{
  QString fileName =
      QFileDialog::getOpenFileName(this,
                                   QStringLiteral("导入PPS数据"),
                                   SYS_AppPath+"/pps",
                                   QObject::tr("PPS Files (*.pps);;All Files (*)"));

  if(!fileName.isEmpty()){
    QFile file(fileName);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      QTextStream in(&file);
      ui->txtDSC_PPS->setPlainText(in.readAll());
      file.close();
      SYS_informationBox->setText(QStringLiteral("PPS数据已导入"));
      SYS_informationBox->exec();
    } else {
      SYS_warningBox->setText(QStringLiteral("无法打开文件，请检查！"));
      SYS_warningBox->exec();
    }
  }
}

void MainWindow::on_btnMIPI_ExportPPS_clicked()
{
  QString fileName =
      QFileDialog::getSaveFileName(this,
                                   QStringLiteral("导出PPS数据"),
                                   SYS_AppPath+"/pps",
                                   QStringLiteral("PPS Files (*.pps);;All Files (*)"));
  if(!fileName.isEmpty()){
    QFile file(fileName);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
      QTextStream stream(&file);
      stream << ui->txtDSC_PPS->toPlainText().toUpper();
      file.close();
      SYS_informationBox->setText(QStringLiteral("PPS数据已导出"));
      SYS_informationBox->exec();
    } else {
      SYS_warningBox->setText(QStringLiteral("无法打开文件，请检查！"));
      SYS_warningBox->exec();
    }
  }
}

void MainWindow::txtPPStotblwPPSBit()
{
  bool isOK;
  QByteArray pps,d;
  QString str;
  int i;

  pps.append(ui->txtDSC_PPS->toPlainText().remove(nonHexRegex));
  pps.append(256-pps.size(), 0);
  str=pps.toHex();
  for(i=0;i<128;i++){
    d[0] = pps.mid((i<<1),2).toUShort(&isOK,16);
    str=d.toHex().toUpper();
    ui->tblwPPSBit->item(i,0)->setText(str);
  }
}

void MainWindow::on_txtDSC_PPS_textChanged()
{
  if(!is_tblwPPS_Edit&&!is_tblwPPSBit_Edit)
  {
    is_txtPPS_Edit=true;
    txtPPStotblwPPSBit();
    is_txtPPS_Edit=false;
  }
}

#pragma endregion } //End TabMIPI

//======== TabPPS =============================================================
#pragma region TabPPS {

void MainWindow::tblwPPStotblwPPSBit(int row)
{
  bool isOK;
  WORD_BYTE tmpI;
  uchar c,d;

  switch(row){
    case 0:    //PPS0[7:4]
      c=ui->tblwPPSBit->item(0,0)->text().toUShort(&isOK,16)&0x000F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(0,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 1:    //PPS0[3:0]
      c=ui->tblwPPSBit->item(0,0)->text().toUShort(&isOK,16)&0x00F0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x000F;
      c|=d;
      ui->tblwPPSBit->item(0,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 2:    //PPS1
    case 3:    //PPS2
      ui->tblwPPSBit->item(row-1,0)->setText(ui->tblwPPS->item(row,3)->text().toUpper());
      break;
    case 4:    //PPS3[7:4]
      c=ui->tblwPPSBit->item(3,0)->text().toUShort(&isOK,16)&0x000F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(3,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 5:    //PPS4[3:0]
      c=ui->tblwPPSBit->item(3,0)->text().toUShort(&isOK,16)&0x00F0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x000F;
      c|=d;
      ui->tblwPPSBit->item(3,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 6:    //PPS4[7:6]
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x003F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=6;
      c|=d;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 7:    //PPS[5]
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x00DF;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 8:    //PPS4[4]
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x00EF;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 9:    //PPS[3]
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x00F7;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      d<<=3;
      c|=d;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 10:  //PPS4[2]
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x00FB;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      d<<=2;
      c|=d;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 11:  //PPS4[1:0]+PPS5[7:0]
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      c=ui->tblwPPSBit->item(4,0)->text().toUShort(&isOK,16)&0x00FC;
      c|=tmpI.WB.H&0x03;
      ui->tblwPPSBit->item(4,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(5,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
      c=6+(row-12)*2;
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(c,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(c+1,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 17:
      c=ui->tblwPPSBit->item(16,0)->text().toUShort(&isOK,16)&0x0003;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=2;
      c|=d;
      ui->tblwPPSBit->item(16,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;      
    case 18:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      c=ui->tblwPPSBit->item(16,0)->text().toUShort(&isOK,16)&0x00FC;
      c|=tmpI.WB.H&0x03;
      ui->tblwPPSBit->item(16,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(17,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 19:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(18,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(19,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 20:    //PPS20[7:0]+PPS21[7:6]
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      tmpI.W<<=6;
      c=ui->tblwPPSBit->item(21,0)->text().toUShort(&isOK,16)&0x003F;
      c|=tmpI.WB.L;
      ui->tblwPPSBit->item(20,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(21,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 21:    //PPS21[5:0]
      c=ui->tblwPPSBit->item(21,0)->text().toUShort(&isOK,16)&0x00C0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x003F;
      c|=d;
      ui->tblwPPSBit->item(21,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 22:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(22,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(23,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 23:
      c=ui->tblwPPSBit->item(24,0)->text().toUShort(&isOK,16)&0x000F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(24,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 24:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      c=ui->tblwPPSBit->item(24,0)->text().toUShort(&isOK,16)&0x00F0;
      c|=tmpI.WB.H&0x0F;
      ui->tblwPPSBit->item(24,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(25,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 25:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d=tmpI.WB.L&0x0007;
      tmpI.W>>=3;
      ui->tblwPPSBit->item(26,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      c=ui->tblwPPSBit->item(27,0)->text().toUShort(&isOK,16)&0x001F;
      c|=d<<5;
      ui->tblwPPSBit->item(27,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 26:
      c=ui->tblwPPSBit->item(27,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x001F;
      c|=d;
      ui->tblwPPSBit->item(27,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 27:
    case 28:
    case 29:
    case 30:
      c=28+(row-27)*2;
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(c,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(c+1,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 31:
      c=ui->tblwPPSBit->item(36,0)->text().toUShort(&isOK,16)&0x001F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(36,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 32:
      c=ui->tblwPPSBit->item(36,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x001F;
      c|=d;
      ui->tblwPPSBit->item(36,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 33:
      c=ui->tblwPPSBit->item(37,0)->text().toUShort(&isOK,16)&0x001F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(37,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 34:
      c=ui->tblwPPSBit->item(37,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x001F;
      c|=d;
      ui->tblwPPSBit->item(37,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 35:
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(38,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(39,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 36:
      c=ui->tblwPPSBit->item(40,0)->text().toUShort(&isOK,16)&0x000F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(40,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 37:
      c=ui->tblwPPSBit->item(40,0)->text().toUShort(&isOK,16)&0x00F0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x000F;
      c|=d;
      ui->tblwPPSBit->item(40,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 38:
      c=ui->tblwPPSBit->item(41,0)->text().toUShort(&isOK,16)&0x001F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(41,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 39:
      c=ui->tblwPPSBit->item(41,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x001F;
      c|=d;
      ui->tblwPPSBit->item(41,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 40:
      c=ui->tblwPPSBit->item(42,0)->text().toUShort(&isOK,16)&0x001F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(42,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 41:
      c=ui->tblwPPSBit->item(42,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001F;
      c|=d;
      ui->tblwPPSBit->item(42,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 42:
      c=ui->tblwPPSBit->item(43,0)->text().toUShort(&isOK,16)&0x000F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=4;
      c|=d;
      ui->tblwPPSBit->item(43,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 43:
      c=ui->tblwPPSBit->item(43,0)->text().toUShort(&isOK,16)&0x00F0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x000F;
      c|=d;
      ui->tblwPPSBit->item(43,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
      ui->tblwPPSBit->item(row,0)->setText(ui->tblwPPS->item(row,3)->text().toUpper());
      break;
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
      c=58+(row-58)*2;
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(c,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(c+1,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    case 73:
      c=ui->tblwPPSBit->item(88,0)->text().toUShort(&isOK,16)&0x0003;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=2;
      c|=d;
      ui->tblwPPSBit->item(88,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 74:
      c=ui->tblwPPSBit->item(88,0)->text().toUShort(&isOK,16)&0x00FD;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      d<<=1;
      c|=d;
      ui->tblwPPSBit->item(88,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 75:
      c=ui->tblwPPSBit->item(88,0)->text().toUShort(&isOK,16)&0x00FE;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x0001;
      c|=d;
      ui->tblwPPSBit->item(88,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 76:
      c=ui->tblwPPSBit->item(89,0)->text().toUShort(&isOK,16)&0x001F;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      d<<=5;
      c|=d;
      ui->tblwPPSBit->item(89,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 77:
      c=ui->tblwPPSBit->item(89,0)->text().toUShort(&isOK,16)&0x00E0;
      d=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16)&0x001F;
      c|=d;
      ui->tblwPPSBit->item(89,0)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 78:
    case 79:
      c=90+(row-78)*2;
      tmpI.W=ui->tblwPPS->item(row,3)->text().toUShort(&isOK,16);
      ui->tblwPPSBit->item(c,0)->setText(QString("%1").arg(tmpI.WB.H,2,16,QLatin1Char('0')).toUpper());
      ui->tblwPPSBit->item(c+1,0)->setText(QString("%1").arg(tmpI.WB.L,2,16,QLatin1Char('0')).toUpper());
      break;
    default:
      break;
  }
}

void MainWindow::tblwPPSBittotblwPPS(int row)
{
  bool isOK;
  WORD_BYTE tmpI;
  uchar c,d;

  switch(row){
    case 0:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x000F;
      c=(c&0x00F0)>>4;
      ui->tblwPPS->item(0,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(1,3)->setText(QString::number(d,16).toUpper());
      break;
    case 1:
    case 2:
      ui->tblwPPS->item(row+1,3)->setText(ui->tblwPPSBit->item(row,0)->text().toUpper());
      break;
    case 3:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x000F;
      c=(c&0x00F0)>>4;
      ui->tblwPPS->item(4,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(5,3)->setText(QString::number(d,16).toUpper());
      break;
    case 4:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      tmpI.W=ui->tblwPPS->item(11,3)->text().toUShort(&isOK,16);
      d=(c&0x00C0)>>6;
      ui->tblwPPS->item(6,3)->setText(QString::number(d,16).toUpper());
      if(c&0x20)
        ui->tblwPPS->item(7,3)->setText("1");
      else
        ui->tblwPPS->item(7,3)->setText("0");
      if(c&0x10)
        ui->tblwPPS->item(8,3)->setText("1");
      else
        ui->tblwPPS->item(8,3)->setText("0");
      if(c&0x08)
        ui->tblwPPS->item(9,3)->setText("1");
      else
        ui->tblwPPS->item(9,3)->setText("0");
      if(c&0x04)
        ui->tblwPPS->item(10,3)->setText("1");
      else
        ui->tblwPPS->item(10,3)->setText("0");
      tmpI.WB.H=c&0x03;
      ui->tblwPPS->item(11,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 5:
      tmpI.W=ui->tblwPPS->item(11,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(11,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
      c=(row-6)/2+12;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
      c=(row-7)/2+12;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 16:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      tmpI.W=ui->tblwPPS->item(18,3)->text().toUShort(&isOK,16);
      d=(c&0x00FC)>>2;
      ui->tblwPPS->item(17,3)->setText(QString::number(d,16).toUpper());
      tmpI.WB.H=c&0x03;
      ui->tblwPPS->item(18,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 17:
      tmpI.W=ui->tblwPPS->item(18,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(18,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 18:
      tmpI.W=ui->tblwPPS->item(19,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(19,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 19:
      tmpI.W=ui->tblwPPS->item(19,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(19,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 20:
      tmpI.W=ui->tblwPPS->item(20,3)->text().toUShort(&isOK,16);
      c=tmpI.WB.L&0x0003;
      tmpI.W=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16)<<2;
      tmpI.WB.L|=c;
      ui->tblwPPS->item(20,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 21:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      tmpI.W=ui->tblwPPS->item(20,3)->text().toUShort(&isOK,16);
      tmpI.WB.L&=0xFC;
      tmpI.WB.L|=(c&0x00C0)>>6;
      c&=0x003F;
      ui->tblwPPS->item(20,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      ui->tblwPPS->item(21,3)->setText(QString::number(c,16).toUpper());
      break;
    case 22:
      tmpI.W=ui->tblwPPS->item(22,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(22,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 23:
      tmpI.W=ui->tblwPPS->item(22,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(22,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 24:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      tmpI.W=ui->tblwPPS->item(24,3)->text().toUShort(&isOK,16);
      d=(c&0x00F0)>>4;
      tmpI.WB.H=(c&0x000F);
      ui->tblwPPS->item(23,3)->setText(QString::number(d,16).toUpper());
      ui->tblwPPS->item(24,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 25:
      tmpI.W=ui->tblwPPS->item(24,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(24,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 26:
      tmpI.W=ui->tblwPPS->item(25,3)->text().toUShort(&isOK,16);
      c=tmpI.WB.L&0x0007;
      tmpI.W=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      tmpI.W&=0x00FF;
      tmpI.W<<=3;
      tmpI.W|=c;
      ui->tblwPPS->item(25,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      break;
    case 27:
      tmpI.W=ui->tblwPPS->item(25,3)->text().toUShort(&isOK,16);
      tmpI.W&=0x00F8;
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=(c&0x00E0)>>5;
      tmpI.W|=d;
      c&=0x001F;
      ui->tblwPPS->item(25,3)->setText(QString("%1").arg(tmpI.W,3,16,QLatin1Char('0')).toUpper());
      ui->tblwPPS->item(26,3)->setText(QString("%1").arg(c,2,16,QLatin1Char('0')).toUpper());
      break;
    case 28:
    case 30:
    case 32:
    case 34:
      c=(row-28)/2+27;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 29:
    case 31:
    case 33:
    case 35:
      c=(row-29)/2+27;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 36:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x001F;
      c>>=5;
      ui->tblwPPS->item(31,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(32,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      break;
    case 37:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x001F;
      c>>=5;
      ui->tblwPPS->item(33,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(34,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      break;
    case 38:
      tmpI.W=ui->tblwPPS->item(35,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(35,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 39:
      tmpI.W=ui->tblwPPS->item(35,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(35,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 40:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x000F;
      c>>=4;
      ui->tblwPPS->item(36,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(37,3)->setText(QString::number(d,16).toUpper());
      break;
    case 41:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x001F;
      c>>=5;
      ui->tblwPPS->item(38,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(39,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      break;
    case 42:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x001F;
      c>>=5;
      ui->tblwPPS->item(40,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(41,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      break;
    case 43:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x000F;
      c>>=4;
      ui->tblwPPS->item(42,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(43,3)->setText(QString::number(d,16).toUpper());
      break;
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
      ui->tblwPPS->item(row,3)->setText(ui->tblwPPSBit->item(row,0)->text().toUpper());
      break;
    case 58:
    case 60:
    case 62:
    case 64:
    case 66:
    case 68:
    case 70:
    case 72:
    case 74:
    case 76:
    case 78:
    case 80:
    case 82:
    case 84:
    case 86:
      c=(row-58)/2+58;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 59:
    case 61:
    case 63:
    case 65:
    case 67:
    case 69:
    case 71:
    case 73:
    case 75:
    case 77:
    case 79:
    case 81:
    case 83:
    case 85:
    case 87:
      c=(row-59)/2+58;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 88:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c>>2;
      ui->tblwPPS->item(73,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      if(c&0x02)
        ui->tblwPPS->item(74,3)->setText("1");
      else
        ui->tblwPPS->item(74,3)->setText("0");
      if(c&0x01)
        ui->tblwPPS->item(75,3)->setText("1");
      else
        ui->tblwPPS->item(75,3)->setText("0");
      break;
    case 89:
      c=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      d=c&0x001F;
      c>>=5;
      ui->tblwPPS->item(76,3)->setText(QString::number(c,16).toUpper());
      ui->tblwPPS->item(77,3)->setText(QString("%1").arg(d,2,16,QLatin1Char('0')).toUpper());
      break;
    case 90:
    case 92:
      c=(row-90)/2+78;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.H=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    case 91:
    case 93:
      c=(row-91)/2+78;
      tmpI.W=ui->tblwPPS->item(c,3)->text().toUShort(&isOK,16);
      tmpI.WB.L=ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
      ui->tblwPPS->item(c,3)->setText(QString("%1").arg(tmpI.W,4,16,QLatin1Char('0')).toUpper());
      break;
    default:
      break;
  }
}

void MainWindow::tblwPPSBittotxtPPS()
{
  int i;
  QString str;

  ui->txtDSC_PPS->clear();
  for(i=0;i<127;i++)
  {
    str.append(ui->tblwPPSBit->item(i,0)->text());
    str.append(" ");
  }
  str.append(ui->tblwPPSBit->item(127,0)->text());
  ui->txtDSC_PPS->appendPlainText(str);
  ui->txtDSC_PPS->moveCursor(QTextCursor::Start);
}

void MainWindow::on_tblwPPS_cellChanged(int row, int column)
{
  if(!is_tblwPPS_Init){
    if((!is_tblwPPSBit_Edit)&&(column==3))
    {
      is_tblwPPS_Edit=true;
      tblwPPStotblwPPSBit(row);
      is_tblwPPS_Edit=false;
    }
  }
}

void MainWindow::on_tblwPPSBit_cellChanged(int row, int column)
{
  bool isOK;
  int i;
  QByteArray d;
  char c;

  if(!is_tblwPPSBit_Init){
    if(column==0)
    {
      is_tblwPPSBit_Edit=true;
      c = ui->tblwPPSBit->item(row,0)->text().toShort(&isOK,16);
      for(i=0;i<8;i++){
        if(c&BIT(i))
          ui->tblwPPSBit->item(row,8-i)->setText("1");
        else
          ui->tblwPPSBit->item(row,8-i)->setText("0");
      }
      is_tblwPPSBit_Edit=false;
      if(!is_txtPPS_Edit)
      {
        is_tblwPPSBit_Edit=true;
        tblwPPSBittotxtPPS();
        is_tblwPPSBit_Edit=false;
      }
      if(!is_tblwPPS_Edit)
      {
        is_tblwPPSBit_Edit=true;
        tblwPPSBittotblwPPS(row);
        is_tblwPPSBit_Edit=false;
      }
    }else{
      if(!is_tblwPPSBit_Edit){
        d[0] = ui->tblwPPSBit->item(row,0)->text().toUShort(&isOK,16);
        if(ui->tblwPPSBit->item(row,column)->text()=='1')
          d[0] = d[0]|BIT(8-column);
        else
          d[0] = d[0]&(~BIT(8-column));
        ui->tblwPPSBit->item(row,0)->setText(d.toHex().toUpper());
      }
    }
  }
}

#pragma endregion } //End TabPPS

//======== TabGAMMA ===========================================================
#pragma region TabGAMMA {

void MainWindow::CHP_CalcuGamma(quint32 rgb)
{
  bool isOK;
  WORD_BYTE tmpI,tmpJ;
  quint16 min,first,last,blen,bx;
  double ex, ax, val;
  QString name,c;
  int len,i,j;

  switch(rgb)
  {
    case 0:
      c="R";
      break;
    case 1:
      c="G";
      break;
    case 2:
      c="B";
      break;
  }
  switch(DSP_Gamma.Type)
  {
    case 0:
      name ="LE18_";
      break;
    case 1:
      name ="LE25O_";
      break;
    case 2:
      name ="LE25N_";
      break;
  }
  len=DSP_Gamma.Len;
  tmpI.W = this->findChild<QLineEdit *>(name+"L"+c+"1")->text().toUShort(&isOK,16);      //LEabc_LR1
  tmpJ.WB.L=tmpI.WB.H;
  tmpJ.WB.H=tmpI.WB.L;
  min = tmpJ.W;
  tmpI.W = this->findChild<QLineEdit *>(name+"R"+c+"1")->text().toUShort(&isOK,16);      //LEabc_RR1
  tmpJ.WB.L=tmpI.WB.H;
  tmpJ.WB.H=tmpI.WB.L;
  first = tmpJ.W;
  tmpI.W = this->findChild<QLineEdit *>(name+"L"+c+QString::number(len-1))
             ->text().toUShort(&isOK,16);  //LEabc_LRtop
  tmpJ.WB.L=tmpI.WB.H;
  tmpJ.WB.H=tmpI.WB.L;
  last = tmpJ.W;
  tmpI.W = this->findChild<QLineEdit *>(name+"R"+c+QString::number(len-1))
             ->text().toUShort(&isOK,16);
  tmpJ.WB.L=tmpI.WB.H;
  tmpJ.WB.H=tmpI.WB.L;
  blen = tmpJ.W;
  blen -= first;
  ex = this->findChild<QLineEdit *>(name+"R"+c+"0")->text().toDouble();
  len-=2;
  for(i=2;i<len;i++){
    tmpI.W = this->findChild<QLineEdit *>(name+"R"+c+QString::number(i))
             ->text().toUShort(&isOK,16);
    tmpJ.WB.L=tmpI.WB.H;
    tmpJ.WB.H=tmpI.WB.L;
    bx = tmpJ.W;
    ax=bx-first;
    ax/=blen;
    val=pow(ax,ex);
    ax=last-min;
    val=val*ax+min;
    tmpI.W=(quint16)val;
    tmpJ.WB.L=tmpI.WB.H;
    tmpJ.WB.H=tmpI.WB.L;
    this->findChild<QLineEdit *>(name+"L"+c+QString::number(i))->setText(QString("%1").arg(tmpJ.W,4,16,QChar('0')));
  }
}

void MainWindow::on_btn18SetR0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置18点GAMMA的R0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GR0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_R0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn18SetG0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置18点GAMMA的G0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GG0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_G0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn18SetB0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置18点GAMMA的B0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GB0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_B0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25OSetR0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置旧25点GAMMA的R0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GR0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_R0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25OSetG0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置旧25点GAMMA的G0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GG0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_G0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25OSetB0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置旧25点GAMMA的B0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GB0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_B0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25NSetR0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置新25点GAMMA的R0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GR0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_R0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25NSetG0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置新25点GAMMA的G0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GG0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_G0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btn25NSetB0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("您要设置新25点GAMMA的B0吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GM0;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GB0;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_B0指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btnSetRx_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      str=QStringLiteral("您要设置18点GAMMA的R1-R17吗？");
      break;
    case 1:
      str=QStringLiteral("您要设置旧25点GAMMA的R1-R24吗？");
      break;
    case 2:
      str=QStringLiteral("您要设置新25点GAMMA的R1-R24吗？");
      break;
  }
  SYS_questionBox->setText(str);
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CHP_CalcuGamma(0);
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GMX;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GRX;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_RX指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btnSetGx_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      str=QStringLiteral("您要设置18点GAMMA的G1-G17吗？");
      break;
    case 1:
      str=QStringLiteral("您要设置旧25点GAMMA的G1-G24吗？");
      break;
    case 2:
      str=QStringLiteral("您要设置新25点GAMMA的G1-G24吗？");
      break;
  }
  SYS_questionBox->setText(str);
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CHP_CalcuGamma(1);
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GMX;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GGX;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_GX指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btnSetBx_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];
  qint32 ret;
  QString str;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      str=QStringLiteral("您要设置18点GAMMA的B1-B17吗？");
      break;
    case 1:
      str=QStringLiteral("您要设置旧25点GAMMA的B1-B24吗？");
      break;
    case 2:
      str=QStringLiteral("您要设置新25点GAMMA的B1-B24吗？");
      break;
  }
  SYS_questionBox->setText(str);
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CHP_CalcuGamma(2);
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GMX;
    SndBuf[NMC_SND_ARG]=NMC_GMA_SET_GBX;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置GAMMA_BX指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btnGammaSetAll_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;
  QString str;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      str=QStringLiteral("您要设置18点GAMMA表吗？");
      break;
    case 1:
      str=QStringLiteral("您要设置旧25点GAMMA表吗？");
      break;
    case 2:
      str=QStringLiteral("您要设置新25点GAMMA表吗？");
      break;
  }
  SYS_questionBox->setText(str);
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CHP_CalcuGamma(0);
    CHP_CalcuGamma(1);
    CHP_CalcuGamma(2);
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_SET_GMA;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("设置全部GAMMA寄存器指令已发出"));
    ret = TCP_WaitOK();
  }
}

void MainWindow::on_btnGammaLtoR_clicked()
{
  QString name;
  int i, len = 0;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      name ="LE18_";
      len = 18;
      break;
    case 1:
      name ="LE25O_";
      len = 25;
      break;
    case 2:
      name ="LE25N_";
      len = 25;
      break;
  }
  for(i=1;i<len;i++){
    this->findChild<QLineEdit *>(name+"RR"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"LR"+QString::number(i))->text());
    this->findChild<QLineEdit *>(name+"RG"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"LG"+QString::number(i))->text());
    this->findChild<QLineEdit *>(name+"RB"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"LB"+QString::number(i))->text());
  }
}

void MainWindow::on_btnGammaRtoL_clicked()
{
  QString name;
  int i, len = 0;

  switch(ui->tabGamma->currentIndex())
  {
    case 0:
      name ="LE18_";
      len = 18;
      break;
    case 1:
      name ="LE25O_";
      len = 25;
      break;
    case 2:
      name ="LE25N_";
      len = 25;
      break;
  }
  for(i=1;i<len;i++){
    this->findChild<QLineEdit *>(name+"LR"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"RR"+QString::number(i))->text());
    this->findChild<QLineEdit *>(name+"LG"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"RG"+QString::number(i))->text());
    this->findChild<QLineEdit *>(name+"LB"+QString::number(i))->setText(this->findChild<QLineEdit *>(name+"RB"+QString::number(i))->text());
  }
}

void MainWindow::on_btnGammaImport_clicked()
{
  if (!import_gamma(this, ui->tabGamma)) {
    SYS_warningBox->setText(QStringLiteral("导入数据失败，请检查文件格式！"));
    SYS_warningBox->exec();
  }
}

void MainWindow::on_btnGammaExport_clicked()
{
  if (!export_gamma(this, ui->tabGamma)) {
    SYS_warningBox->setText(QStringLiteral("导出数据失败，请重试！"));
    SYS_warningBox->exec();
  }
}

void MainWindow::on_btnGammaRead_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  QByteArray RcvBuf;
  QString s,lbl;
  quint16 len,i;

  len=DSP_Gamma.Len*2*3;
  RcvBuf.resize(len+7);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_GMA;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("读入GAMMA指令开始执行"));
  if(!TCP_WaitData(RcvBuf,len)){
    s = RcvBuf.left(len).toHex().toUpper();
    for(i=0; i<DSP_Gamma.Len; i++){
      switch(DSP_Gamma.Type){
        case GMA_TYP_18P:
          lbl = "LE18_LR";
          break;
        case GMA_TYP_25N:
          lbl = "LE25N_LR";
          break;
        case GMA_TYP_25O:
          lbl = "LE25O_LR";
          break;
      }
      this->findChild<QLineEdit *>(lbl+QString::number(i))->setText(s.mid(i*4,4));
    }
    s.remove(0,DSP_Gamma.Len*4);
    for(i=0; i<DSP_Gamma.Len; i++){
      switch(DSP_Gamma.Type){
        case GMA_TYP_18P:
          lbl = "LE18_LG";
          break;
        case GMA_TYP_25N:
          lbl = "LE25N_LG";
          break;
        case GMA_TYP_25O:
          lbl = "LE25O_LG";
          break;
      }
      this->findChild<QLineEdit *>(lbl+QString::number(i))->setText(s.mid(i*4,4));
    }
    s.remove(0,DSP_Gamma.Len*4);
    for(i=0; i<DSP_Gamma.Len; i++){
      switch(DSP_Gamma.Type){
        case GMA_TYP_18P:
          lbl = "LE18_LB";
          break;
        case GMA_TYP_25N:
          lbl = "LE25N_LB";
          break;
        case GMA_TYP_25O:
          lbl = "LE25O_LB";
          break;
      }
      this->findChild<QLineEdit *>(lbl+QString::number(i))->setText(s.mid(i*4,4));
    }
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
  }
  LOG_Append(QStringLiteral("读入GAMMA指令执行完毕"));
}

void MainWindow::on_btnGammaWrite_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  SYS_questionBox->setText(QStringLiteral("将GAMMA表写入EEPROM吗？"));
  ret = SYS_questionBox->exec();
  if(ret == QMessageBox::Yes){
    CFG_GetDSP_Gamma();
    CFG_SavePanel();
    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x01;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_PNL_PRM_GMA;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
    SndBuf[NMC_SND_ARG]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    LOG_Append(QStringLiteral("烧写GAMMA指令已发出"));
    ret = TCP_WaitOK();
  }
}

#pragma endregion } //End TabGAMMA

//======== TabEEPROM ===========================================================
#pragma region EEPROM {

void MainWindow::ERM_ClearBackground()
{
  QTableWidget *t;
  QString s;
  int len,row;
  int i,j;

  for(i=0;i<4;i++){
    t = this->findChild<QTableWidget *>("tblwChip_"+QString::number(i));
    len = DSP_Eeprom.DataLen/16;
    for(row=0;row<len;row++){
      for(j=1;j<17;j++){
        t->item(row,j)->setBackground(QBrush());
      }
    }
  }
}

void MainWindow::on_btnChipReadREG_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  QByteArray RcvBuf;
  QString s;
  quint16 len,i;

  len=DSP_Eeprom.DataLen*4;
  RcvBuf.resize(len+7);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_REG;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("读入全片寄存器指令开始执行"));
  if(!TCP_WaitData(RcvBuf,len)){
    s = RcvBuf.left(len).toHex().toUpper();
    len=DSP_Eeprom.DataLen<<1;
    for(i=0;i<4;i++){
      DSP_Eeprom.ChipData[i]=s.left(len);
      s.remove(0,len);
    }
    CFG_SetDSP_ChipData();
//?    CFG_SavePanel();
  }
  LOG_Append(QStringLiteral("读入全片寄存器指令执行完毕"));
}

void MainWindow::on_btnChipWriteREG_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  qint32 ret;

  ERM_ClearBackground();
  CFG_GetDSP_ChipData();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_REG;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("设置全片寄存器指令已发出"));
  ret = TCP_WaitOK();
}

void MainWindow::on_btnChipReadERM_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  QByteArray RcvBuf;
  QString s;
  quint16 len,i;

  len=DSP_Eeprom.DataLen*4;
  RcvBuf.resize(len+7);
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_INF_ERM;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("读入全片EEPROM指令开始执行"));
  if(!TCP_WaitData(RcvBuf,len)){
    s = RcvBuf.left(len).toHex().toUpper();
    len=DSP_Eeprom.DataLen<<1;
    for(i=0;i<4;i++){
      DSP_Eeprom.ChipData[i]=s.left(len);
      s.remove(0,len);
    }
    CFG_SetDSP_ChipData();
//?    CFG_SavePanel();
  }
  LOG_Append(QStringLiteral("读入全片EEPROM指令执行完毕"));
}

void MainWindow::on_btnChipWriteERM_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[7];
  QByteArray RcvBuf;
  qint32 ret;

  ERM_ClearBackground();
  CFG_GetDSP_ChipData();
  CFG_SavePanel();
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x01;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_PNL_SET_ERM;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],1);
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  LOG_Append(QStringLiteral("烧写全片EEPROM指令已发出"));
  ret = TCP_WaitData(RcvBuf,2);
}

void MainWindow::on_btnChipImport_clicked()
{
  int i;

  QString fileName =
      QFileDialog::getOpenFileName(this,
                                   QStringLiteral("导入OLED烧写数据"),
                                   SYS_AppPath+"/chip",
                                   QObject::tr("ROM Files (*.rom);;All Files (*)"));

  if(!fileName.isEmpty()){
    QFile file(fileName);
    QString s;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      QTextStream in(&file);
      s = in.readAll();
      file.close();
      QRegularExpression re("(\\n\\n)+");
      QStringList parts = s.split(re);
      for (i=0;i<4;i++){
        DSP_Eeprom.ChipData[i] = parts[i];
        DSP_Eeprom.ChipData[i].remove(preHexRegex);
        DSP_Eeprom.ChipData[i].remove(nonHexRegex);
      }
      CFG_SetDSP_ChipData();
      SYS_informationBox->setText(QStringLiteral("OLED全片初始化数据已导入"));
      SYS_informationBox->exec();
    } else {
      SYS_warningBox->setText(QStringLiteral("无法打开文件，请检查！"));
      SYS_warningBox->exec();
    }
  }
}

void MainWindow::on_btnChipExport_clicked()
{
  QString s;
  int row,len;
  int i,j;

  QString fileName =
      QFileDialog::getSaveFileName(this,
                                   QStringLiteral("导出OLED全片初始化数据"),
                                   SYS_AppPath+"/chip",
                                   QStringLiteral("ROM Files (*.rom);;All Files (*)"));
  if(!fileName.isEmpty()){
    QFile file(fileName);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
      QTextStream stream(&file);
      CFG_GetDSP_ChipData();
      len=DSP_Eeprom.DataLen/16;
      for(i=0;i<4;i++){
        for(row=0;row<len;row++){
          for(j=0;j<15;j++){
            s = DSP_Eeprom.ChipData[i].mid((row*16+j)<<1,2) + ' ';
            stream << s;
          }
          s = DSP_Eeprom.ChipData[i].mid((row*16+j)<<1,2) + '\n';
          stream << s;
        }
        stream << '\n';
      }
      file.close();
      SYS_informationBox->setText(QStringLiteral("OLED全片初始化已导出"));
      SYS_informationBox->exec();
    } else {
      SYS_warningBox->setText(QStringLiteral("无法打开文件，请检查！"));
      SYS_warningBox->exec();
    }
  }
}

#pragma endregion } // EEPROM

//======== Debug Area =========================================================
void MainWindow::on_btnDebug_toLP_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_LPM;
  SndBuf[NMC_SND_ARG]=1;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnDebug_toHS_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_LPM;
  SndBuf[NMC_SND_ARG]=0;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnDebug_CRTCOff_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CRT;
  SndBuf[NMC_SND_ARG]=0;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnDebug_CRTCOn_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[8];

  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=0x02;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_CRT;
  SndBuf[NMC_SND_ARG]=1;
  tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
  TCP_WaitOK();
}

void MainWindow::on_btnDebug_Mode_0_clicked()
{
  WORD_BYTE tmpI;
  uchar SndBuf[10];
  QByteArray rcvBuf;
  QString regAddr;
  quint16 len;
  qint32 ret;
  bool isOK;

  regAddr = ui->txtMIPI_RegAddress->text();
  if(regAddr.size()!=2){
    SYS_warningBox->setText(QStringLiteral("寄存器地址有误，请检查！"));
    SYS_warningBox->exec();
    return;
  }
  SndBuf[0]=NMC_COD_STA;
  SndBuf[1]=NMC_COD_STB;
  SndBuf[NMC_SND_LNL]=4;
  SndBuf[NMC_SND_LNH]=0x00;
  SndBuf[NMC_SND_CMD]=NMC_DSI_CTL_RDC;
  tmpI.W=ui->txtMIPI_ReadLen->text().toUShort();
  len = tmpI.W;
  SndBuf[NMC_SND_ARG]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+1]=tmpI.WB.H;
  tmpI.W=regAddr.toUShort(&isOK,16);
  SndBuf[NMC_SND_ARG+2]=tmpI.WB.L;
  tmpI.W=CRC_CalcuStr((uchar *)&SndBuf[NMC_SND_CMD],4);
  SndBuf[NMC_SND_ARG+3]=tmpI.WB.L;
  SndBuf[NMC_SND_ARG+4]=tmpI.WB.H;
  SYS_Socket->write((const char *)SndBuf, sizeof(SndBuf));
  ret = TCP_WaitData(rcvBuf,len);
  if(!ret){
    QString s = rcvBuf.left(len).toHex().toUpper();
    if(len>1)
      s.replace(QRegularExpression("(.{2})"), "\\1 ").trimmed();
    LOG_Append(QStringLiteral("MIPI-DSI读出数据为：")+s);
  }else
    LOG_Append(QStringLiteral("MIPI-DSI读操作失败，请重试"));
}

void MainWindow::on_btnDebug_Mode_1_clicked()
{
  int dat[128]={
    0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x1A, 0x5A, 0x47, 0x5A, 0x30, 0x36, 0x35, 0x00,
    0x1C, 0x01, 0x03, 0x80, 0x50, 0x2D, 0x78, 0x0A, 0x0D, 0xC9, 0xA0, 0x57, 0x47, 0x98, 0x27, 0x12,
    0x48, 0x4C, 0x20, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x3A, 0x80, 0x18, 0x71, 0x38, 0x2D, 0x40, 0x58, 0x2C, 0x45,
    0x00, 0x50, 0x2D, 0x31, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0xFD, 0x00, 0x38, 0x4B, 0x1E, 0x51,
    0x0A, 0x00, 0x0A, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00, 0xFC, 0x00, 0x47, 0x5A,
    0x30, 0x36, 0x35, 0x0A, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
               };
  quint8 d=0;
  int i;

  for(i=0;i<128;i++)
    d += dat[i];
  qDebug()<<d;
}

void MainWindow::on_btnDebug_Mode_2_clicked()
{
    WORD_BYTE tmpI;
    uchar SndBuf[8];

    SndBuf[0]=NMC_COD_STA;
    SndBuf[1]=NMC_COD_STB;
    SndBuf[NMC_SND_LNL]=0x02;
    SndBuf[NMC_SND_LNH]=0x00;
    SndBuf[NMC_SND_CMD]=NMC_TST_CTL_VOP;
    SndBuf[NMC_SND_ARG]=DSP_VOP_QSPI;
    tmpI.W=CRC_CalcuStr(&SndBuf[NMC_SND_CMD],2);
    SndBuf[NMC_SND_ARG+1]=tmpI.WB.L;
    SndBuf[NMC_SND_ARG+2]=tmpI.WB.H;
    SYS_Socket->write((const char *)SndBuf,sizeof(SndBuf));
    TCP_WaitOK();
}
