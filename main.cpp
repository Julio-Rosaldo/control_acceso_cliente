#include <QApplication>
#include <QScreen>
#include "formaprincipal.h"

#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //bool Estado = BaseDatos::Conectar();
    //qDebug() << Estado;

    FormaPrincipal w(true);
    w.setGeometry(QStyle::alignedRect( Qt::LeftToRight, Qt::AlignCenter, w.size(), QGuiApplication::primaryScreen()->geometry() ));
    //w.setWindowFlags(Qt::WindowStaysOnTopHint);
    //w.showFullScreen();
    w.showMaximized();
    w.show();

    return a.exec();
}
