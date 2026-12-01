#ifndef CONEXIONSERIE_H
#define CONEXIONSERIE_H

#include <QSerialPort>
#include <QSerialPortInfo>

#include <QTimer>
#include <QDebug>

#include <Componentes/ticket.h>

class ConexionSerie : public QObject
{
    Q_OBJECT // Hay que añadir la biblioteca y este objeto para utilizar los eventos

public:
    ConexionSerie();

    // Añadir funciones (modelos) (BIBLIOTECA PASO 1)
    bool Abrir();
    void Cerar();
    bool ComprobarConexion();

    QString NombrePuerto();
    double Baudrate();

    QString LeerDatos();
    bool EnviarDatos(int Comando);

private:
    enum class EstadoTransaccion
    {
        Inactiva,
        EsperandoConfirmacion
    };

    QSerialPort Serial;
    QTimer TemporizadorTransaccion;
    QByteArray BufferEntrada;
    EstadoTransaccion Estado = EstadoTransaccion::Inactiva;

    void ProcesarByte(quint8 dato);
    void CancelarTransaccion(const QString &motivo);

private slots:
    void DatosRecibidos();
    void TiempoAgotado();
    void ErrorConexion(QSerialPort::SerialPortError Error);
};

#endif // CONEXIONSERIE_H
