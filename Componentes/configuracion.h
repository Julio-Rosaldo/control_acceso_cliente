#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <QSettings>

class Configuracion
{
public:
    static void RestaurarComandos();
    static void RestaurarDisposicion();

    static QString CargarPuerto();
    static void GuardarPuerto(QString Puerto);

    static double CargarBaudrate();
    static void GuardarBaudrate(double Baudrate);

    static int CargarCmdInicio();
    static void GuardarCmdInicio(int Comando);

    static int CargarCmdImpresion();
    static void GuardarCmdImpresion(int Comando);

    static int CargarCmdConfirmacion();
    static void GuardarCmdConfirmacion(int Comando);

    static QList<int> CargarTamPag();
    static void GuardarTamPag(QList<int> Parametros);

    static QList<int> CargarResPag();
    static void GuardarResPag(QList<int> Parametros);

    static QList<int> CargarMargenPag();
    static void GuardarMargenPag(QList<int> Parametros);

    static unsigned int CargarFolio();
    static void GuardarFolio(unsigned int Folio);

    static QString CargarFecha();
    static void GuardarFecha(QString Fecha);

private:
    static QSettings Ajustes;
};

#endif // CONFIGURACION_H
