#ifndef IDENTIFICADOR_H
#define IDENTIFICADOR_H

#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QStringList>

class Almacenamiento
{
public:
    static bool Preparar();
    static QString Ubicacion();

    static QStringList ObtenerListaDatos();
    static bool ComprobarDato(QString Dato);
    static bool AgregarDato(QString Dato);
    static bool EliminarDato(QString Dato);

private:
    static QString Kernel;
    static QDir Carpeta;
    static QFile Archivo;
};

#endif // IDENTIFICADOR_H
