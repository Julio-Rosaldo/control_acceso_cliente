#include "almacenamiento.h"

QString Almacenamiento::Kernel = QSysInfo::kernelType();
QDir Almacenamiento::Carpeta;
QFile Almacenamiento::Archivo;

bool Almacenamiento::Preparar()
{
    if (Kernel == "winnt" || Kernel == "linux")
    {
        Carpeta.setPath(QDir::homePath() + "/CAE");
        Archivo.setFileName(Carpeta.path() + "/data.db");
    }
    else{
        Kernel = "";
        return false;
    }

    try{
        if (!Carpeta.exists()){
            Carpeta.mkdir(Carpeta.path());
        }

        if(!Archivo.exists())
        {
            if ( Archivo.open(QIODevice::WriteOnly | QIODevice::Text) )
            {
                QTextStream Stream( &Archivo );
                Stream << "1234567890" << endl;
                Stream << "0000000000" << endl;
                Archivo.close();
            }                   
        }
        return true;
    }
    catch (std::exception &e) {
        return false;
    }

}

QString Almacenamiento::Ubicacion(){
    if(Kernel == "")
        return QDir::homePath();    

    return Archivo.fileName();
}


QStringList Almacenamiento::ObtenerListaDatos(){
    QStringList ListaClaves;

    if(Kernel == "")
        return ListaClaves;

    if (Archivo.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream stream(&Archivo);
        while (!stream.atEnd())
        {
            ListaClaves += stream.readLine();
        }
        Archivo.close();
    }

    return ListaClaves;
}


bool Almacenamiento::ComprobarDato(QString Dato){
    if(Kernel == "" || Dato == "")
        return false;

    try {
        if(Archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QString Linea;
            QTextStream FileStream(&Archivo);

            while(!FileStream.atEnd())
            {
                Linea = FileStream.readLine();
                if(Linea == Dato)
                {
                    Archivo.close();
                    return true;
                }
            }
            Archivo.close();
            return false;
        }
        else
            return false;
    }
    catch (std::exception &e) {
        return false;
    }
}

bool Almacenamiento::AgregarDato(QString Dato){
    if(Kernel == "" || Dato.length() < 10)
        return false;

    if (ComprobarDato(Dato) == true)
    {
        return false;
    }

    try {
        if ( Archivo.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text) )
        {
            QTextStream StreamFile(&Archivo);
            StreamFile << Dato << endl;
            Archivo.close();
            return true;
        }
        else
            return false;
    }
    catch (std::exception &e) {
        return false;
    }
}

bool Almacenamiento::EliminarDato(QString Dato){
    if(Kernel == "" || Dato == "")
        return false;

    if (ComprobarDato(Dato) == false)
    {
        return false;
    }

    QFile ArchivoTemp(Carpeta.path() + "/temp.db");

    try {
        if(Archivo.open(QIODevice::ReadWrite | QIODevice::Text) && ArchivoTemp.open(QIODevice::ReadWrite | QIODevice::Text))
        {
            QString Linea;
            QTextStream StreamFile(&Archivo);
            QTextStream StreamTemp(&ArchivoTemp);

            while(!StreamFile.atEnd())
            {             
                Linea = StreamFile.readLine();
                if(Linea != Dato)
                {
                    StreamTemp << Linea << endl;
                }
            }

            return Archivo.remove() && ArchivoTemp.rename(Archivo.fileName());
        }
        else
            return false;
    }
    catch (std::exception &e) {
        return false;
    }
}

