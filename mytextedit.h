#ifndef MYTEXTEDIT_H
#define MYTEXTEDIT_H
#include <QWidget>
#include <QTextEdit>
#include <QWheelEvent>

class MyTextEdit: public QTextEdit
{
    Q_OBJECT
public:
    explicit MyTextEdit(QWidget *parent = nullptr);  // 要有这个声明
    //MyTextEdit(QWidget *parent);

protected:
    void wheelEvent(QWheelEvent *e) override;
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;

private:
    bool ctrlKeyPressed = 0;
};

#endif // MYTEXTEDIT_H
