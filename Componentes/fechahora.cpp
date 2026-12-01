#include "fechahora.h"

// Formatos de fecha: https://doc.qt.io/qt-5/qdate.html#toString
// Formatos de hora: https://doc.qt.io/archives/qt-4.8/qtime.html#fromString-2

QString FechaHora::FechaForma(){
    QDate date = QDate::currentDate();
    QString Fecha = date.toString("dddd dd");
    Fecha += " de ";
    Fecha += date.toString("MMMM");
    Fecha += " de ";
    Fecha += date.toString("yyyy");

    return Fecha;
}

QString FechaHora::HoraForma(){
    QTime time = QTime::currentTime();
    QString Hora = time.toString("hh:mm:ss ap");
    Hora = Hora.remove(11, 1);

    return Hora;
}

QString FechaHora::FechaTicket(){
    QDate date = QDate::currentDate();
    QString Fecha = date.toString("dd");
    Fecha += "/";
    QString Mes = date.toString("MMM");
    Mes = Mes.remove(3, 1);
    Fecha += Mes.toUpper();
    Fecha += "/";
    Fecha += date.toString("yyyy");

    return Fecha;
}

QString FechaHora::HoraTicket(){
    QTime time = QTime::currentTime();
    QString Hora = time.toString("hh:mm:ss ap");
    Hora = Hora.remove(11, 1);
    Hora = Hora.toUpper();

    return Hora;
}
