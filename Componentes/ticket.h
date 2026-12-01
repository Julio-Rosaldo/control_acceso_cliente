#ifndef TICKET_H
#define TICKET_H

#include <QPrinter>
#include <QPainter>
#include <QDateTime>

#include <Componentes/configuracion.h>
#include <Componentes/codigobarras.h>
#include <math.h>

class Ticket
{
public:
    static void Imprimir(bool Prueba = false);

private:
    static QString FormatearFecha(QDate Date);
    static QString FormatearHora(QTime Time);

    static QString FormatearDatos(QTime Time, unsigned int Folio);
    static QList<int> Formato128C(QString Datos);
};

#endif // TICKET_H
