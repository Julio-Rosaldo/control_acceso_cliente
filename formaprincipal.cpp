#include "formaprincipal.h"
#include <ui_formaprincipal.h>
#include <QPushButton>
#include <QToolBar>

// Codigos de colores HTML https://htmlcolorcodes.com/es/nombres-de-los-colores/

// Formato de fecha: https://doc.qt.io/qt-5/qdate.html#MonthNameType-enum
// Formato de hora: https://doc.qt.io/qt-5/qtime.html#toString

FormaPrincipal::FormaPrincipal(bool Estado, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Principal)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/Recursos/access_control.png"));
    ui->statusbar->setStyleSheet("background-color: LightSteelBlue");
    ui->statusbar->addPermanentWidget(EtiquetaEstado, this->width());
    //ui->Logo->setVisible(false);

    // Reparar imagenes png
    /*
    QImage *image = new QImage();
    image->load(":/Recursos/up-arrow.png");
    image->save("E:/up-arrow.png");
    */

    QMessageBox Mensaje(QMessageBox::Critical, "¡Error en la base de datos!",
                       "El archivo de la base de datos no se ha cargado correctamente, por lo que la aplicación no podrá reconocer las tarjetas de identificación",
                       QMessageBox::Ok, this);
    Mensaje.button(QMessageBox::Ok)->setText("Aceptar");

    if (!Estado)
        Mensaje.exec();

    // EJECUTAR ACCIONES DE INICIALIZACION
    ui->stackedWidget->removeWidget(ui->page2);
    ui->stackedWidget->addWidget(m_FormaOpciones);
    ui->stackedWidget->addWidget(m_FormaAcerca);
    ui->stackedWidget->setCurrentIndex(0);

    // Conectar eventos
    connect(ui->BtnImprimir, SIGNAL (released()), this, SLOT (Imprimir())); // Boton imprimir
    //connect(ui->TxtLectura, SIGNAL(textChanged(const QString &)), this, SLOT(ComprobarClave())); // Evento de cambio de texto
    connect(DateTimer, SIGNAL(timeout()), this, SLOT(ActualizarReloj())); // Temporizador fecha y hora
    connect(SerialTimer, SIGNAL(timeout()), this, SLOT(ComprobarConexion())); // Temporizador conexion serie
    connect(FocusTimer, SIGNAL(timeout()), this, SLOT(EnfocarTexto())); // Temporizador conexion serie
    connect(DeleteTimer, SIGNAL(timeout()), this, SLOT(BorrarResultado())); // Temporizador conexion serie

    PrepararMenuContextual();
    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(MenuContextual(const QPoint &))); // Menu contextual

    DateTimer->setTimerType(Qt::PreciseTimer);
    //FocusTimer->start(5000);
    SerialTimer->start(4000);
    DateTimer->start(1000);

    ComprobarConexion();
    ActualizarReloj();
}

FormaPrincipal::~FormaPrincipal()
{
    delete ui;
}

void FormaPrincipal::PrepararMenuContextual(){
    accion_Inicio->setIcon(QIcon(":/Recursos/main.png"));
    accion_Inicio->setIconVisibleInMenu(true);
    connect(accion_Inicio, SIGNAL(triggered()), this, SLOT(AbrirInicio()));
    contextMenu->addAction(accion_Inicio);

    accion_Opciones->setIcon(QIcon(":/Recursos/settings.png"));
    accion_Opciones->setIconVisibleInMenu(true);
    connect(accion_Opciones, SIGNAL(triggered()), this, SLOT(AbrirOpciones()));
    contextMenu->addAction(accion_Opciones);

    accion_Acerca->setIcon(QIcon(":/Recursos/info.png"));
    accion_Acerca->setIconVisibleInMenu(true);
    connect(accion_Acerca, SIGNAL(triggered()), this, SLOT(AbrirAcerca()));
    contextMenu->addAction(accion_Acerca);

    accion_Salir->setIcon(QIcon(":/Recursos/exit.png"));
    accion_Salir->setIconVisibleInMenu(true);
    connect(accion_Salir, SIGNAL(triggered()), this, SLOT(SalirForma()));
    contextMenu->addAction(accion_Salir);

    // Mantener visibles las opciones de navegación; el menú contextual queda
    // disponible como acceso alternativo.
    QToolBar *barraNavegacion = addToolBar(tr("Navegación"));
    barraNavegacion->setObjectName(QStringLiteral("barraNavegacion"));
    barraNavegacion->setMovable(false);
    barraNavegacion->setFloatable(false);
    barraNavegacion->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    barraNavegacion->addAction(accion_Inicio);
    barraNavegacion->addAction(accion_Opciones);
    barraNavegacion->addAction(accion_Acerca);
    barraNavegacion->addSeparator();
    barraNavegacion->addAction(accion_Salir);

    accion_Inicio->setToolTip(tr("Mostrar la pantalla de inicio"));
    accion_Opciones->setToolTip(tr("Configurar puerto, comandos y papel"));
    accion_Acerca->setToolTip(tr("Información y licencia"));
    accion_Salir->setToolTip(tr("Cerrar la aplicación"));

    contextMenu->setStatusTip("Hola");
}

// Evento de cambia de tamanio de ventana
void FormaPrincipal::resizeEvent(QResizeEvent*)
{
   ui->FrameHora->setGeometry(this->width() - ui->FrameHora->width() - 4, 5,
                              ui->FrameHora->width(), ui->FrameHora->height()); // 465, ccc, 460

   ui->FrameFondo->setFixedSize(this->width(), this->height() - 150);

   ui->stackedWidget->setGeometry( (this->width() - ui->stackedWidget->width() ) / 2 ,
                                   130 + (this->height() - ui->stackedWidget->height() - 150) / 2,
                                   ui->stackedWidget->width(), ui->stackedWidget->height() );
}


void FormaPrincipal::closeEvent(QCloseEvent *event)
{
    PuertoSerie.Cerar();
    event->accept();
}


void FormaPrincipal::MenuContextual(const QPoint &pos)
{
    contextMenu->exec(mapToGlobal(pos));
}


void FormaPrincipal::AbrirInicio(){
    /*
    FormaEstado *testWindow = new FormaEstado();
    testWindow->setAttribute(Qt::WA_QuitOnClose, false);
    //testWindow->setWindowFlags(Qt::WindowStaysOnTopHint);
    testWindow->setWindowModality(Qt::ApplicationModal);
    testWindow->show();
    */
    ui->stackedWidget->setCurrentIndex(0);
    //ui->TxtLectura->setFocus();
    //FocusTimer->start(10000);
}

void FormaPrincipal::AbrirOpciones(){
    ui->stackedWidget->setCurrentIndex(1);
    FocusTimer->stop();
}

void FormaPrincipal::AbrirAcerca(){
    ui->stackedWidget->setCurrentIndex(2);
    FocusTimer->stop();
}

void FormaPrincipal::SalirForma(){
    this->close();
}

void FormaPrincipal::Imprimir(){
    QTimer::singleShot(2000, this, SLOT(ActivarImpresion()));
    ui->BtnImprimir->setEnabled(false);
    ui->BtnImprimir->repaint();

    if (PuertoSerie.ComprobarConexion() == true)
        PuertoSerie.EnviarDatos(Configuracion::CargarCmdInicio());

    Ticket::Imprimir(false);
}

void FormaPrincipal::ActivarImpresion(){
    ui->BtnImprimir->setEnabled(true);
    ui->BtnImprimir->repaint();
}


void FormaPrincipal::ComprobarConexion(){
    if (PuertoSerie.ComprobarConexion() == true)
        return;

    if (PuertoSerie.NombrePuerto().isEmpty())
    {
        EtiquetaEstado->setText(" Sin puerto configurado; abre Opciones para elegirlo");
        return;
    }

    EtiquetaEstado->setText(" Conectándose a " + PuertoSerie.NombrePuerto() + " (" + QString::number(PuertoSerie.Baudrate()) + ")");
    QTimer::singleShot(2000, this, SLOT(IniciarConexion()));
}

void FormaPrincipal::IniciarConexion(){
    QString EstadoConexion;
    bool Resultado = PuertoSerie.Abrir();

    if (Resultado == true){
        EstadoConexion = " Conectado a";
        QTimer::singleShot(3000, this, SLOT(ConexionEstablecida()));

    }
    else{
        EstadoConexion = " Sin conexión a";
    }
    EtiquetaEstado->setText(EstadoConexion + " " + PuertoSerie.NombrePuerto() + " (" + QString::number(PuertoSerie.Baudrate()) + ")");
}

void FormaPrincipal::ConexionEstablecida(){
    PuertoSerie.EnviarDatos(Configuracion::CargarCmdInicio());
}

void FormaPrincipal::ActualizarReloj(){
    ui->TxtFecha->setText(FechaForma());
    ui->TxtHora->setText(HoraForma());
}

void FormaPrincipal::EnfocarTexto(){
    //ui->TxtLectura->setFocus();
}


void FormaPrincipal::ComprobarClave()
{
    /*
    if(ui->TxtLectura->text().length() >= 10)
    {
        DeleteTimer->stop();
        //bool Resultado = Almacenamiento::ComprobarDato(ui->TxtLectura->text());
        bool Resultado = BaseDatos::ComprobarRegistro(ui->TxtLectura->text());

        if (PuertoSerie.ComprobarConexion() == true)
            PuertoSerie.EnviarDatos(Resultado);

        if (Resultado)
            ui->TxtResultado->setText("Acceso correcto");
        else
            ui->TxtResultado->setText("Acceso fallido");

        ui->TxtLectura->setText("");
        DeleteTimer->start(4000);
    }
    */
}

void FormaPrincipal::BorrarResultado(){
    DeleteTimer->stop();
    //ui->TxtResultado->setText("");
}

QString FormaPrincipal::FechaForma(){
    QDate date = QDate::currentDate();
    QString Fecha = date.toString("dddd dd");
    Fecha += " de ";
    Fecha += date.toString("MMMM");
    Fecha += " de ";
    Fecha += date.toString("yyyy");

    return Fecha;
}

QString FormaPrincipal::HoraForma(){
    QTime time = QTime::currentTime();
    QString Hora = time.toString("hh:mm:ss ap");
    Hora = Hora.remove(11, 1);

    return Hora;
}


