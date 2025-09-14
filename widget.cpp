#include "widget.h"
#include "./ui_widget.h"
#include "mytextedit.h"
#include <QTabWidget>
#include<QStandardPaths>
#include<QString>

// 文件路径映射表
QHash<MyTextEdit*, QString> editorFileMap;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    //this->setLayout(ui->verticalLayout);
    //ui->widgetButtom->setLayout(ui->hLayout2);

    //快捷键
    QShortcut *shortcutOpen = new QShortcut(QKeySequence(tr("Ctrl+O","File|Open")), this);
    QShortcut *shortcutSave = new QShortcut(QKeySequence(tr("Ctrl+S","File|Open")), this);
    QShortcut *shortcutClose = new QShortcut(QKeySequence(tr("Escape","File|Open")), this);
    QShortcut *shortcutZoomup = new QShortcut(QKeySequence(tr("Ctrl+=","File|Open")), this);
    QShortcut *shortcutZoomdown = new QShortcut(QKeySequence(tr("Ctrl+-","File|Open")), this);


    //旧版本连接
    //QObject::connect(ui->btn_close, SIGNAL(clicked()), this, SLOT(on_btnclose_clicked()));
    //新版本连接
    connect(ui->btn_close, &QPushButton::clicked, this, &Widget::on_btnclose_clicked);
    connect(ui->comboBox, &QComboBox::currentIndexChanged, this, &Widget::on_comboBox_currentIndexChanged);
    connect(currentEditor(), &QTextEdit::cursorPositionChanged, this, &Widget::on_cursor_PositionChanged);
    connect(currentEditor(), &QTextEdit::textChanged, this, [=]() {
        isSaved = 0;
    });

    connect(shortcutOpen, &QShortcut::activated, this, [=](){
        on_btn_open_clicked();
    });
    connect(shortcutSave, &QShortcut::activated, this, [=](){
        on_pButton_save_clicked();
    });
    connect(shortcutClose, &QShortcut::activated, this, [=](){
        on_btnclose_clicked();
    });

    connect(shortcutZoomup, &QShortcut::activated, this, [=](){
        QFont font = currentEditor()->font();
        int fontSize = font.pointSize();
        if(fontSize == -1) qDebug() << "font error";
        int newFontSize = fontSize + 1;
        font.setPointSize(newFontSize);
        currentEditor()->setFont(font);
    });
    connect(shortcutZoomdown, &QShortcut::activated, this, [=](){
        QFont font = currentEditor()->font();
        int fontSize = font.pointSize();
        if(fontSize == -1) qDebug() << "font error";
        int newFontSize = fontSize - 1;
        font.setPointSize(newFontSize);
        currentEditor()->setFont(font);
    });

    //tab切换
    connect(ui->tabWidget, &QTabWidget::currentChanged, this, &Widget::on_tabChanged);

    //tab关闭
    connect(ui->tabWidget, &QTabWidget::tabCloseRequested, this, &Widget::on_tabCloseRequested);

}

Widget::~Widget()
{
    delete ui;
}


void Widget::closeEvent(QCloseEvent *event)
{
    QMessageBox msgBox(this); // ✅ 关键：传入 this，让它绑定主窗口

    msgBox.setText("是否退出？");

    // 查找主文本的 QLabel 并居中
    QLabel *labelMain = msgBox.findChild<QLabel *>("qt_msgbox_label");
    if (labelMain) {
        labelMain->setAlignment(Qt::AlignCenter);
    }

    // 自定义按钮
    QPushButton *yesButton = msgBox.addButton("确认", QMessageBox::AcceptRole);
    QPushButton *noButton = msgBox.addButton("取消", QMessageBox::RejectRole);
    msgBox.setDefaultButton(yesButton);
    // 执行对话框
    msgBox.exec();

    //int ret = msgBox.exec();
    // 判断点击了哪个按钮
    QAbstractButton *clicked = msgBox.clickedButton();
    if (clicked == yesButton) {
        event->accept();
    } else if (clicked == noButton) {
        event->ignore();
    }
}

//确定编码类型
void textEncoding(QComboBox *qcb, QTextStream &in){
    switch(qcb->currentIndex()){
    case 0:
        in.setEncoding(QStringConverter::Utf8);
        //qDebug() << "Encode" << qcb->currentIndex();
        break;
    case 1:
        in.setEncoding(QStringConverter::Utf16);
        //qDebug() << "Encode" << qcb->currentIndex();
        break;
    case 2:
        in.setEncoding(QStringConverter::Utf32);
        //qDebug() << "Encode" << qcb->currentIndex();
        break;
    case 3:
        in.setEncoding(QStringConverter::System);
        //qDebug() << "Encode" << qcb->currentIndex();
        break;
    }
    return;
}

//确定当前Tab的editor
MyTextEdit* Widget::currentEditor() {
    QWidget *tab = ui->tabWidget->currentWidget();
    if (!tab) return nullptr;
    return tab->findChild<MyTextEdit*>();
}

//更换tab
void Widget::on_tabChanged(int index) {
    Q_UNUSED(index);
    // 断开所有旧 editor 的信号（防止多重绑定）
    QList<MyTextEdit*> editors = ui->tabWidget->findChildren<MyTextEdit*>();
    for(MyTextEdit* editor : editors) {
        disconnect(editor, &QTextEdit::cursorPositionChanged, this, &Widget::on_cursor_PositionChanged);
    }

    // 为当前 editor 重新连接信号
    if(currentEditor()) {
        connect(currentEditor(), &QTextEdit::cursorPositionChanged, this, &Widget::on_cursor_PositionChanged);
        // 手动触发一次位置刷新，避免刚切换时label不更新
        on_cursor_PositionChanged();
    }
}



//关闭tab
void Widget::on_tabCloseRequested(int index)
{
    QWidget *tab = ui->tabWidget->widget(index);
    if (!tab) return;
    MyTextEdit *editor = tab->findChild<MyTextEdit*>();
    if (!editor) return;

    if (editor->document()->isModified()) {
        QMessageBox msgBox;

        // 设置主文本
        msgBox.setText("文件内容已被修改,是否保存？");

        // 查找主文本的 QLabel 并居中
        QLabel *labelMain = msgBox.findChild<QLabel *>("qt_msgbox_label");
        if (labelMain) {
            labelMain->setAlignment(Qt::AlignCenter);
        }

        // 自定义按钮
        QPushButton *saveButton = msgBox.addButton("保存", QMessageBox::AcceptRole);
        QPushButton *discardButton = msgBox.addButton("放弃", QMessageBox::DestructiveRole);
        QPushButton *cancelButton = msgBox.addButton("取消", QMessageBox::RejectRole);
        msgBox.setDefaultButton(saveButton);
        // 执行对话框
        msgBox.exec();

        //int ret = msgBox.exec();
        // 判断点击了哪个按钮
        QAbstractButton *clicked = msgBox.clickedButton();
        if (clicked == saveButton) {
            on_pButton_save_clicked();
        } else if (clicked == cancelButton) {
            return;
        }
    }

    if (ui->tabWidget->count() == 1) {
        editor->clear();
        ui->tabWidget->setTabText(0, "未命名");
        editorFileMap.remove(editor);
        qDebug() << editorFileMap;
    } else {
        editorFileMap.remove(editor);
        qDebug() << editorFileMap;
        ui->tabWidget->removeTab(index);
        delete tab;
    }


}

//使用程序打开文件
void Widget::openFileFromPath(const QString &filePath){
    QFile localFile(filePath);
    if (!localFile.open(QIODevice::ReadWrite | QIODevice::Text)) {
        qDebug() << "Cannot open file:" << filePath;
        return;
    }

    // 检查是否已打开
    for (auto it = editorFileMap.begin(); it != editorFileMap.end(); ++it) {
        if (it.value() == filePath) {
            // 找到已打开文件，切换到对应Tab
            MyTextEdit *editor = it.key();
            QWidget *tab = editor->parentWidget();

            if (tab) {
                ui->tabWidget->setCurrentWidget(tab);
                return;  // 直接返回，不再继续打开文件
            }
        }
    }

    QTextStream in(&localFile);
    textEncoding(ui->comboBox, in);

    MyTextEdit *editor = nullptr;

    // 判断当前首页若非空白tab则增加，否则直接在空白tab上打开
    if(ui->tabWidget->count() <= 1 && currentEditor()->toPlainText().isEmpty() && editorFileMap.isEmpty()){
        QString tabName = filePath.isEmpty() ? "未命名" : QFileInfo(filePath).fileName();
        ui->tabWidget->setTabText(0, tabName);
        editor = currentEditor();
    }else{
        editor = addNewTab(filePath);
    }

    editor->clear();
    while(!in.atEnd()){
        QString context = in.readLine();
        //在ui的tab中显示
        editor->append(context);
    }
    currentEditor()->document()->setModified(false);
    //file.seek(0);
    QTextCursor cursor = editor->textCursor();
    cursor.setPosition(0);
    editor->setTextCursor(cursor);
    isSaved = 1;

    editorFileMap[editor] = filePath; // 记录该标签页文件路径
    qDebug() << editorFileMap;

    localFile.close();

}


void Widget::on_btn_open_clicked()
{
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), desktopPath, tr("Text (*.txt *.md *.doc *.log)"));
    if (fileName.isEmpty()) return;

    QFile localFile(fileName);

    // 判断文件是否已打开
    for (auto it = editorFileMap.begin(); it != editorFileMap.end(); ++it) {
        if (it.value() == fileName) {
            // 找到已打开文件，切换到对应Tab
            MyTextEdit *editor = it.key();
            QWidget *tab = editor->parentWidget();
            // qDebug() << tab;
            // qDebug() << tab->parentWidget();

            // int tabIndex = ui->tabWidget->indexOf(tab);
            // if (tabIndex != -1) {
            //     ui->tabWidget->setCurrentIndex(tabIndex);
            //     return;  // 直接返回，不再继续打开文件
            // }

            if (tab) {
                ui->tabWidget->setCurrentWidget(tab);
                return;  // 直接返回，不再继续打开文件
            }
        }
    }

    if(!localFile.open(QIODevice::ReadWrite | QIODevice::Text)){
        qDebug() << "file open error";
    }

    QTextStream in(&localFile);
    textEncoding(ui->comboBox, in);
    MyTextEdit *editor = nullptr;

    // 判断当前首页若非空白tab则增加，否则直接在空白tab上打开
    if(ui->tabWidget->count() == 1 && currentEditor()->toPlainText().isEmpty() && editorFileMap.isEmpty()){
        QString tabName = fileName.isEmpty() ? "未命名" : QFileInfo(fileName).fileName();
        ui->tabWidget->setTabText(0, tabName);
        editor = currentEditor();
    }else{
        editor = addNewTab(fileName);
    }

    editor->clear();
    while(!in.atEnd()){
        QString context = in.readLine();
        //在ui的tab中显示
        editor->append(context);
    }
    currentEditor()->document()->setModified(false);
    //file.seek(0);
    QTextCursor cursor = editor->textCursor();
    cursor.setPosition(0);
    editor->setTextCursor(cursor);
    isSaved = 1;

    editorFileMap[editor] = fileName; // 记录该标签页文件路径
    qDebug() << editorFileMap;
    localFile.close();
}


void Widget::on_pButton_save_clicked()
{
    MyTextEdit *editor = currentEditor();
    if (!editor) return;

    QString fileName = editorFileMap.value(editor);

    if(fileName.isEmpty()){
        QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
        fileName = QFileDialog::getSaveFileName(this, tr("Save File"), desktopPath + "/untitled.txt", tr("Text (*.txt *.md *.doc)"));
        if (fileName.isEmpty()) return;
        editorFileMap[editor] = fileName;

        int index = ui->tabWidget->currentIndex();
        ui->tabWidget->setTabText(index, QFileInfo(fileName).fileName());
    }
    QFile localFile(fileName);
    if(!localFile.open(QIODevice::ReadWrite | QIODevice::Text)){
        qDebug() << "file open error";
        return;
    }
    QTextStream out(&localFile);
    textEncoding(ui->comboBox, out);
    QString context = currentEditor()->toPlainText();
    localFile.resize(0); // 清空文件内容
    localFile.seek(0);   // 移动到开头
    out << context; //写入新文件

    isSaved = 1;
    currentEditor()->document()->setModified(false);

    localFile.close();
}


void Widget::on_btnclose_clicked()
{
    int index = ui->tabWidget->currentIndex();
    on_tabCloseRequested(index);
}
void Widget::on_btn_close_clicked(){}

void Widget::on_comboBox_currentIndexChanged(int index)
{
    MyTextEdit *editor = currentEditor();
    if (!editor) return;

    QString fileName = editorFileMap.value(editor);
    if (fileName.isEmpty()) return;

    QFile localFile(fileName);
    if(!localFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        qDebug() << "file open error";
        return;
    }

    editor->clear();
    QTextStream in(&localFile);
    textEncoding(ui->comboBox, in);
    localFile.seek(0);

    while(!in.atEnd()){
        QString context = in.readLine();
        //在ui的text中显示
        editor->append(context);
    }
    localFile.close();
}


void Widget::on_cursor_PositionChanged(){
    QTextCursor cursor = currentEditor()->textCursor();
    // qDebug() << cursor.blockNumber()+1;
    // qDebug() << cursor.columnNumber()+1;
    const QString positiontext = "行: "+ QString::number(cursor.blockNumber()+1) + " 列: " + QString::number(cursor.columnNumber()+1) + "  ";
    ui->label_position->setText(positiontext);

    //设置当前行高亮
    QList<QTextEdit::ExtraSelection> extraSelections;
    QTextEdit::ExtraSelection es;

    //1.定位当前行
    es.cursor = cursor;

    //2.颜色
    QBrush qb(QColor(160, 255, 255, 255));
    es.format.setBackground(qb);
    es.format.setProperty(QTextFormat::FullWidthSelection,true);

    //3.设置高亮
    extraSelections.append(es);
    currentEditor()->setExtraSelections(extraSelections);
}



// 创建一个新标签页
MyTextEdit* Widget::addNewTab(const QString &filePath) {
    QWidget *tab = new QWidget;
    MyTextEdit *editor = new MyTextEdit(tab);
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->addWidget(editor);
    layout->setContentsMargins(0, 0, 0, 0);
    tab->setLayout(layout);

    QString tabName = filePath.isEmpty() ? "未命名" : QFileInfo(filePath).fileName();
    ui->tabWidget->addTab(tab, tabName);
    ui->tabWidget->setCurrentWidget(tab);

    return editor;
}



