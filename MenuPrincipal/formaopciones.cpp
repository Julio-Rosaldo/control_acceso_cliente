#include "formaopciones.h"
#include <ui_formaopciones.h>
#include <QLineEdit>
#include <QPushButton>

FormaOpciones::FormaOpciones(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormaOpciones)
{
    ui->setupUi(this);
    MainWindow = parent;
    ui->tabWidget->setCurrentIndex(0);

    // Eliminar elementos sin utilizar
    ui->tabWidget->removeTab(3);

    // Conexion de eventos
    connect(ui->BtnGuardarPuerto, SIGNAL (released()),this, SLOT (GuardarPuerto()));
    connect(ui->BtnRecargarPuertos, SIGNAL (released()),this, SLOT (CargarPuertosDisponibles()));
    //ui->BtnRecargar->setIcon(this->style()->standardIcon(QStyle::SP_BrowserReload));
    // https://doc.qt.io/qt-5/qstyle.html#StandardPixmap-enum
    connect(ui->BtnGuardarBaudrate, SIGNAL (released()),this, SLOT (GuardarBaudrate()));
    connect(ui->BtnGuardarCmd, SIGNAL (released()),this, SLOT (GuardarComandos()));
    connect(ui->BtnRestaurarCmd, SIGNAL (released()),this, SLOT (RestaurarComandos()));

    connect(ui->BtnGuardarPagina, SIGNAL (released()),this, SLOT (GuardarDisposicion()));
    connect(ui->BtnRestaurarPagina, SIGNAL (released()),this, SLOT (RestaurarDisposicion()));

    connect(ui->BtnGuardarFolio, SIGNAL (released()),this, SLOT (GuardarFolio()));
    connect(ui->BtnRecargarFolio, SIGNAL (released()),this, SLOT (CargarFolio()));

    connect(ui->BtnAgregarRegistro, SIGNAL (released()),this, SLOT (AgregarRegistro()));
    connect(ui->TxtBuscarNombre, SIGNAL(textChanged(const QString &)), this, SLOT(ConsultarRegistros()));
    connect(ui->TxtBuscarApellido, SIGNAL(textChanged(const QString &)), this, SLOT(ConsultarRegistros()));
    connect(ui->BtnEliminarRegistro, SIGNAL (released()),this, SLOT (EliminarRegistro()));

    // Cargar caracteristicas del entorno
    ui->CbBaudrate->addItem("9600");
    ui->CbBaudrate->addItem("19200");
    ui->CbBaudrate->addItem("38400");
    ui->CbBaudrate->addItem("57600");
    ui->CbBaudrate->addItem("115200");
    //ui->TxtUbicacion->setText(Almacenamiento::Ubicacion());
    //ui->TxtUbicacion->setText(BaseDatos::Ubicacion());

    ui->CbResolucion->addItem("100");
    ui->CbResolucion->addItem("200");
    ui->CbResolucion->addItem("300");
    ui->CbResolucion->addItem("400");
    ui->CbResolucion->addItem("600");
    ui->CbResolucion->addItem("1200");


    // Cargar configuracion
    CargarPuerto();
    CargarPuertosDisponibles();
    CargarBaudrate();
    CargarComandos();
    CargarDisposicion();
    CargarFolio();
}

FormaOpciones::~FormaOpciones()
{
    delete ui;
}

// Funciones publicas

void FormaOpciones::CambiarTam(int Ancho, int Alto){
    ui->tabWidget->setGeometry(0, 0, Ancho, Alto);
}


// Funciones privadas

// Configuracion de puerto serie
void FormaOpciones::CargarPuertosDisponibles()
{
    const QString puertoGuardado = Configuracion::CargarPuerto();
    ui->CbPuertos->clear();
    ui->CbPuertos->setEditable(true);
    ui->CbPuertos->lineEdit()->setPlaceholderText("Seleccione o escriba un puerto serie");
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos)
        ui->CbPuertos->addItem(info.portName());

    if (puertoGuardado.isEmpty())
    {
        ui->CbPuertos->setCurrentIndex(-1);
        ui->CbPuertos->setEditText(QString());
    }
    else
    {
        ui->CbPuertos->setCurrentText(puertoGuardado);
    }
}

void FormaOpciones::CargarPuerto()
{
    const QString puerto = Configuracion::CargarPuerto();
    ui->TxtPuerto->setText(puerto.isEmpty() ? "Sin configurar" : puerto);
}

void FormaOpciones::GuardarPuerto()
{
    Configuracion::GuardarPuerto(ui->CbPuertos->currentText());
    CargarPuerto();
}

void FormaOpciones::CargarBaudrate(){
    ui->TxtBaudrate->setNum(Configuracion::CargarBaudrate());
}

void FormaOpciones::GuardarBaudrate(){
    Configuracion::GuardarBaudrate(ui->CbBaudrate->currentText().toDouble());
    CargarBaudrate();
}

void FormaOpciones::CargarComandos(){
    ui->TxtCmdInicio->setText(QString::number(Configuracion::CargarCmdInicio(), 16));
    ui->SbCmdInicio->setValue(Configuracion::CargarCmdInicio());

    ui->TxtCmdImprimir->setText(QString::number(Configuracion::CargarCmdImpresion(), 16));
    ui->SbCmdImprimir->setValue(Configuracion::CargarCmdImpresion());

    ui->TxtCmdConfirmacion->setText(QString::number(Configuracion::CargarCmdConfirmacion(), 16));
    ui->SbCmdConfirmacion->setValue(Configuracion::CargarCmdConfirmacion());
}

void FormaOpciones::GuardarComandos()
{
    Configuracion::GuardarCmdInicio(ui->SbCmdInicio->value());
    Configuracion::GuardarCmdImpresion(ui->SbCmdImprimir->value());
    Configuracion::GuardarCmdConfirmacion(ui->SbCmdConfirmacion->value());

    CargarComandos();
}

void FormaOpciones::RestaurarComandos(){
    Configuracion::RestaurarComandos();
    CargarComandos();
}


void FormaOpciones::CargarFolio(){
    ui->TxtFolioActual->setText(QString::number(Configuracion::CargarFolio()));
}

void FormaOpciones::GuardarFolio(){
    bool conversion;
    unsigned long long numero = ui->TxtNuevoFolio->text().toULongLong(&conversion);
    ui->TxtNuevoFolio->setText("");

    if (conversion == false || numero == 0){
        QMessageBox Pregunta(QMessageBox::Warning, "Atención", "Debe ingresar un número valido",
                                   QMessageBox::Ok, MainWindow);
        Pregunta.button(QMessageBox::Ok)->setText("Aceptar");
        //Pregunta.setWindowIcon(QIcon(":/Recursos/access_control.png"));
        Pregunta.exec();
        return;
    }
    Configuracion::GuardarFolio(numero);
    CargarFolio();
}


// Configuracion de impresion
void FormaOpciones::CargarDisposicion(){
    QList<int> Tamanio = Configuracion::CargarTamPag();
    QList<int> Resolucion = Configuracion::CargarResPag();
    QList<int> Margenes = Configuracion::CargarMargenPag();

    ui->TxtLargoPag->setNum(Tamanio.at(0));
    ui->SbLargoPag->setValue(Tamanio.at(0));

    ui->TxtAnchoPag->setNum(Tamanio.at(1));
    ui->SbAnchoPag->setValue(Tamanio.at(1));


    ui->TxtResolucion->setNum(Resolucion.at(0));
    int index = 0;
    if (Resolucion.at(0) == 200)
        index = 1;
    else if (Resolucion.at(0) == 300)
        index = 2;
    else if (Resolucion.at(0) == 400)
        index = 3;
    else if (Resolucion.at(0) == 600)
        index = 4;
    else if (Resolucion.at(0) == 1200)
        index = 5;
    ui->CbResolucion->setCurrentIndex(index);

    ui->TxtAnchoTitulo->setNum(Resolucion.at(1));
    ui->SbAnchoTitulo->setValue(Resolucion.at(1));

    ui->TxtAnchoTexto->setNum(Resolucion.at(2));
    ui->SbAnchoTexto->setValue(Resolucion.at(2));


    ui->TxtSuperior->setNum(Margenes.at(0));
    ui->SbSuperior->setValue(Margenes.at(0));

    ui->TxtInferior->setNum(Margenes.at(1));
    ui->SbInferior->setValue(Margenes.at(1));

    ui->TxtIzquierdo->setNum(Margenes.at(2));
    ui->SbIzquierdo->setValue(Margenes.at(2));

    ui->TxtDerecho->setNum(Margenes.at(3));
    ui->SbDerecho->setValue(Margenes.at(3));

    if (Margenes.at(4) == 1)
    {
        ui->TxtMargen->setText("Si");
        ui->CkMargen->setChecked(true);
    }
    else
    {
        ui->TxtMargen->setText("No");
        ui->CkMargen->setChecked(false);
    }

}

void FormaOpciones::GuardarDisposicion(){
    QList<int> Tamanio = {ui->SbLargoPag->value(), ui->SbAnchoPag->value()};
    QList<int> Resolucion = {ui->CbResolucion->currentText().toInt(), ui->SbAnchoTitulo->value(),
                             ui->SbAnchoTexto->value()};
    QList<int> Margenes = {ui->SbSuperior->value(), ui->SbInferior->value(),
                           ui->SbIzquierdo->value(), ui->SbDerecho->value(),
                           ui->CkMargen->isChecked()};

    Configuracion::GuardarTamPag(Tamanio);
    Configuracion::GuardarResPag(Resolucion);
    Configuracion::GuardarMargenPag(Margenes);

    CargarDisposicion();
}

void FormaOpciones::RestaurarDisposicion(){
    Configuracion::RestaurarDisposicion();
    CargarDisposicion();
}

// Configuracion de claves de acceso
void FormaOpciones::AgregarRegistro(){
    /*
    //bool Resultado = Almacenamiento::AgregarDato(ui->TxtClave->text());
    int Resultado = BaseDatos::AgregarRegistro(ui->TxtClave->text(), ui->TxtNombre->text(), ui->TxtApellido->text());

    if(Resultado == 1)
    {
        ui->TxtClave->setText("");
        ui->TxtNombre->setText("");
        ui->TxtApellido->setText("");

        ui->TxtResultado->setText("Registro exitoso");
        ui->TxtResultado->setStyleSheet("color: black");
    }
    else if (Resultado == 2)
    {
        ui->TxtResultado->setText("El nombre no puede esta vacío");
        ui->TxtResultado->setStyleSheet("color: crimson");
    }
    else if (Resultado == 3)
    {
        ui->TxtResultado->setText("El apellido no puede esta vacío");
        ui->TxtResultado->setStyleSheet("color: crimson");
    }
    else if (Resultado == 4)
    {
        ui->TxtResultado->setText("El ID debe ser de 10 dígitos");
        ui->TxtResultado->setStyleSheet("color: crimson");
    }
    else
    {
        ui->TxtResultado->setText("Registro erróneo");
        ui->TxtResultado->setStyleSheet("color: crimson");
    }
    */
}

void FormaOpciones::ConsultarRegistros(){ // Funcion de visualizacion
    /*
    disconnect(ui->CbRegistros, SIGNAL (currentIndexChanged(int)),this, SLOT (CargarNombres(int)));

    ui->CbRegistros->clear();
    ui->TxtResultadoClave->setText("");

    //QStringList ListaClaves = Almacenamiento::ObtenerListaDatos();
    //QStringList ListaClaves = BaseDatos::ObtenerRegistros();
    QStringList ListaClaves = BaseDatos::BuscarRegistros(ui->TxtBuscarNombre->text(), ui->TxtBuscarApellido->text());

    for (int i = 0; i < ListaClaves.size(); i+=3)
    {
        ui->CbRegistros->addItem(ListaClaves.at(i+1) + " " + ListaClaves.at(i+2) + " - " + ListaClaves.at(i));
    }

    if (ListaClaves.size() > 0){
        CargarNombres(0);
        connect(ui->CbRegistros, SIGNAL (currentIndexChanged(int)),this, SLOT (CargarNombres(int)));
    }
    */
}

void FormaOpciones::CargarNombres(int){
    ui->TxtResultadoClave->setText(ui->CbRegistros->currentText().remove(0, ui->CbRegistros->currentText().length() - 10));
}

void FormaOpciones::EliminarRegistro(){
    /*
    if (ui->CbRegistros->count() < 1)
        return;

    QMessageBox Pregunta(QMessageBox::Question, "Eliminar registro", "¿Esta seguro de que desea eliminar este registro?",
                               QMessageBox::Yes | QMessageBox::No, MainWindow);
    Pregunta.button(QMessageBox::Yes)->setText("Si");
    Pregunta.button(QMessageBox::No)->setText("No");
    Pregunta.setWindowIcon(QIcon(":/Recursos/access_control.png"));

    if (Pregunta.exec() == QMessageBox::No)
        return;

    //bool Resultado = Almacenamiento::EliminarDato(ui->CbClaves->currentText());
    bool Resultado = BaseDatos::EliminarRegistro(ui->TxtResultadoClave->text());

    if(Resultado == true)
    {
        ui->CbRegistros->clear();
        ui->TxtBuscarNombre->setText("");
        ui->TxtBuscarApellido->setText("");
        ui->TxtResultadoClave->setText("");
        ui->TxtResultadoEliminacion->setText("Eliminación exitosa");
        ui->TxtResultadoEliminacion->setStyleSheet("color: black");
    }
    else{
        ui->TxtResultadoEliminacion->setText("Eliminación errónea");
        ui->TxtResultadoEliminacion->setStyleSheet("color: crimson");
    }
    */
}
