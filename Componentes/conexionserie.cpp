#include "conexionserie.h"

namespace {
constexpr int TiempoEsperaConfirmacionMs = 2500;
}

ConexionSerie::ConexionSerie()
{
    connect(&Serial, &QSerialPort::readyRead, this, &ConexionSerie::DatosRecibidos);
    connect(&Serial, &QSerialPort::errorOccurred, this, &ConexionSerie::ErrorConexion);
    connect(&TemporizadorTransaccion, &QTimer::timeout,
            this, &ConexionSerie::TiempoAgotado);

    Serial.setPortName(Configuracion::CargarPuerto());
    Serial.setBaudRate(Configuracion::CargarBaudrate());
    TemporizadorTransaccion.setSingleShot(true);
}


bool ConexionSerie::Abrir(){
    if (Serial.isOpen())
    {
        CancelarTransaccion("el puerto se va a reabrir");
        Serial.close();
    }

    QString puerto = Configuracion::CargarPuerto();
    const auto infos = QSerialPortInfo::availablePorts();
    bool presente = false;

    for (const QSerialPortInfo info : infos)
    {
        if (puerto == info.portName()){
            presente = true;
            break;
        }
    }

    if (!presente)
        return presente;

    try
    {
        Serial.setPortName(puerto);
        Serial.setBaudRate(Configuracion::CargarBaudrate());
        if (!Serial.open(QIODevice::ReadWrite))
            return false;

        BufferEntrada.clear();
        Estado = EstadoTransaccion::Inactiva;
        Serial.clear(QSerialPort::AllDirections);
        return true;
    }
    catch (std::exception &e)
    {
        qDebug()<< &e;
        return false;
    }
}


void ConexionSerie::Cerar(){
    CancelarTransaccion("el puerto se cerró");
    if (Serial.isOpen())
    {
        Serial.close();
    }
}

bool ConexionSerie::ComprobarConexion(){
    if(Serial.portName() == Configuracion::CargarPuerto() && Serial.baudRate() == Configuracion::CargarBaudrate() && Serial.isOpen() == true)
        return true;
    else
        return false;
}


QString ConexionSerie::NombrePuerto(){
    return Configuracion::CargarPuerto();
}


double ConexionSerie::Baudrate(){
    return Configuracion::CargarBaudrate();
}


// Esta funcion es util si no se utiliza el evento de datos recibidos
QString ConexionSerie::LeerDatos(){
    if (Serial.bytesAvailable())
    {
        QByteArray responseData = Serial.readAll();
        const QString response = QString::fromUtf8(responseData);
        return(response);
    }
    else{
        return("No data");
    }
}


bool ConexionSerie::EnviarDatos(int Comando){
    QByteArray DatosSalida;
    DatosSalida.append(static_cast<char>(Comando & 0xFF));

    try {
        const qint64 Resultado = Serial.write(DatosSalida);
        if (Resultado == DatosSalida.size())
            return true;
    } catch (std::exception &e) {
        qDebug()<< &e;
    }

    return false;
}


void ConexionSerie::DatosRecibidos(){
    BufferEntrada += Serial.readAll();

    while (!BufferEntrada.isEmpty())
    {
        const quint8 dato = static_cast<quint8>(BufferEntrada.at(0));
        BufferEntrada.remove(0, 1);
        ProcesarByte(dato);
    }
}


void ConexionSerie::ProcesarByte(quint8 dato){
    const quint8 comandoImpresion = static_cast<quint8>(Configuracion::CargarCmdImpresion() & 0xFF);
    const quint8 comandoConfirmacion = static_cast<quint8>(Configuracion::CargarCmdConfirmacion() & 0xFF);

    qDebug() << "Byte serie recibido:" << QStringLiteral("%1").arg(dato, 2, 16, QChar('0'));

    if (Estado == EstadoTransaccion::EsperandoConfirmacion)
    {
        if (dato != comandoConfirmacion)
        {
            CancelarTransaccion(QStringLiteral("se esperaba C3 y llegó %1")
                                    .arg(dato, 2, 16, QChar('0')));
            return;
        }

        TemporizadorTransaccion.stop();
        Estado = EstadoTransaccion::Inactiva;

        if (!EnviarDatos(comandoConfirmacion))
        {
            qWarning() << "No se pudo enviar la confirmación C3; se omitió la impresión.";
            return;
        }

        qDebug() << "Confirmación C3 enviada; imprimiendo ticket.";
        Ticket::Imprimir();
        return;
    }

    if (dato != comandoImpresion)
    {
        qWarning() << "Byte serie inesperado en estado inactivo:" << dato;
        return;
    }

    Estado = EstadoTransaccion::EsperandoConfirmacion;
    if (!EnviarDatos(comandoImpresion))
    {
        CancelarTransaccion("no se pudo responder B2");
        return;
    }

    TemporizadorTransaccion.start(TiempoEsperaConfirmacionMs);
    qDebug() << "Solicitud B2 respondida; esperando confirmación C3.";
}


void ConexionSerie::TiempoAgotado(){
    CancelarTransaccion("se agotó el tiempo esperando C3");
}


void ConexionSerie::CancelarTransaccion(const QString &motivo){
    const bool habiaTransaccion = Estado != EstadoTransaccion::Inactiva;
    TemporizadorTransaccion.stop();
    Estado = EstadoTransaccion::Inactiva;

    if (habiaTransaccion)
        qWarning() << "Transacción de impresión cancelada:" << motivo;
}


// Tipos de errores: https://doc.qt.io/qt-5/qserialport.html#SerialPortError-enum
void ConexionSerie::ErrorConexion(QSerialPort::SerialPortError Error) {
    if (Error == QSerialPort::NoError) // || Error == QSerialPort::DeviceNotFoundError)
    {
        return;
    }
    else if (Error == QSerialPort::ResourceError || Error == QSerialPort::PermissionError || Error == QSerialPort::ReadError)
    {
        CancelarTransaccion("se perdió el puerto serie");
        BufferEntrada.clear();
        Serial.close();
    }

    qDebug() << Error;
    Serial.clearError();
}

