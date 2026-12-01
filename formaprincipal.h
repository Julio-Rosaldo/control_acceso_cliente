#ifndef PRINCIPAL_H
#define PRINCIPAL_H

#include <QMainWindow>
#include <QCloseEvent>
#include <QMessageBox>
#include <QMenu>
#include <QTimer>
#include <QLabel>

#include "MenuPrincipal/formaopciones.h"
#include "MenuPrincipal/formaacerca.h"

#include "Componentes/conexionserie.h"
//#include "Componentes/basedatos.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Principal; }
QT_END_NAMESPACE

class FormaPrincipal : public QMainWindow
{
    Q_OBJECT

public:
    FormaPrincipal(bool Estado, QWidget *parent = nullptr);
    ~FormaPrincipal();

private:
    Ui::Principal *ui;

    // Instancias de formas
    //FormaInicio *o_FormaInicio = new FormaInicio();
    FormaOpciones *m_FormaOpciones = new FormaOpciones(this);
    FormaAcerca *m_FormaAcerca = new FormaAcerca(this);

    QMenu *contextMenu = new QMenu(this);
    QAction *accion_Inicio = new QAction("Inicio", this);
    QAction *accion_Opciones = new QAction("Opciones", this);
    QAction *accion_Acerca = new QAction("Acerca de", this);
    QAction *accion_Salir = new QAction("Salir", this);
    void PrepararMenuContextual();

    // Temporizadores
    QTimer *SerialTimer = new QTimer(this);
    QTimer *DateTimer = new QTimer(this);
    QTimer *FocusTimer = new QTimer(this);
    QTimer *DeleteTimer = new QTimer(this);

    // Conexion
    ConexionSerie PuertoSerie;

    // Barra de estado
    QLabel *EtiquetaEstado = new QLabel("Ejemplo", this);

    static QString FechaForma();
    static QString HoraForma();

// MANEJADOR DE EVENTOS (PASO 1)
private slots:
    void resizeEvent(QResizeEvent*);    
    void closeEvent(QCloseEvent *event);
    void MenuContextual(const QPoint &);

    // Cambio de forma
    void AbrirInicio();
    void AbrirOpciones();
    void AbrirAcerca();
    void SalirForma();

    // Impresion
    void Imprimir();
    void ActivarImpresion();

    // Conexion
    void ComprobarConexion(); // Timer
    void IniciarConexion();
    void ConexionEstablecida();

    // Hora y fecha
    void ActualizarReloj(); // Timer

    // Identificacion
    void EnfocarTexto(); // Timer
    void ComprobarClave();
    void BorrarResultado(); // Timer
};
#endif // PRINCIPAL_H
