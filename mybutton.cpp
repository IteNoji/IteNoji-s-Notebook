#include "mybutton.h"


MyButton::MyButton(QWidget *parent)
    : QWidget{parent}
{

}

void MyButton::mouseMoveEvent(QMouseEvent *event)
{

}

void MyButton::mousePressEvent(QMouseEvent *event)
{
    emit clicked();
}

void MyButton::leaveEvent(QEvent *event)
{

}

void MyButton::paintEvent(QPaintEvent *event)
{

}
