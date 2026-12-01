#ifndef BASEDATOS_H
#define BASEDATOS_H

#include <QSqlDatabase>
#include <QSqlDriver>
#include <QSqlError>
#include <QSqlQuery>

#include <QDir>
#include <QDebug>

class BaseDatos
{
public:
    static bool Conectar();
    static bool ComprobarTabla();
    static bool CrearTabla();  
    static QString Ubicacion();

    static int AgregarRegistro(QString Clave, QString Nombre, QString Apellido);
    static bool ComprobarRegistro(QString Clave);
    static QStringList BuscarRegistros(QString Nombre, QString Apellido);
    static bool EliminarRegistro(QString Clave);

    static bool BorrarTabla();

private:
    static QStringList ObtenerRegistros();
    static QDir Carpeta;
    static QString Archivo;
};

#endif // BASEDATOS_H
