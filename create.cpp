#include "create.h"

create::create(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::create)
{
  int i;

  ui->setupUi(this);
  this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);

  currentIndex = 0;
  updateButtons();

  // 默认选中 chkPanel 和 chkIO，并禁用它们
  ui->chkPanel->setEnabled(false);
  ui->chkPanel->setChecked(true);
  ui->chkIO->setEnabled(false);
  ui->chkIO->setChecked(true);

  // 初始化页面显示逻辑
  currentIndex = 0;
  updateButtons();

  is_tblwOutput_Move=false;
  is_tblwInput_Move=false;

  validatorDigi = new QRegularExpressionValidator(digiRegex, this);
  ui->txtPCLK->setValidator(validatorDigi);
  ui->txtSPI_Speed->setValidator(validatorDigi);
  ui->txtMIPI_LaneRate->setValidator(validatorDigi);

  validatorLE = new QRegularExpressionValidator(hexRegexLE, this);
  ui->txtFrameStart->setValidator(validatorLE);
  ui->txtLineStart->setValidator(validatorLE);
  ui->txtLineHide->setValidator(validatorLE);
  ui->txtI2C_DevAddress->setValidator(validatorLE);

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

  for(i=0; i<DSP_GPIO.count(); i++){
    ui->cmbI2C_SDA->addItem(DSP_GPIO[i].PinName);
    ui->cmbI2C_SCL->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_MOSI->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_MISO->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_SCLK->addItem(DSP_GPIO[i].PinName);
    ui->cmbSPI_CS->addItem(DSP_GPIO[i].PinName);
  }

  I2C_SetPort(0);
  SPI_SetPort(0);

  ui->tblwOutput->setColumnWidth(0,80);
  ui->tblwOutput->setColumnWidth(1,180);
  ui->tblwOutput->setColumnWidth(2,180);

  ui->tblwInput->setColumnWidth(0,80);
  ui->tblwInput->setColumnWidth(1,180);
  ui->tblwInput->setColumnWidth(2,180);

}

create::~create()
{
  delete ui;
}

void create::initializePages()
{
  selectedPages.clear();

  // 页面顺序由 objectName 决定
  QMap<QString, int> pageMap;
  for (int i = 0; i < ui->stackedWidget->count(); ++i) {
    QWidget *page = ui->stackedWidget->widget(i);
    pageMap[page->objectName()] = i;
  }

  // 按顺序添加页面
  if (pageMap.contains("init")) {
    selectedPages.append(pageMap["init"]); // init 页面（始终包含）
  }
  if (pageMap.contains("panel")) {
    selectedPages.append(pageMap["panel"]); // panel 页面（始终包含）
  }

  // 根据复选框状态动态添加页面
  if (ui->chkI2C->isChecked() && pageMap.contains("I2C")) {
    selectedPages.append(pageMap["I2C"]);
  }
  if (ui->chkSPI->isChecked() && pageMap.contains("SPI")) {
    selectedPages.append(pageMap["SPI"]);
  }
  if (ui->chkMIPI->isChecked() && pageMap.contains("MIPI")) {
    selectedPages.append(pageMap["MIPI"]);
  }

  if (pageMap.contains("IO")) {
    selectedPages.append(pageMap["IO"]); // io 页面（始终包含）
  }
  if (pageMap.contains("finish")) {
    selectedPages.append(pageMap["finish"]); // finish 页面（始终包含）
  }

  // 设置初始页面
  currentIndex = 0; // 从 init 页面开始
  if (!selectedPages.isEmpty()) {
    ui->stackedWidget->setCurrentIndex(selectedPages[currentIndex]);
  }
  updateButtons();

  // 调试输出
  qDebug() << "Selected pages:" << selectedPages;
}

bool create::eventFilter(QObject *obj, QEvent *e)
{
  if((obj == ui->txtI2C_Reset)
   ||(obj == ui->txtI2C_Init)
   ||(obj == ui->txtI2C_Exit)
   ||(obj == ui->txtSPI_Reset)
   ||(obj == ui->txtSPI_Init)
   ||(obj == ui->txtSPI_Exit)
   ||(obj == ui->txtMIPI_Reset)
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
  return create::eventFilter(obj, e);
}

void create::on_btnCancel_clicked()
{
  reject();
}

void create::on_btnPrevious_clicked()
{
  if (currentIndex > 0) {
    currentIndex--;
    ui->stackedWidget->setCurrentIndex(selectedPages[currentIndex]); // 使用映射页面索引
    updateButtons();
  }
}

void create::on_btnNext_clicked()
{
  if (currentIndex == 0) {
    // 初始化选择逻辑
    initializePages();
    currentIndex++;
  } else if(currentIndex == 1){
    if(ui->txtPanelName->text()==""){
      SYS_warningBox->setText(QStringLiteral("被测屏没有命名，请输入"));
      SYS_warningBox->exec();
      ui->txtPanelName->setFocus();
    }else
      currentIndex++;
  }else if (currentIndex == selectedPages.size() - 1) {
    savePanelPageData();
    saveI2CPageData();
    saveSPIPageData();
    saveMIPIPageData();
    saveIOPageData();
    accept(); // 完成操作
  } else
    currentIndex++;
  ui->stackedWidget->setCurrentIndex(selectedPages[currentIndex]);
  updateButtons();
}

void create::updateButtons()
{
  int pageCount = selectedPages.size(); // 使用选中的页面数量
  ui->btnPrevious->setVisible(currentIndex > 0); // 首页面隐藏“上一步”
  if (currentIndex == pageCount - 1) {
    ui->btnNext->setText(QStringLiteral("完成"));
  } else
    ui->btnNext->setText(QStringLiteral("下一步"));
}

void create::savePanelPageData()
{
  bool isOK;

  DSP_Base.PanelName = ui->txtPanelName->text();
  DSP_Base.ConfigPort = ui->cmbConfigPort->currentIndex();
  DSP_Base.VideoPort = ui->cmbVideoPort->currentIndex();

  DSP_Panel.ResetDelay = ui->sbxResetDelay->value();
  DSP_Panel.EnableDelay = ui->sbxEnableDelay->value();
  DSP_Panel.PrepareDelay = ui->sbxPrepareDelay->value();
  DSP_Panel.InitDelay = ui->sbxInitDelay->value();
  DSP_Panel.UnprepareDelay = ui->sbxUnprepareDelay->value();
  DSP_Panel.DisableDelay = ui->sbxDisableDelay->value();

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

  DSP_QSPI.PixelFormat = ui->cmbPixelFormat->currentIndex();
  DSP_QSPI.ColorOrder = ui->cmbColorOrder->currentIndex();
  DSP_QSPI.GreyBright = ui->sbxGreyBright->value();
  DSP_QSPI.GreyContrast = ui->sbxGreyContrast->value();
  DSP_QSPI.FrameStart = ui->txtFrameStart->text().toUShort(&isOK,16);
  DSP_QSPI.LineStart = ui->txtLineStart->text().toUShort(&isOK,16);
  DSP_QSPI.LineHide = ui->txtLineHide->text().toUShort(&isOK,16);
}

void create::saveI2CPageData()
{
  bool isOK;

  DSP_I2C.Enabled = ui->chkI2C->isChecked();
  DSP_I2C.TENAddr = ui->cmbI2C_AddressMode->currentIndex();
  DSP_I2C.Port = ui->cmbI2C_Port->currentIndex();
  DSP_I2C.SDA = DSP_GPIO[ui->cmbI2C_SDA->currentIndex()].PinID;
  DSP_I2C.SCL = DSP_GPIO[ui->cmbI2C_SCL->currentIndex()].PinID;
  DSP_I2C.DevAddr = ui->txtI2C_DevAddress->text().toUShort(&isOK,16);
  DSP_I2C.Speed = ui->cmbI2C_Speed->currentText().toUShort();
  DSP_I2C.Reset = ui->txtI2C_Reset->toPlainText();
  DSP_I2C.Test = ui->txtI2C_Test->toPlainText();
  DSP_I2C.Init = ui->txtI2C_Init->toPlainText();
  DSP_I2C.Exit = ui->txtI2C_Exit->toPlainText();
}

void create::saveSPIPageData()
{
  DSP_SPI.Enabled = ui->chkSPI->isChecked();
  DSP_SPI.Port = ui->cmbSPI_Port->currentIndex();
  DSP_SPI.MOSI = DSP_GPIO[ui->cmbSPI_MOSI->currentIndex()].PinID;
  DSP_SPI.MISO = DSP_GPIO[ui->cmbSPI_MISO->currentIndex()].PinID;
  DSP_SPI.SCLK = DSP_GPIO[ui->cmbSPI_SCLK->currentIndex()].PinID;
  DSP_SPI.CS = DSP_GPIO[ui->cmbSPI_CS->currentIndex()].PinID;
  DSP_SPI.Width = ui->cmbSPI_Width->currentIndex();
  DSP_SPI.LSB = ui->cmbSPI_BitOrder->currentIndex();
  DSP_SPI.Endian = ui->cmbSPI_WordOrder->currentIndex();
  DSP_SPI.Mode = ui->cmbSPI_ClockMode->currentIndex();
  DSP_SPI.Reset = ui->txtSPI_Reset->toPlainText();
  DSP_SPI.Test = ui->txtSPI_Test->toPlainText();
  DSP_SPI.Init = ui->txtSPI_Init->toPlainText();
  DSP_SPI.Exit = ui->txtSPI_Exit->toPlainText();
}

void create::saveMIPIPageData()
{
  DSP_DSI.Enabled = ui->chkMIPI->isChecked();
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
  DSP_DSI.Test = ui->txtMIPI_Test->toPlainText();
  DSP_DSI.Init = ui->txtMIPI_Init->toPlainText();
  DSP_DSI.Exit = ui->txtMIPI_Exit->toPlainText();

  DSP_DSC.Enabled = ui->ckbMIPI_UseDSC->isChecked();
  DSP_DSC.SliceWidth = ui->txtDSC_SliceWidth->text().toUShort();
  DSP_DSC.SliceHeight = ui->txtDSC_SliceHeight->text().toUShort();
  DSP_DSC.Major = ui->txtDSC_Major->text().toUShort();
  DSP_DSC.Minor = ui->txtDSC_Minor->text().toUShort();
  DSP_DSC.PPS = ui->txtDSC_PPS->toPlainText();
}

void create::saveIOPageData()
{
  _DSP_INPUT *ip = new _DSP_INPUT;
  DSP_Input.clear();
  for(int i=0; i<ui->tblwInput->rowCount(); i++){
    ip->PinID = ui->tblwInput->item(i,4)->text().toUShort();
    ip->Level = true;
    DSP_Input.append(*ip);
  }

  _DSP_OUTPUT *op = new _DSP_OUTPUT;
  DSP_Output.clear();
  for(int i=0; i<ui->tblwOutput->rowCount(); i++){
    if(ui->tblwOutput->item(i,3)->text()=="H")
      op->Level = true;
    else
      op->Level = false;
    op->Delay = ui->tblwOutput->item(i,4)->text().toUShort();
    op->PinID = ui->tblwOutput->item(i,5)->text().toUShort();
    DSP_Output.append(*op);
  }
}

void create::I2C_SetPort(int index)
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

void create::on_cmbI2C_Port_currentIndexChanged(int index)
{
  I2C_SetPort(index);
}

void create::on_btnI2C_InitEdit_clicked()
{
  QString cnText = ui->txtI2C_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtI2C_Init->setPlainText(newText);
  }
}

void create::on_btnI2C_ExitEdit_clicked()
{
  QString cnText = ui->txtI2C_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtI2C_Exit->setPlainText(newText);
  }
}

void create::SPI_SetPort(int index)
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

void create::on_cmbSPI_Port_currentIndexChanged(int index)
{
  SPI_SetPort(index);
}

void create::on_cmbSPI_Speed_currentIndexChanged(const QString &arg1)
{
  if(arg1==QStringLiteral("自定义"))
    ui->txtSPI_Speed->setEnabled(true);
  else
    ui->txtSPI_Speed->setEnabled(false);
}

void create::on_btnSPI_InitEdit_clicked()
{
  QString cnText = ui->txtSPI_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtSPI_Init->setPlainText(newText);
  }
}

void create::on_btnSPI_ExitEdit_clicked()
{
  QString cnText = ui->txtSPI_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtSPI_Exit->setPlainText(newText);
  }
}

void create::on_cmbMIPI_Port_currentIndexChanged(int index)
{
  if (index == 2){
    ui->ckbMIPI_PortSwap->setEnabled(true);
  }else{
    ui->ckbMIPI_PortSwap->setEnabled(false);
    ui->ckbMIPI_PortSwap->setChecked(false);
  }
}

void create::on_ckbMIPI_UseDSC_stateChanged(int arg1)
{
  bool b = !!arg1;

  ui->txtDSC_SliceHeight->setEnabled(b);
  ui->txtDSC_SliceWidth->setEnabled(b);
  ui->txtDSC_Major->setEnabled(b);
  ui->txtDSC_Minor->setEnabled(b);
  ui->txtDSC_PPS->setEnabled(b);
  ui->btnMIPI_ImportPPS->setEnabled(b);
}

void create::on_btnMIPI_InitEdit_clicked()
{
  QString cnlText = ui->txtMIPI_Init->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnlText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtMIPI_Init->setPlainText(newText);
  }
}

void create::on_btnMIPI_ExitEdit_clicked()
{
  QString cnText = ui->txtMIPI_Exit->toPlainText();

  edit dialog(this);
  dialog.setPlainText(cnText);

  if (dialog.exec() == QDialog::Accepted) {
    QString newText = dialog.getPlainText();
    ui->txtMIPI_Exit->setPlainText(newText);
  }
}

void create::on_btnMIPI_ImportPPS_clicked()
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

void create::on_btnOutput_Add_clicked()
{
  int row;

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
    }
  }
}

void create::on_btnOutput_Remove_clicked()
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

void create::on_btnOutput_Up_clicked()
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

void create::on_btnOutput_Down_clicked()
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

void create::on_btnInput_Add_clicked()
{
  int row;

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
  }
}

void create::on_btnInput_Remove_clicked()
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

void create::on_btnInput_Up_clicked()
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

void create::on_btnInput_Down_clicked()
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

void create::CFG_GetDSP_Output()
{
  _DSP_OUTPUT *p = new _DSP_OUTPUT;
  DSP_Output.clear();
  for(int i=0; i<ui->tblwOutput->rowCount(); i++){
    if(ui->tblwOutput->item(i,3)->text()=="H")
      p->Level = true;
    else
      p->Level = false;
    p->Delay = ui->tblwOutput->item(i,4)->text().toUShort();
    p->PinID = ui->tblwOutput->item(i,5)->text().toUShort();
    DSP_Output.append(*p);
  }
}

void create::CFG_GetDSP_Input()
{
  _DSP_INPUT *p = new _DSP_INPUT;
  DSP_Input.clear();
  for(int i=0; i<ui->tblwInput->rowCount(); i++){
    p->PinID = ui->tblwInput->item(i,4)->text().toUShort();
    p->Level = true;
    DSP_Input.append(*p);
  }
}
