#include "widget.h"
#include "mytextedit.h"
#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>


//log
void myMessageOutput(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    static QFile logFile("application.log");
    if (!logFile.isOpen()) {
        logFile.open(QIODevice::Append | QIODevice::Text);
    }

    QTextStream out(&logFile);
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString logLevel;

    switch (type) {
    case QtDebugMsg:
        logLevel = "DEBUG";
        break;
    case QtInfoMsg:
        logLevel = "INFO";
        break;
    case QtWarningMsg:
        logLevel = "WARNING";
        break;
    case QtCriticalMsg:
        logLevel = "CRITICAL";
        break;
    case QtFatalMsg:
        logLevel = "FATAL";
        break;
    }

    out << QString("[%1] [%2] %3 (%4:%5, %6)\n")
               .arg(time)
               .arg(logLevel)
               .arg(msg)
               .arg(context.file ? context.file : "")
               .arg(context.line)
               .arg(context.function ? context.function : "");
    out.flush();

    if (type == QtFatalMsg)
        abort(); // 处理 FATAL 错误后终止程序
}

int main(int argc, char *argv[])
{
    qInstallMessageHandler(myMessageOutput);  // 设置日志输出函数
    QApplication a(argc, argv);

    QString fileToOpen;
    if (argc > 1) {
        fileToOpen = QString::fromLocal8Bit(argv[1]); // 支持中文路径
        fileToOpen = QFileInfo(fileToOpen).canonicalFilePath(); //路径标准化（\\ -> /)
        //fileToOpen = argv[1];
    }

    Widget w;


    w.show();

    if (!fileToOpen.isEmpty()) {
        w.openFileFromPath(fileToOpen);  // 新增函数：传入路径打开
    }


    return a.exec();
}


