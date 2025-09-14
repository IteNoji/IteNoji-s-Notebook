#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <iostream>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QShortcut>
#include <QEnterEvent>
#include "mytextedit.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    //QFile file;
    Widget(QWidget *parent = nullptr);
    ~Widget();

public:
    // void enterEvent(QEnterEvent *event) override;
    // void leaveEvent(QEvent *event) override;
    // void wheelEvent(QWheelEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void openFileFromPath(const QString &filePath);



private slots:
    void on_btnclose_clicked();

    void on_btn_open_clicked();

    void on_pButton_save_clicked();

    void on_btn_close_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void on_cursor_PositionChanged();

    //添加新标签页
    MyTextEdit* addNewTab(const QString &filePath = QString());
    //确定当前Tab
    MyTextEdit* currentEditor();
    //更换tab
    void on_tabChanged(int index);
    //关闭标签页
     void on_tabCloseRequested(int index);

private:
    bool isSaved;
    Ui::Widget *ui;
};
#endif // WIDGET_H
