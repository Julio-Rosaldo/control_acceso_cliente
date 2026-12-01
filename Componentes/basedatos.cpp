#include "basedatos.h"

QDir BaseDatos::Carpeta;
QString BaseDatos::Archivo;

bool BaseDatos::Conectar()
{
    if (QSysInfo::kernelType() == "winnt" || QSysInfo::kernelType() == "linux")
    {
        Carpeta.setPath(QDir::homePath() + "/AppData");
        Archivo = Carpeta.path() + "/database.sqlite";
    }
    else
        return false;

    try {
        if (!Carpeta.exists())
            Carpeta.mkdir(Carpeta.path());

        const QString DRIVER("QSQLITE");
        if(QSqlDatabase::isDriverAvailable(DRIVER))
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(DRIVER);
            db.setDatabaseName(Archivo);
            if (db.open())
            {
                //BorrarTabla();

                if (ComprobarTabla() == false)
                    return CrearTabla();
                else
                    return true;
            }
        }

    } catch (std::exception &e) {

    }

    return false;
}

bool BaseDatos::ComprobarTabla(){
    QSqlQuery query;

    if ( query.exec("SELECT name FROM sqlite_master WHERE type IN ('table','view') AND name NOT LIKE 'sqlite_%' ORDER BY 1") )
    {
        while(query.next())
        {
            qDebug() << "Tabla encontrada: " << query.value(0).toString();
            if (query.value(0).toString() == "empleados")
                return true;
        }
    }
    qDebug() << "La tabla no existe";
    return false;
}

bool BaseDatos::CrearTabla(){
    QSqlQuery query;
    //return query.exec( "CREATE TABLE empleados (id INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT, clave TEXT, nombre TEXT, apellido TEXT)" );
    return query.exec( "CREATE TABLE empleados (id TEXT NOT NULL PRIMARY KEY, nombre TEXT, apellido TEXT)" );
}

QString BaseDatos::Ubicacion(){
    return Archivo;
}

int BaseDatos::AgregarRegistro(QString Clave, QString Nombre, QString Apellido){
    if (Nombre == "" || Nombre == " ")
        return 2;
    if (Apellido == "" || Apellido == " ")
        return 3;
    if (Clave.length() != 10)
        return 4;

    QSqlQuery query;
    //return query.exec( "INSERT INTO empleados VALUES (NULL, '" + Clave + "', '" + Nombre + "', '" + Apellido + "')" );
    return query.exec( "INSERT INTO empleados VALUES ('" + Clave + "', '" + Nombre + "', '" + Apellido + "')" );
}

bool BaseDatos::ComprobarRegistro(QString Clave){
    QSqlQuery query;
    if (query.exec( "SELECT id FROM empleados WHERE id='" + Clave + "'" ))
    {
        while(query.next())
        {
            if (query.value(0).toString() == Clave)
                return true;
        }
    }
    return false;
}

QStringList BaseDatos::BuscarRegistros(QString Nombre, QString Apellido){
    QStringList Empleados;

    if (Nombre == "" || Nombre == " ")
        return Empleados;
    if (Apellido == "" || Apellido == " ")
        return Empleados;

    QSqlQuery query;

    if (query.exec( "SELECT id, nombre, apellido FROM empleados WHERE nombre LIKE '%" + Nombre + "%' AND apellido LIKE '%" + Apellido + "%'" ))
    {
        while(query.next())
        {
            Empleados.append(query.value(0).toString());
            Empleados.append(query.value(1).toString());
            Empleados.append(query.value(2).toString());
        }
    }

    return Empleados;
}

bool BaseDatos::EliminarRegistro(QString Clave){
    QSqlQuery query;
    return query.exec( "DELETE FROM empleados WHERE id='" + Clave + "'" );
}

QStringList BaseDatos::ObtenerRegistros(){
    QStringList Empleados;
    QSqlQuery query;

    if (query.exec( "SELECT id, nombre, apellido FROM empleados" ))
    {
        while(query.next())
        {
            Empleados.append(query.value(0).toString());
            Empleados.append(query.value(1).toString());
            Empleados.append(query.value(2).toString());
        }
    }

    return Empleados;
}

bool BaseDatos::BorrarTabla(){
    QSqlQuery query;
    return query.exec("DROP TABLE empleados");
}


