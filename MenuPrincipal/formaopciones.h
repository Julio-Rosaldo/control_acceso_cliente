#ifndef FORMAOPCIONES_H
#define FORMAOPCIONES_H

#include <QWidget>

// Para leer los puertos disponibles
#include <QSerialPortInfo>
#include <QStyle>
#include <QMessageBox>

#include "Componentes/configuracion.h"
//#include "Componentes/almacenamiento.h"
//#include "Componentes/basedatos.h"


namespace Ui {
class FormaOpciones;
}

class FormaOpciones : public QWidget
{
    Q_OBJECT

public:
    explicit FormaOpciones(QWidget *parent = nullptr);
    ~FormaOpciones();

    // Funcionas para la ventana principal
    void CambiarTam(int Ancho, int Alto);

private:
    Ui::FormaOpciones *ui;
    QWidget *MainWindow;

    void CargarPuerto();
    void CargarBaudrate();
    void CargarComandos();

    void CargarDisposicion();

private slots:
    void CargarPuertosDisponibles();
    void GuardarPuerto();
    void GuardarBaudrate();
    void GuardarComandos();
    void RestaurarComandos();

    void GuardarDisposicion();
    void RestaurarDisposicion();

    void GuardarFolio();
    void CargarFolio();

    void AgregarRegistro();
    void ConsultarRegistros();
    void CargarNombres(int index);
    void EliminarRegistro();
};

#endif // FORMAOPCIONES_H
