/********************************************************************************
** Form generated from reading UI file 'formaopciones.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORMAOPCIONES_H
#define UI_FORMAOPCIONES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FormaOpciones
{
public:
    QTabWidget *tabWidget;
    QWidget *tab1;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *TxtPuerto;
    QComboBox *CbPuertos;
    QPushButton *BtnGuardarPuerto;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *TxtCmdInicio;
    QLabel *TxtCmdImprimir;
    QLabel *label_11;
    QLabel *label_12;
    QPushButton *BtnGuardarCmd;
    QSpinBox *SbCmdImprimir;
    QSpinBox *SbCmdInicio;
    QPushButton *BtnRecargarPuertos;
    QLabel *label_25;
    QLabel *label_26;
    QLabel *TxtBaudrate;
    QLabel *label_27;
    QComboBox *CbBaudrate;
    QPushButton *BtnGuardarBaudrate;
    QLabel *LbError;
    QLabel *TxtCmdConfirmacion;
    QSpinBox *SbCmdConfirmacion;
    QPushButton *BtnRestaurarCmd;
    QWidget *tab2;
    QLabel *label_5;
    QLabel *label_9;
    QLabel *label_10;
    QLabel *label_13;
    QLabel *label_14;
    QLabel *label_15;
    QLabel *label_16;
    QLabel *label_17;
    QLabel *label_18;
    QLabel *label_19;
    QSpinBox *SbLargoPag;
    QSpinBox *SbAnchoPag;
    QSpinBox *SbSuperior;
    QSpinBox *SbInferior;
    QSpinBox *SbIzquierdo;
    QSpinBox *SbDerecho;
    QLabel *TxtLargoPag;
    QLabel *TxtAnchoPag;
    QLabel *TxtSuperior;
    QLabel *TxtInferior;
    QLabel *TxtIzquierdo;
    QLabel *TxtDerecho;
    QLabel *label_20;
    QLabel *label_21;
    QLabel *Imagen;
    QPushButton *BtnGuardarPagina;
    QLabel *label_22;
    QSpinBox *SbAnchoTitulo;
    QLabel *TxtAnchoTitulo;
    QPushButton *BtnRestaurarPagina;
    QCheckBox *CkMargen;
    QLabel *TxtMargen;
    QLabel *label_28;
    QLabel *label_30;
    QLabel *TxtResolucion;
    QComboBox *CbResolucion;
    QLabel *label_31;
    QSpinBox *SbAnchoTexto;
    QLabel *TxtAnchoTexto;
    QLabel *label_32;
    QLabel *label_33;
    QWidget *tab;
    QLabel *TxtFolioActual;
    QLineEdit *TxtNuevoFolio;
    QLabel *label_56;
    QPushButton *BtnGuardarFolio;
    QPushButton *BtnRecargarFolio;
    QLabel *label_57;
    QLabel *label_58;
    QWidget *tab3;
    QLabel *label_24;
    QComboBox *CbRegistros;
    QPushButton *BtnAgregarRegistro;
    QLabel *TxtResultado;
    QLineEdit *TxtClave;
    QPushButton *BtnEliminarRegistro;
    QLabel *label_23;
    QLabel *TxtUbicacion;
    QLineEdit *TxtNombre;
    QLineEdit *TxtApellido;
    QLineEdit *TxtResultadoClave;
    QLabel *TxtResultadoEliminacion;
    QLineEdit *TxtBuscarApellido;
    QLineEdit *TxtBuscarNombre;
    QLabel *label_29;

    void setupUi(QWidget *FormaOpciones)
    {
        if (FormaOpciones->objectName().isEmpty())
            FormaOpciones->setObjectName(QString::fromUtf8("FormaOpciones"));
        FormaOpciones->resize(1024, 450);
        FormaOpciones->setStyleSheet(QString::fromUtf8("QWidget {\n"
"background-color: White;\n"
"}"));
        tabWidget = new QTabWidget(FormaOpciones);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setEnabled(true);
        tabWidget->setGeometry(QRect(0, 0, 1024, 450));
        QFont font;
        font.setFamily(QString::fromUtf8("Lucida Bright"));
        font.setPointSize(16);
        font.setBold(true);
        font.setWeight(75);
        tabWidget->setFont(font);
        tabWidget->setStyleSheet(QString::fromUtf8("QTabWidget::pane { \n"
"border-top: 1px solid gray;\n"
"}\n"
"\n"
"QTabBar::tab {\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"padding: 5px 10px;\n"
"margin-bottom: -1px;\n"
"} \n"
"\n"
"QTabBar::tab:selected { \n"
"background: white;\n"
"}"));
        tabWidget->setTabPosition(QTabWidget::North);
        tabWidget->setMovable(false);
        tab1 = new QWidget();
        tab1->setObjectName(QString::fromUtf8("tab1"));
        tab1->setStyleSheet(QString::fromUtf8(""));
        label_2 = new QLabel(tab1);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(30, 20, 300, 30));
        label_2->setFont(font);
        label_2->setStyleSheet(QString::fromUtf8(""));
        label_3 = new QLabel(tab1);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(30, 50, 120, 24));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Lucida Bright"));
        font1.setPointSize(12);
        label_3->setFont(font1);
        label_4 = new QLabel(tab1);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(160, 50, 120, 24));
        label_4->setFont(font1);
        TxtPuerto = new QLabel(tab1);
        TxtPuerto->setObjectName(QString::fromUtf8("TxtPuerto"));
        TxtPuerto->setGeometry(QRect(30, 80, 120, 24));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Lucida Bright"));
        font2.setPointSize(12);
        font2.setBold(true);
        font2.setWeight(75);
        TxtPuerto->setFont(font2);
        CbPuertos = new QComboBox(tab1);
        CbPuertos->setObjectName(QString::fromUtf8("CbPuertos"));
        CbPuertos->setGeometry(QRect(160, 80, 120, 24));
        CbPuertos->setFont(font1);
        CbPuertos->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"background-color:  gainsboro;\n"
"border: 1px solid gray;\n"
"padding-left: 3px;\n"
"selection-background-color: dodgerblue;\n"
"}\n"
"\n"
"QComboBox:hover {\n"
"border: 1px solid dodgerblue;\n"
"}\n"
"\n"
"QComboBox:on { /* shift the text when the popup opens */\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"border: 0px;\n"
"padding-right: 3px;\n"
"}\n"
"\n"
"QComboBox::down-arrow {\n"
"border-image:  url(:/Recursos/down-arrow.png);\n"
"}\n"
"\n"
"QComboBox::down-arrow:on { /* shift the arrow when popup is open */\n"
"border-image:  url(:/Recursos/up-arrow.png);\n"
"}"));
        CbPuertos->setFrame(false);
        BtnGuardarPuerto = new QPushButton(tab1);
        BtnGuardarPuerto->setObjectName(QString::fromUtf8("BtnGuardarPuerto"));
        BtnGuardarPuerto->setGeometry(QRect(160, 110, 120, 30));
        BtnGuardarPuerto->setFont(font2);
        BtnGuardarPuerto->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        label_6 = new QLabel(tab1);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(370, 20, 300, 30));
        label_6->setFont(font);
        label_7 = new QLabel(tab1);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(370, 80, 240, 24));
        label_7->setFont(font1);
        label_8 = new QLabel(tab1);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(370, 110, 240, 24));
        label_8->setFont(font1);
        TxtCmdInicio = new QLabel(tab1);
        TxtCmdInicio->setObjectName(QString::fromUtf8("TxtCmdInicio"));
        TxtCmdInicio->setGeometry(QRect(620, 80, 100, 24));
        TxtCmdInicio->setFont(font2);
        TxtCmdImprimir = new QLabel(tab1);
        TxtCmdImprimir->setObjectName(QString::fromUtf8("TxtCmdImprimir"));
        TxtCmdImprimir->setGeometry(QRect(620, 110, 100, 24));
        TxtCmdImprimir->setFont(font2);
        label_11 = new QLabel(tab1);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(620, 50, 100, 24));
        label_11->setFont(font1);
        label_12 = new QLabel(tab1);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(730, 50, 100, 24));
        label_12->setFont(font1);
        BtnGuardarCmd = new QPushButton(tab1);
        BtnGuardarCmd->setObjectName(QString::fromUtf8("BtnGuardarCmd"));
        BtnGuardarCmd->setGeometry(QRect(730, 170, 100, 30));
        BtnGuardarCmd->setFont(font2);
        BtnGuardarCmd->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        SbCmdImprimir = new QSpinBox(tab1);
        SbCmdImprimir->setObjectName(QString::fromUtf8("SbCmdImprimir"));
        SbCmdImprimir->setGeometry(QRect(730, 110, 100, 24));
        SbCmdImprimir->setFont(font1);
        SbCmdImprimir->setMaximum(255);
        SbCmdImprimir->setDisplayIntegerBase(16);
        SbCmdInicio = new QSpinBox(tab1);
        SbCmdInicio->setObjectName(QString::fromUtf8("SbCmdInicio"));
        SbCmdInicio->setGeometry(QRect(730, 80, 100, 24));
        SbCmdInicio->setFont(font1);
        SbCmdInicio->setStyleSheet(QString::fromUtf8(""));
        SbCmdInicio->setMaximum(255);
        SbCmdInicio->setDisplayIntegerBase(16);
        BtnRecargarPuertos = new QPushButton(tab1);
        BtnRecargarPuertos->setObjectName(QString::fromUtf8("BtnRecargarPuertos"));
        BtnRecargarPuertos->setGeometry(QRect(280, 80, 24, 24));
        BtnRecargarPuertos->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"image: url(:/Recursos/refresh.png);\n"
"padding: 3px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        label_25 = new QLabel(tab1);
        label_25->setObjectName(QString::fromUtf8("label_25"));
        label_25->setGeometry(QRect(30, 160, 260, 30));
        label_25->setFont(font);
        label_26 = new QLabel(tab1);
        label_26->setObjectName(QString::fromUtf8("label_26"));
        label_26->setGeometry(QRect(30, 190, 100, 24));
        label_26->setFont(font1);
        TxtBaudrate = new QLabel(tab1);
        TxtBaudrate->setObjectName(QString::fromUtf8("TxtBaudrate"));
        TxtBaudrate->setGeometry(QRect(30, 220, 100, 24));
        TxtBaudrate->setFont(font2);
        label_27 = new QLabel(tab1);
        label_27->setObjectName(QString::fromUtf8("label_27"));
        label_27->setGeometry(QRect(140, 190, 120, 24));
        label_27->setFont(font1);
        CbBaudrate = new QComboBox(tab1);
        CbBaudrate->setObjectName(QString::fromUtf8("CbBaudrate"));
        CbBaudrate->setGeometry(QRect(140, 220, 120, 24));
        CbBaudrate->setFont(font1);
        CbBaudrate->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"background-color:  gainsboro;\n"
"border: 1px solid gray;\n"
"padding-left: 3px;\n"
"selection-background-color: dodgerblue;\n"
"}\n"
"\n"
"QComboBox:hover {\n"
"border: 1px solid dodgerblue;\n"
"}\n"
"\n"
"QComboBox:on { /* shift the text when the popup opens */\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"border: 0px;\n"
"padding-right: 3px;\n"
"}\n"
"\n"
"QComboBox::down-arrow {\n"
"border-image:  url(:/Recursos/down-arrow.png);\n"
"}\n"
"\n"
"QComboBox::down-arrow:on { /* shift the arrow when popup is open */\n"
"border-image:  url(:/Recursos/up-arrow.png);\n"
"}"));
        BtnGuardarBaudrate = new QPushButton(tab1);
        BtnGuardarBaudrate->setObjectName(QString::fromUtf8("BtnGuardarBaudrate"));
        BtnGuardarBaudrate->setGeometry(QRect(140, 250, 120, 30));
        BtnGuardarBaudrate->setFont(font2);
        BtnGuardarBaudrate->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        LbError = new QLabel(tab1);
        LbError->setObjectName(QString::fromUtf8("LbError"));
        LbError->setGeometry(QRect(370, 140, 240, 24));
        LbError->setFont(font1);
        TxtCmdConfirmacion = new QLabel(tab1);
        TxtCmdConfirmacion->setObjectName(QString::fromUtf8("TxtCmdConfirmacion"));
        TxtCmdConfirmacion->setGeometry(QRect(620, 140, 100, 24));
        TxtCmdConfirmacion->setFont(font2);
        SbCmdConfirmacion = new QSpinBox(tab1);
        SbCmdConfirmacion->setObjectName(QString::fromUtf8("SbCmdConfirmacion"));
        SbCmdConfirmacion->setGeometry(QRect(730, 140, 100, 24));
        SbCmdConfirmacion->setFont(font1);
        SbCmdConfirmacion->setMaximum(255);
        SbCmdConfirmacion->setDisplayIntegerBase(16);
        BtnRestaurarCmd = new QPushButton(tab1);
        BtnRestaurarCmd->setObjectName(QString::fromUtf8("BtnRestaurarCmd"));
        BtnRestaurarCmd->setGeometry(QRect(730, 205, 100, 30));
        BtnRestaurarCmd->setFont(font2);
        BtnRestaurarCmd->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        tabWidget->addTab(tab1, QString());
        tab2 = new QWidget();
        tab2->setObjectName(QString::fromUtf8("tab2"));
        label_5 = new QLabel(tab2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(30, 20, 320, 30));
        label_5->setFont(font);
        label_9 = new QLabel(tab2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(400, 20, 320, 30));
        label_9->setFont(font);
        label_10 = new QLabel(tab2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(180, 50, 70, 24));
        label_10->setFont(font1);
        label_13 = new QLabel(tab2);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(260, 50, 70, 24));
        label_13->setFont(font1);
        label_14 = new QLabel(tab2);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(30, 80, 140, 24));
        label_14->setFont(font1);
        label_15 = new QLabel(tab2);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(30, 110, 140, 24));
        label_15->setFont(font1);
        label_16 = new QLabel(tab2);
        label_16->setObjectName(QString::fromUtf8("label_16"));
        label_16->setGeometry(QRect(400, 80, 140, 24));
        label_16->setFont(font1);
        label_17 = new QLabel(tab2);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(400, 110, 140, 24));
        label_17->setFont(font1);
        label_18 = new QLabel(tab2);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setGeometry(QRect(400, 140, 140, 24));
        label_18->setFont(font1);
        label_19 = new QLabel(tab2);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setGeometry(QRect(400, 170, 140, 24));
        label_19->setFont(font1);
        SbLargoPag = new QSpinBox(tab2);
        SbLargoPag->setObjectName(QString::fromUtf8("SbLargoPag"));
        SbLargoPag->setGeometry(QRect(260, 80, 80, 24));
        SbLargoPag->setFont(font1);
        SbLargoPag->setFrame(true);
        SbLargoPag->setProperty("showGroupSeparator", QVariant(false));
        SbLargoPag->setMinimum(60);
        SbLargoPag->setMaximum(400);
        SbLargoPag->setValue(160);
        SbLargoPag->setDisplayIntegerBase(10);
        SbAnchoPag = new QSpinBox(tab2);
        SbAnchoPag->setObjectName(QString::fromUtf8("SbAnchoPag"));
        SbAnchoPag->setGeometry(QRect(260, 110, 80, 24));
        SbAnchoPag->setFont(font1);
        SbAnchoPag->setMinimum(58);
        SbAnchoPag->setMaximum(120);
        SbAnchoPag->setValue(80);
        SbAnchoPag->setDisplayIntegerBase(10);
        SbSuperior = new QSpinBox(tab2);
        SbSuperior->setObjectName(QString::fromUtf8("SbSuperior"));
        SbSuperior->setGeometry(QRect(640, 80, 80, 24));
        SbSuperior->setFont(font1);
        SbSuperior->setMinimum(0);
        SbSuperior->setMaximum(20);
        SbSuperior->setValue(4);
        SbSuperior->setDisplayIntegerBase(10);
        SbInferior = new QSpinBox(tab2);
        SbInferior->setObjectName(QString::fromUtf8("SbInferior"));
        SbInferior->setGeometry(QRect(640, 110, 80, 24));
        SbInferior->setFont(font1);
        SbInferior->setMinimum(0);
        SbInferior->setMaximum(20);
        SbInferior->setValue(4);
        SbInferior->setDisplayIntegerBase(10);
        SbIzquierdo = new QSpinBox(tab2);
        SbIzquierdo->setObjectName(QString::fromUtf8("SbIzquierdo"));
        SbIzquierdo->setGeometry(QRect(640, 140, 80, 24));
        SbIzquierdo->setFont(font1);
        SbIzquierdo->setMinimum(0);
        SbIzquierdo->setMaximum(8);
        SbIzquierdo->setDisplayIntegerBase(10);
        SbDerecho = new QSpinBox(tab2);
        SbDerecho->setObjectName(QString::fromUtf8("SbDerecho"));
        SbDerecho->setGeometry(QRect(640, 170, 80, 24));
        SbDerecho->setFont(font1);
        SbDerecho->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        SbDerecho->setMinimum(0);
        SbDerecho->setMaximum(8);
        SbDerecho->setDisplayIntegerBase(10);
        TxtLargoPag = new QLabel(tab2);
        TxtLargoPag->setObjectName(QString::fromUtf8("TxtLargoPag"));
        TxtLargoPag->setGeometry(QRect(180, 80, 70, 24));
        TxtLargoPag->setFont(font2);
        TxtAnchoPag = new QLabel(tab2);
        TxtAnchoPag->setObjectName(QString::fromUtf8("TxtAnchoPag"));
        TxtAnchoPag->setGeometry(QRect(180, 110, 70, 24));
        TxtAnchoPag->setFont(font2);
        TxtSuperior = new QLabel(tab2);
        TxtSuperior->setObjectName(QString::fromUtf8("TxtSuperior"));
        TxtSuperior->setGeometry(QRect(560, 80, 70, 24));
        TxtSuperior->setFont(font2);
        TxtInferior = new QLabel(tab2);
        TxtInferior->setObjectName(QString::fromUtf8("TxtInferior"));
        TxtInferior->setGeometry(QRect(560, 110, 70, 24));
        TxtInferior->setFont(font2);
        TxtIzquierdo = new QLabel(tab2);
        TxtIzquierdo->setObjectName(QString::fromUtf8("TxtIzquierdo"));
        TxtIzquierdo->setGeometry(QRect(560, 140, 70, 20));
        TxtIzquierdo->setFont(font2);
        TxtDerecho = new QLabel(tab2);
        TxtDerecho->setObjectName(QString::fromUtf8("TxtDerecho"));
        TxtDerecho->setGeometry(QRect(560, 170, 70, 24));
        TxtDerecho->setFont(font2);
        label_20 = new QLabel(tab2);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setGeometry(QRect(640, 50, 70, 24));
        label_20->setFont(font1);
        label_21 = new QLabel(tab2);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setGeometry(QRect(560, 50, 70, 24));
        label_21->setFont(font1);
        Imagen = new QLabel(tab2);
        Imagen->setObjectName(QString::fromUtf8("Imagen"));
        Imagen->setGeometry(QRect(770, 30, 200, 250));
        Imagen->setStyleSheet(QString::fromUtf8("QLabel{\n"
"	image: url(:/Recursos/margenes.png);\n"
"}"));
        BtnGuardarPagina = new QPushButton(tab2);
        BtnGuardarPagina->setObjectName(QString::fromUtf8("BtnGuardarPagina"));
        BtnGuardarPagina->setGeometry(QRect(440, 240, 120, 30));
        BtnGuardarPagina->setFont(font2);
        BtnGuardarPagina->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        label_22 = new QLabel(tab2);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setGeometry(QRect(30, 250, 140, 24));
        label_22->setFont(font1);
        SbAnchoTitulo = new QSpinBox(tab2);
        SbAnchoTitulo->setObjectName(QString::fromUtf8("SbAnchoTitulo"));
        SbAnchoTitulo->setGeometry(QRect(260, 250, 80, 24));
        SbAnchoTitulo->setFont(font1);
        SbAnchoTitulo->setMinimum(50);
        SbAnchoTitulo->setMaximum(120);
        SbAnchoTitulo->setValue(100);
        SbAnchoTitulo->setDisplayIntegerBase(10);
        TxtAnchoTitulo = new QLabel(tab2);
        TxtAnchoTitulo->setObjectName(QString::fromUtf8("TxtAnchoTitulo"));
        TxtAnchoTitulo->setGeometry(QRect(180, 250, 70, 24));
        TxtAnchoTitulo->setFont(font2);
        BtnRestaurarPagina = new QPushButton(tab2);
        BtnRestaurarPagina->setObjectName(QString::fromUtf8("BtnRestaurarPagina"));
        BtnRestaurarPagina->setGeometry(QRect(570, 240, 120, 30));
        BtnRestaurarPagina->setFont(font2);
        BtnRestaurarPagina->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        CkMargen = new QCheckBox(tab2);
        CkMargen->setObjectName(QString::fromUtf8("CkMargen"));
        CkMargen->setGeometry(QRect(400, 200, 280, 23));
        QFont font3;
        font3.setPointSize(12);
        font3.setBold(false);
        font3.setWeight(50);
        CkMargen->setFont(font3);
        TxtMargen = new QLabel(tab2);
        TxtMargen->setObjectName(QString::fromUtf8("TxtMargen"));
        TxtMargen->setGeometry(QRect(690, 200, 40, 24));
        TxtMargen->setFont(font2);
        label_28 = new QLabel(tab2);
        label_28->setObjectName(QString::fromUtf8("label_28"));
        label_28->setGeometry(QRect(30, 160, 320, 30));
        label_28->setFont(font);
        label_30 = new QLabel(tab2);
        label_30->setObjectName(QString::fromUtf8("label_30"));
        label_30->setGeometry(QRect(30, 220, 140, 24));
        label_30->setFont(font1);
        TxtResolucion = new QLabel(tab2);
        TxtResolucion->setObjectName(QString::fromUtf8("TxtResolucion"));
        TxtResolucion->setGeometry(QRect(180, 220, 70, 24));
        TxtResolucion->setFont(font2);
        CbResolucion = new QComboBox(tab2);
        CbResolucion->setObjectName(QString::fromUtf8("CbResolucion"));
        CbResolucion->setGeometry(QRect(260, 220, 80, 24));
        CbResolucion->setFont(font1);
        CbResolucion->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"background-color:  gainsboro;\n"
"border: 1px solid gray;\n"
"padding-left: 3px;\n"
"selection-background-color: dodgerblue;\n"
"}\n"
"\n"
"QComboBox:hover {\n"
"border: 1px solid dodgerblue;\n"
"}\n"
"\n"
"QComboBox:on { /* shift the text when the popup opens */\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"border: 0px;\n"
"padding-right: 3px;\n"
"}\n"
"\n"
"QComboBox::down-arrow {\n"
"border-image:  url(:/Recursos/down-arrow.png);\n"
"}\n"
"\n"
"QComboBox::down-arrow:on { /* shift the arrow when popup is open */\n"
"border-image:  url(:/Recursos/up-arrow.png);\n"
"}"));
        label_31 = new QLabel(tab2);
        label_31->setObjectName(QString::fromUtf8("label_31"));
        label_31->setGeometry(QRect(30, 280, 140, 24));
        label_31->setFont(font1);
        SbAnchoTexto = new QSpinBox(tab2);
        SbAnchoTexto->setObjectName(QString::fromUtf8("SbAnchoTexto"));
        SbAnchoTexto->setGeometry(QRect(260, 280, 80, 24));
        SbAnchoTexto->setFont(font1);
        SbAnchoTexto->setMinimum(50);
        SbAnchoTexto->setMaximum(120);
        SbAnchoTexto->setValue(100);
        SbAnchoTexto->setDisplayIntegerBase(10);
        TxtAnchoTexto = new QLabel(tab2);
        TxtAnchoTexto->setObjectName(QString::fromUtf8("TxtAnchoTexto"));
        TxtAnchoTexto->setGeometry(QRect(180, 280, 70, 24));
        TxtAnchoTexto->setFont(font2);
        label_32 = new QLabel(tab2);
        label_32->setObjectName(QString::fromUtf8("label_32"));
        label_32->setGeometry(QRect(180, 190, 70, 24));
        label_32->setFont(font1);
        label_33 = new QLabel(tab2);
        label_33->setObjectName(QString::fromUtf8("label_33"));
        label_33->setGeometry(QRect(260, 190, 70, 24));
        label_33->setFont(font1);
        tabWidget->addTab(tab2, QString());
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        TxtFolioActual = new QLabel(tab);
        TxtFolioActual->setObjectName(QString::fromUtf8("TxtFolioActual"));
        TxtFolioActual->setGeometry(QRect(160, 60, 300, 24));
        TxtFolioActual->setFont(font2);
        TxtFolioActual->setStyleSheet(QString::fromUtf8("border: 1px solid gray; "));
        TxtFolioActual->setFrameShape(QFrame::StyledPanel);
        TxtNuevoFolio = new QLineEdit(tab);
        TxtNuevoFolio->setObjectName(QString::fromUtf8("TxtNuevoFolio"));
        TxtNuevoFolio->setGeometry(QRect(160, 90, 300, 24));
        TxtNuevoFolio->setFont(font1);
        TxtNuevoFolio->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        label_56 = new QLabel(tab);
        label_56->setObjectName(QString::fromUtf8("label_56"));
        label_56->setGeometry(QRect(30, 20, 320, 30));
        label_56->setFont(font);
        BtnGuardarFolio = new QPushButton(tab);
        BtnGuardarFolio->setObjectName(QString::fromUtf8("BtnGuardarFolio"));
        BtnGuardarFolio->setGeometry(QRect(260, 120, 100, 30));
        BtnGuardarFolio->setFont(font2);
        BtnGuardarFolio->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        BtnRecargarFolio = new QPushButton(tab);
        BtnRecargarFolio->setObjectName(QString::fromUtf8("BtnRecargarFolio"));
        BtnRecargarFolio->setGeometry(QRect(460, 60, 24, 24));
        BtnRecargarFolio->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"image: url(:/Recursos/refresh.png);\n"
"padding: 3px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        label_57 = new QLabel(tab);
        label_57->setObjectName(QString::fromUtf8("label_57"));
        label_57->setGeometry(QRect(30, 60, 120, 24));
        QFont font4;
        font4.setFamily(QString::fromUtf8("Lucida Bright"));
        font4.setPointSize(12);
        font4.setBold(false);
        font4.setWeight(50);
        label_57->setFont(font4);
        label_58 = new QLabel(tab);
        label_58->setObjectName(QString::fromUtf8("label_58"));
        label_58->setGeometry(QRect(30, 90, 120, 24));
        label_58->setFont(font4);
        tabWidget->addTab(tab, QString());
        tab3 = new QWidget();
        tab3->setObjectName(QString::fromUtf8("tab3"));
        label_24 = new QLabel(tab3);
        label_24->setObjectName(QString::fromUtf8("label_24"));
        label_24->setGeometry(QRect(30, 300, 260, 24));
        label_24->setFont(font2);
        label_24->setStyleSheet(QString::fromUtf8(""));
        CbRegistros = new QComboBox(tab3);
        CbRegistros->setObjectName(QString::fromUtf8("CbRegistros"));
        CbRegistros->setGeometry(QRect(30, 210, 590, 24));
        CbRegistros->setFont(font1);
        CbRegistros->setStyleSheet(QString::fromUtf8("QComboBox {\n"
"background-color:  gainsboro;\n"
"border: 1px solid gray;\n"
"padding-left: 3px;\n"
"selection-background-color: dodgerblue;\n"
"}\n"
"\n"
"QComboBox:hover {\n"
"border: 1px solid dodgerblue;\n"
"}\n"
"\n"
"QComboBox:on { /* shift the text when the popup opens */\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"border: 0px;\n"
"padding-right: 3px;\n"
"}\n"
"\n"
"QComboBox::down-arrow {\n"
"border-image:  url(:/Recursos/down-arrow.png);\n"
"}\n"
"\n"
"QComboBox::down-arrow:on { /* shift the arrow when popup is open */\n"
"border-image:  url(:/Recursos/up-arrow.png);\n"
"}"));
        BtnAgregarRegistro = new QPushButton(tab3);
        BtnAgregarRegistro->setObjectName(QString::fromUtf8("BtnAgregarRegistro"));
        BtnAgregarRegistro->setGeometry(QRect(30, 90, 150, 30));
        BtnAgregarRegistro->setFont(font2);
        BtnAgregarRegistro->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        TxtResultado = new QLabel(tab3);
        TxtResultado->setObjectName(QString::fromUtf8("TxtResultado"));
        TxtResultado->setGeometry(QRect(200, 90, 400, 25));
        TxtResultado->setFont(font2);
        TxtResultado->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);
        TxtClave = new QLineEdit(tab3);
        TxtClave->setObjectName(QString::fromUtf8("TxtClave"));
        TxtClave->setGeometry(QRect(470, 60, 150, 24));
        TxtClave->setFont(font1);
        TxtClave->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        BtnEliminarRegistro = new QPushButton(tab3);
        BtnEliminarRegistro->setObjectName(QString::fromUtf8("BtnEliminarRegistro"));
        BtnEliminarRegistro->setGeometry(QRect(30, 240, 150, 30));
        BtnEliminarRegistro->setFont(font2);
        BtnEliminarRegistro->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        label_23 = new QLabel(tab3);
        label_23->setObjectName(QString::fromUtf8("label_23"));
        label_23->setGeometry(QRect(30, 20, 400, 30));
        label_23->setFont(font);
        TxtUbicacion = new QLabel(tab3);
        TxtUbicacion->setObjectName(QString::fromUtf8("TxtUbicacion"));
        TxtUbicacion->setGeometry(QRect(30, 330, 500, 24));
        TxtUbicacion->setFont(font1);
        TxtUbicacion->setStyleSheet(QString::fromUtf8(""));
        TxtNombre = new QLineEdit(tab3);
        TxtNombre->setObjectName(QString::fromUtf8("TxtNombre"));
        TxtNombre->setGeometry(QRect(30, 60, 200, 24));
        TxtNombre->setFont(font1);
        TxtNombre->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        TxtApellido = new QLineEdit(tab3);
        TxtApellido->setObjectName(QString::fromUtf8("TxtApellido"));
        TxtApellido->setGeometry(QRect(250, 60, 200, 24));
        TxtApellido->setFont(font1);
        TxtApellido->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        TxtResultadoClave = new QLineEdit(tab3);
        TxtResultadoClave->setObjectName(QString::fromUtf8("TxtResultadoClave"));
        TxtResultadoClave->setEnabled(true);
        TxtResultadoClave->setGeometry(QRect(470, 180, 150, 24));
        TxtResultadoClave->setFont(font1);
        TxtResultadoClave->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"color: black;\n"
"}"));
        TxtResultadoClave->setReadOnly(true);
        TxtResultadoEliminacion = new QLabel(tab3);
        TxtResultadoEliminacion->setObjectName(QString::fromUtf8("TxtResultadoEliminacion"));
        TxtResultadoEliminacion->setGeometry(QRect(200, 240, 400, 25));
        TxtResultadoEliminacion->setFont(font2);
        TxtResultadoEliminacion->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);
        TxtBuscarApellido = new QLineEdit(tab3);
        TxtBuscarApellido->setObjectName(QString::fromUtf8("TxtBuscarApellido"));
        TxtBuscarApellido->setGeometry(QRect(250, 180, 200, 24));
        TxtBuscarApellido->setFont(font1);
        TxtBuscarApellido->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        TxtBuscarNombre = new QLineEdit(tab3);
        TxtBuscarNombre->setObjectName(QString::fromUtf8("TxtBuscarNombre"));
        TxtBuscarNombre->setGeometry(QRect(30, 180, 200, 24));
        TxtBuscarNombre->setFont(font1);
        TxtBuscarNombre->setStyleSheet(QString::fromUtf8("QLineEdit{\n"
"border: 1px solid gray; \n"
"}"));
        label_29 = new QLabel(tab3);
        label_29->setObjectName(QString::fromUtf8("label_29"));
        label_29->setGeometry(QRect(30, 140, 400, 30));
        label_29->setFont(font);
        tabWidget->addTab(tab3, QString());

        retranslateUi(FormaOpciones);

        tabWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(FormaOpciones);
    } // setupUi

    void retranslateUi(QWidget *FormaOpciones)
    {
        FormaOpciones->setWindowTitle(QCoreApplication::translate("FormaOpciones", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("FormaOpciones", "Puerto de comunicaci\303\263n", nullptr));
        label_3->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        label_4->setText(QCoreApplication::translate("FormaOpciones", "Disponibles:", nullptr));
        TxtPuerto->setText(QCoreApplication::translate("FormaOpciones", "\"puerto\"", nullptr));
        BtnGuardarPuerto->setText(QCoreApplication::translate("FormaOpciones", "Guardar", nullptr));
        label_6->setText(QCoreApplication::translate("FormaOpciones", "Bytes de comunicaci\303\263n", nullptr));
        label_7->setText(QCoreApplication::translate("FormaOpciones", "Inicio de conexi\303\263n:", nullptr));
        label_8->setText(QCoreApplication::translate("FormaOpciones", "Impresi\303\263n de ticket:", nullptr));
        TxtCmdInicio->setText(QCoreApplication::translate("FormaOpciones", "Rx", nullptr));
        TxtCmdImprimir->setText(QCoreApplication::translate("FormaOpciones", "Tx", nullptr));
        label_11->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        label_12->setText(QCoreApplication::translate("FormaOpciones", "Nuevo:", nullptr));
        BtnGuardarCmd->setText(QCoreApplication::translate("FormaOpciones", "Guardar", nullptr));
        BtnRecargarPuertos->setText(QString());
        label_25->setText(QCoreApplication::translate("FormaOpciones", "Baudrate", nullptr));
        label_26->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        TxtBaudrate->setText(QCoreApplication::translate("FormaOpciones", "\"baudrate\"", nullptr));
        label_27->setText(QCoreApplication::translate("FormaOpciones", "Opciones:", nullptr));
        BtnGuardarBaudrate->setText(QCoreApplication::translate("FormaOpciones", "Guardar", nullptr));
        LbError->setText(QCoreApplication::translate("FormaOpciones", "Confirmacion de impresion:", nullptr));
        TxtCmdConfirmacion->setText(QCoreApplication::translate("FormaOpciones", "Tx", nullptr));
        BtnRestaurarCmd->setText(QCoreApplication::translate("FormaOpciones", "Restaurar", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab1), QCoreApplication::translate("FormaOpciones", "Conexi\303\263n", nullptr));
        label_5->setText(QCoreApplication::translate("FormaOpciones", "Tama\303\261o del ticket", nullptr));
        label_9->setText(QCoreApplication::translate("FormaOpciones", "M\303\241rgenes del ticket", nullptr));
        label_10->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        label_13->setText(QCoreApplication::translate("FormaOpciones", "Nuevo:", nullptr));
        label_14->setText(QCoreApplication::translate("FormaOpciones", "Largo (mm)", nullptr));
        label_15->setText(QCoreApplication::translate("FormaOpciones", "Ancho (mm)", nullptr));
        label_16->setText(QCoreApplication::translate("FormaOpciones", "Superior (mm)", nullptr));
        label_17->setText(QCoreApplication::translate("FormaOpciones", "Inferior (mm)", nullptr));
        label_18->setText(QCoreApplication::translate("FormaOpciones", "Izquierdo (mm)", nullptr));
        label_19->setText(QCoreApplication::translate("FormaOpciones", "Derecho (mm)", nullptr));
#if QT_CONFIG(tooltip)
        SbLargoPag->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        SbAnchoPag->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        TxtLargoPag->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        TxtAnchoPag->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        TxtSuperior->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        TxtInferior->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        TxtIzquierdo->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        TxtDerecho->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        label_20->setText(QCoreApplication::translate("FormaOpciones", "Nuevo:", nullptr));
        label_21->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        Imagen->setText(QString());
        BtnGuardarPagina->setText(QCoreApplication::translate("FormaOpciones", "Guardar", nullptr));
#if QT_CONFIG(tooltip)
        label_22->setToolTip(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        label_22->setWhatsThis(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        label_22->setText(QCoreApplication::translate("FormaOpciones", "Ancho del titulo", nullptr));
        TxtAnchoTitulo->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        BtnRestaurarPagina->setText(QCoreApplication::translate("FormaOpciones", "Restaurar", nullptr));
        CkMargen->setText(QCoreApplication::translate("FormaOpciones", "\302\277Impresora con margen propio?:", nullptr));
        TxtMargen->setText(QCoreApplication::translate("FormaOpciones", "No", nullptr));
        label_28->setText(QCoreApplication::translate("FormaOpciones", "Calidad de impresion", nullptr));
#if QT_CONFIG(tooltip)
        label_30->setToolTip(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        label_30->setWhatsThis(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        label_30->setText(QCoreApplication::translate("FormaOpciones", "Resoluci\303\263n (dpi)", nullptr));
        TxtResolucion->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
#if QT_CONFIG(tooltip)
        label_31->setToolTip(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        label_31->setWhatsThis(QCoreApplication::translate("FormaOpciones", "<html><head/><body><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        label_31->setText(QCoreApplication::translate("FormaOpciones", "Ancho del texto", nullptr));
        TxtAnchoTexto->setText(QCoreApplication::translate("FormaOpciones", "00", nullptr));
        label_32->setText(QCoreApplication::translate("FormaOpciones", "Actual:", nullptr));
        label_33->setText(QCoreApplication::translate("FormaOpciones", "Nuevo:", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab2), QCoreApplication::translate("FormaOpciones", "Impresi\303\263n", nullptr));
        TxtFolioActual->setText(QCoreApplication::translate("FormaOpciones", "0", nullptr));
        TxtNuevoFolio->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Ingresar nuevo folio", nullptr));
        label_56->setText(QCoreApplication::translate("FormaOpciones", "Modificar n\303\272mero de folio", nullptr));
        BtnGuardarFolio->setText(QCoreApplication::translate("FormaOpciones", "Guardar", nullptr));
        BtnRecargarFolio->setText(QString());
        label_57->setText(QCoreApplication::translate("FormaOpciones", "Folio actual:", nullptr));
        label_58->setText(QCoreApplication::translate("FormaOpciones", "Cambiar folio:", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("FormaOpciones", "Folio", nullptr));
        label_24->setText(QCoreApplication::translate("FormaOpciones", "Direccion de la base de datos:", nullptr));
        BtnAgregarRegistro->setText(QCoreApplication::translate("FormaOpciones", "Agregar", nullptr));
        TxtResultado->setText(QString());
        TxtClave->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Ingresar ID", nullptr));
        BtnEliminarRegistro->setText(QCoreApplication::translate("FormaOpciones", "Eliminar", nullptr));
        label_23->setText(QCoreApplication::translate("FormaOpciones", "Agregar registro", nullptr));
        TxtUbicacion->setText(QCoreApplication::translate("FormaOpciones", "\"ubicacion\"", nullptr));
        TxtNombre->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Ingresar Nombre(s)", nullptr));
        TxtApellido->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Ingresar Apellido(s)", nullptr));
        TxtResultadoClave->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "ID", nullptr));
        TxtResultadoEliminacion->setText(QString());
        TxtBuscarApellido->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Buscar Apellidos(s)", nullptr));
        TxtBuscarNombre->setPlaceholderText(QCoreApplication::translate("FormaOpciones", "Buscar Nombre(s)", nullptr));
        label_29->setText(QCoreApplication::translate("FormaOpciones", "Buscar y eliminar registros", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab3), QCoreApplication::translate("FormaOpciones", "Registros", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FormaOpciones: public Ui_FormaOpciones {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORMAOPCIONES_H
