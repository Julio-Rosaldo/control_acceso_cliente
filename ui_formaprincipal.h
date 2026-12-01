/********************************************************************************
** Form generated from reading UI file 'formaprincipal.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORMAPRINCIPAL_H
#define UI_FORMAPRINCIPAL_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Principal
{
public:
    QAction *actionConexion;
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *page1;
    QLabel *label_3;
    QLabel *label;
    QLabel *label_2;
    QPushButton *BtnImprimir;
    QWidget *page2;
    QFrame *FrameHora;
    QLabel *TxtFecha;
    QLabel *TxtHora;
    QLabel *Logo;
    QFrame *FrameFondo;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Principal)
    {
        if (Principal->objectName().isEmpty())
            Principal->setObjectName(QString::fromUtf8("Principal"));
        Principal->setEnabled(true);
        Principal->resize(1024, 600);
        Principal->setMinimumSize(QSize(1024, 600));
        Principal->setMaximumSize(QSize(16777215, 16777215));
        QFont font;
        font.setFamily(QString::fromUtf8("Lucida Bright"));
        font.setPointSize(10);
        font.setBold(false);
        font.setWeight(50);
        Principal->setFont(font);
        Principal->setFocusPolicy(Qt::ClickFocus);
        Principal->setAutoFillBackground(false);
        Principal->setStyleSheet(QString::fromUtf8(""));
        Principal->setToolButtonStyle(Qt::ToolButtonIconOnly);
        actionConexion = new QAction(Principal);
        actionConexion->setObjectName(QString::fromUtf8("actionConexion"));
        centralwidget = new QWidget(Principal);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setStyleSheet(QString::fromUtf8("QWidget {\n"
"background-color: LightSteelBlue;\n"
"}\n"
""));
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        stackedWidget->setGeometry(QRect(0, 130, 1024, 450));
        stackedWidget->setStyleSheet(QString::fromUtf8("background-color: white;\n"
""));
        stackedWidget->setFrameShape(QFrame::NoFrame);
        stackedWidget->setFrameShadow(QFrame::Plain);
        page1 = new QWidget();
        page1->setObjectName(QString::fromUtf8("page1"));
        page1->setEnabled(true);
        label_3 = new QLabel(page1);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(30, 20, 450, 140));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Lucida Bright"));
        font1.setPointSize(16);
        font1.setBold(false);
        font1.setWeight(50);
        label_3->setFont(font1);
        label_3->setLineWidth(0);
        label_3->setWordWrap(true);
        label = new QLabel(page1);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(542, 20, 450, 140));
        label->setFont(font1);
        label->setLineWidth(0);
        label->setWordWrap(true);
        label_2 = new QLabel(page1);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(180, 170, 160, 160));
        label_2->setStyleSheet(QString::fromUtf8("QLabel{\n"
"	image: url(:/Recursos/RFID.png);\n"
"	background-color: GhostWhite;\n"
"	border: 1px solid gray; \n"
"}"));
        label_2->setFrameShape(QFrame::NoFrame);
        BtnImprimir = new QPushButton(page1);
        BtnImprimir->setObjectName(QString::fromUtf8("BtnImprimir"));
        BtnImprimir->setGeometry(QRect(657, 170, 220, 40));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Lucida Bright"));
        font2.setPointSize(16);
        font2.setBold(true);
        font2.setWeight(75);
        BtnImprimir->setFont(font2);
        BtnImprimir->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background-color: gainsboro;\n"
"border: 1px solid gray; \n"
"}\n"
"\n"
"QPushButton:hover {\n"
"border: 1px solid dodgerblue;\n"
"}"));
        stackedWidget->addWidget(page1);
        page2 = new QWidget();
        page2->setObjectName(QString::fromUtf8("page2"));
        stackedWidget->addWidget(page2);
        FrameHora = new QFrame(centralwidget);
        FrameHora->setObjectName(QString::fromUtf8("FrameHora"));
        FrameHora->setGeometry(QRect(559, 5, 460, 120));
        FrameHora->setStyleSheet(QString::fromUtf8("QFrame{\n"
"}"));
        FrameHora->setFrameShape(QFrame::NoFrame);
        FrameHora->setFrameShadow(QFrame::Raised);
        TxtFecha = new QLabel(FrameHora);
        TxtFecha->setObjectName(QString::fromUtf8("TxtFecha"));
        TxtFecha->setGeometry(QRect(10, 80, 440, 30));
        TxtFecha->setFont(font2);
        TxtFecha->setAlignment(Qt::AlignCenter);
        TxtHora = new QLabel(FrameHora);
        TxtHora->setObjectName(QString::fromUtf8("TxtHora"));
        TxtHora->setGeometry(QRect(10, 10, 440, 60));
        QFont font3;
        font3.setFamily(QString::fromUtf8("Lucida Bright"));
        font3.setPointSize(36);
        font3.setBold(true);
        font3.setWeight(75);
        TxtHora->setFont(font3);
        TxtHora->setAlignment(Qt::AlignCenter);
        Logo = new QLabel(centralwidget);
        Logo->setObjectName(QString::fromUtf8("Logo"));
        Logo->setGeometry(QRect(15, 5, 240, 120));
        Logo->setStyleSheet(QString::fromUtf8("QLabel{\n"
"	image: url(:/Recursos/chapur.png);\n"
"	padding: 3px;\n"
"}"));
        Logo->setFrameShape(QFrame::NoFrame);
        FrameFondo = new QFrame(centralwidget);
        FrameFondo->setObjectName(QString::fromUtf8("FrameFondo"));
        FrameFondo->setGeometry(QRect(0, 130, 1024, 450));
        FrameFondo->setStyleSheet(QString::fromUtf8("QFrame {\n"
"background-color: White;\n"
"}"));
        FrameFondo->setFrameShape(QFrame::NoFrame);
        FrameFondo->setFrameShadow(QFrame::Plain);
        Principal->setCentralWidget(centralwidget);
        FrameFondo->raise();
        stackedWidget->raise();
        FrameHora->raise();
        Logo->raise();
        statusbar = new QStatusBar(Principal);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        statusbar->setFont(font1);
        statusbar->setSizeGripEnabled(true);
        Principal->setStatusBar(statusbar);

        retranslateUi(Principal);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Principal);
    } // setupUi

    void retranslateUi(QMainWindow *Principal)
    {
        Principal->setWindowTitle(QCoreApplication::translate("Principal", "Control de Acceso", nullptr));
        actionConexion->setText(QCoreApplication::translate("Principal", "Conexion", nullptr));
        label_3->setText(QCoreApplication::translate("Principal", "<html><head/><body><p align=\"center\"><span style=\" font-weight:600;\">Acceso de colaborador:</span></p><p align=\"justify\">Coloque su tarjeta en el <span style=\" font-weight:600;\">Lector de tarjetas</span> durante un momento para acceder al estacionamiento.</p><p align=\"justify\"><br/></p></body></html>", nullptr));
        label->setText(QCoreApplication::translate("Principal", "<html><head/><body><p align=\"center\"><span style=\" font-weight:600;\">Acceso de cliente:</span></p><p align=\"justify\">Presione el bot\303\263n <span style=\" font-weight:600;\">Imprimir ticket</span> para generar su ticket de entrada y acceder al estacionamiento.</p><p align=\"justify\"><br/></p></body></html>", nullptr));
        label_2->setText(QString());
        BtnImprimir->setText(QCoreApplication::translate("Principal", "Imprimir ticket", nullptr));
        TxtFecha->setText(QCoreApplication::translate("Principal", "miercoles 25 de septiembre de 2020", nullptr));
        TxtHora->setText(QCoreApplication::translate("Principal", "10:30:00 a.m.", nullptr));
        Logo->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class Principal: public Ui_Principal {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORMAPRINCIPAL_H
