#include "configuracion.h"

QSettings Configuracion::Ajustes{"Julio Rosaldo", "Control Acceso"}; // Los corchetes son indidspensables para las instancias predefinidas

void Configuracion::RestaurarComandos()
{
    GuardarCmdInicio(0xA1);
    GuardarCmdImpresion(0xB2);
    GuardarCmdConfirmacion(0xC3);
}

void Configuracion::RestaurarDisposicion(){
    QList<int> Tamanio = {150, 80};
    QList<int> Resolucion;
    if (QSysInfo::kernelType() == "winnt")
        Resolucion = {400, 72, 71};
    else
        Resolucion = {400, 71, 71};
    QList<int> Margenes = {4, 4, 4, 4, 1};

    GuardarTamPag(Tamanio);
    GuardarResPag(Resolucion);
    GuardarMargenPag(Margenes);
}

// CONEXION SERIE

QString Configuracion::CargarPuerto(){
    QString Puerto = Ajustes.value("Conexion/Puerto", "serial").toString();
    return Puerto;
}

void Configuracion::GuardarPuerto(QString Puerto)
{
    if (Puerto == "")
        return;
    Ajustes.setValue("Conexion/Puerto", Puerto);
}

double Configuracion::CargarBaudrate(){
    return Ajustes.value("Conexion/Baudrate", "1200").toDouble();
}

void Configuracion::GuardarBaudrate(double Baudrate){
    Ajustes.setValue("Conexion/Baudrate", Baudrate);
}

int Configuracion::CargarCmdInicio(){
    return Ajustes.value("Conexion/Inicio", 255).toInt();
}

void Configuracion::GuardarCmdInicio(int Comando){
    Ajustes.setValue("Conexion/Inicio", Comando);
}

int Configuracion::CargarCmdImpresion(){
    return Ajustes.value("Conexion/Imprimir", 255).toInt();
}

void Configuracion::GuardarCmdImpresion(int Comando){
    Ajustes.setValue("Conexion/Imprimir", Comando);
}

int Configuracion::CargarCmdConfirmacion(){
    return Ajustes.value("Conexion/Confirmar", 255).toInt();
}

void Configuracion::GuardarCmdConfirmacion(int Comando){
    Ajustes.setValue("Conexion/Confirmar", Comando);
}


// TICKET

QList<int> Configuracion::CargarTamPag(){
    QList<int> Parametros;

    Parametros.append(Ajustes.value("Pagina/Largo", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Ancho", 255).toInt());

    return Parametros;
}

void Configuracion::GuardarTamPag(QList<int> Parametros){
    Ajustes.setValue("Pagina/Largo", Parametros.at(0));
    Ajustes.setValue("Pagina/Ancho", Parametros.at(1));
}

QList<int> Configuracion::CargarResPag(){
    QList<int> Parametros;

    Parametros.append(Ajustes.value("Pagina/Resolucion", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Titulo", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Texto", 255).toInt());

    return Parametros;
}

void Configuracion::GuardarResPag(QList<int> Parametros){
    Ajustes.setValue("Pagina/Resolucion", Parametros.at(0));
    Ajustes.setValue("Pagina/Titulo", Parametros.at(1));
    Ajustes.setValue("Pagina/Texto", Parametros.at(2));
}

QList<int> Configuracion::CargarMargenPag(){
    QList<int> Parametros;

    Parametros.append(Ajustes.value("Pagina/Superior", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Inferior", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Izquierdo", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Derecho", 255).toInt());
    Parametros.append(Ajustes.value("Pagina/Aplicar", 0).toInt());

    return Parametros;
}

void Configuracion::GuardarMargenPag(QList<int> Parametros){
    Ajustes.setValue("Pagina/Superior", Parametros.at(0));
    Ajustes.setValue("Pagina/Inferior", Parametros.at(1));
    Ajustes.setValue("Pagina/Izquierdo", Parametros.at(2));
    Ajustes.setValue("Pagina/Derecho", Parametros.at(3));
    Ajustes.setValue("Pagina/Aplicar", Parametros.at(4));
}


// CONTROL DE TICKET

unsigned int Configuracion::CargarFolio(){
    return Ajustes.value("Folio", 1).toUInt();
}

void Configuracion::GuardarFolio(unsigned int Folio){
    if (Folio == 0)
        Folio++;
    Ajustes.setValue("Folio", Folio);
}

QString Configuracion::CargarFecha(){
    return Ajustes.value("Fecha", "01/ENE/2020").toString();
}

void Configuracion::GuardarFecha(QString Fecha){
    Ajustes.setValue("Fecha", Fecha);
}

