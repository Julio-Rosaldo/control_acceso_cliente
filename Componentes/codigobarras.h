#ifndef CODIGOBARRAS39_H
#define CODIGOBARRAS39_H

#include <QString>
#include <QList>
#include <QDebug>

class CodigoBarras
{
public:
    static QString Codigo39(QString Datos);
    static QString Codigo128(QString Datos, char CodigoInicio);
    static QString Codigo128(QList<int>, char CodigoInicio);

private:
    static QString Secuencia39(char Caracter);
    static int Valor128(char Caracter);
    static QString Secuencia128(int Valor);
};

#endif // CODIGOBARRAS39_H
