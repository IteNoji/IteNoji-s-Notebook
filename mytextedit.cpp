#include "mytextedit.h"
#include <QTextEdit>

MyTextEdit::MyTextEdit(QWidget *parent) : QTextEdit{parent}
{

}

void MyTextEdit::wheelEvent(QWheelEvent *e)
{
    if (ctrlKeyPressed == 1){
        if(e->angleDelta().y()>0){
            zoomIn();
        }else if(e->angleDelta().y()<0){
            zoomOut();
        }
    }else{
        QTextEdit::wheelEvent(e);
    }
}

void MyTextEdit::keyPressEvent(QKeyEvent *e)
{
    if(e->key() == Qt::Key_Control){
        ctrlKeyPressed = 1;
        QTextEdit::keyPressEvent(e);
    }else{
        QTextEdit::keyPressEvent(e);
    }
}

void MyTextEdit::keyReleaseEvent(QKeyEvent *e)
{
    if(e->key() == Qt::Key_Control){
        ctrlKeyPressed = 0;
        QTextEdit::keyReleaseEvent(e);
    }else{
        QTextEdit::keyReleaseEvent(e);
    }
}
