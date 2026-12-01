#ifndef TICKET_H
#define TICKET_H

#include <QPrinter>
#include <QPainter>
#include <QDateTime>

#include <Componentes/configuracion.h>
#include <math.h>

class Ticket
{
public:
    static void Imprimir(bool Prueba = false);

private:
    static QString FormatearFecha(QDate Date);
    static QString FormatearHora(QTime Time);

};

#endif // TICKET_H
