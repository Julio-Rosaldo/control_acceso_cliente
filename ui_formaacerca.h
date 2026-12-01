/********************************************************************************
** Form generated from reading UI file 'formaacerca.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORMAACERCA_H
#define UI_FORMAACERCA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FormaAcerca
{
public:
    QTabWidget *tabWidget;
    QWidget *tab;
    QLabel *TxtSistema;
    QLabel *TxtAutor;
    QPushButton *ImageButton;
    QLabel *TxtFuente;
    QLabel *label;
    QLabel *TxtContacto;
    QLabel *label_2;
    QWidget *tab_2;
    QTextEdit *Licencia;

    void setupUi(QWidget *FormaAcerca)
    {
        if (FormaAcerca->objectName().isEmpty())
            FormaAcerca->setObjectName(QString::fromUtf8("FormaAcerca"));
        FormaAcerca->resize(1024, 450);
        FormaAcerca->setStyleSheet(QString::fromUtf8("QWidget {\n"
"background-color: White;\n"
"}"));
        tabWidget = new QTabWidget(FormaAcerca);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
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
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        TxtSistema = new QLabel(tab);
        TxtSistema->setObjectName(QString::fromUtf8("TxtSistema"));
        TxtSistema->setGeometry(QRect(20, 300, 550, 40));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Lucida Bright"));
        font1.setPointSize(12);
        TxtSistema->setFont(font1);
        TxtSistema->setWordWrap(true);
        TxtAutor = new QLabel(tab);
        TxtAutor->setObjectName(QString::fromUtf8("TxtAutor"));
        TxtAutor->setGeometry(QRect(20, 160, 550, 40));
        TxtAutor->setFont(font1);
        TxtAutor->setWordWrap(true);
        ImageButton = new QPushButton(tab);
        ImageButton->setObjectName(QString::fromUtf8("ImageButton"));
        ImageButton->setGeometry(QRect(20, 20, 120, 120));
        ImageButton->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"image: url(:/Recursos/access_control.png);\n"
"padding: 3px;\n"
"background-color: white;\n"
"border: 1px solid black;\n"
"}\n"
"\n"
"QPushButton:pressed\n"
"{\n"
"border: 1px solid black;\n"
"}"));
        TxtFuente = new QLabel(tab);
        TxtFuente->setObjectName(QString::fromUtf8("TxtFuente"));
        TxtFuente->setGeometry(QRect(20, 240, 550, 40));
        TxtFuente->setFont(font1);
        TxtFuente->setTextFormat(Qt::RichText);
        TxtFuente->setScaledContents(false);
        TxtFuente->setWordWrap(true);
        label = new QLabel(tab);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(160, 30, 500, 30));
        label->setFont(font);
        label->setScaledContents(false);
        TxtContacto = new QLabel(tab);
        TxtContacto->setObjectName(QString::fromUtf8("TxtContacto"));
        TxtContacto->setGeometry(QRect(20, 200, 550, 25));
        TxtContacto->setFont(font1);
        label_2 = new QLabel(tab);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(160, 60, 500, 30));
        label_2->setFont(font);
        label_2->setScaledContents(false);
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        Licencia = new QTextEdit(tab_2);
        Licencia->setObjectName(QString::fromUtf8("Licencia"));
        Licencia->setGeometry(QRect(150, 0, 700, 400));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Lucida Bright"));
        font2.setPointSize(12);
        font2.setBold(false);
        font2.setWeight(50);
        Licencia->setFont(font2);
        Licencia->setStyleSheet(QString::fromUtf8("QTextEdit{\n"
"border: 1px trasnparent;\n"
"}\n"
"\n"
"QScrollBar:vertical {           \n"
"border: 1px solid gray;\n"
"background: whitesmoke;\n"
"width:15px;\n"
"margin: 0px 0px 0px 0px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"background: gainsboro;\n"
"min-height: 0px;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical {\n"
"background: blue;\n"
"height: 0px;\n"
"subcontrol-position: bottom;\n"
"subcontrol-origin: margin;\n"
"}\n"
"\n"
"QScrollBar::sub-line:vertical {\n"
"background: black;\n"
"height: 0 px;\n"
"subcontrol-position: top;\n"
"subcontrol-origin: margin;\n"
"}\n"
"\n"
"\n"
""));
        tabWidget->addTab(tab_2, QString());

        retranslateUi(FormaAcerca);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(FormaAcerca);
    } // setupUi

    void retranslateUi(QWidget *FormaAcerca)
    {
        FormaAcerca->setWindowTitle(QCoreApplication::translate("FormaAcerca", "Form", nullptr));
        TxtSistema->setText(QCoreApplication::translate("FormaAcerca", "Sistema", nullptr));
        TxtAutor->setText(QCoreApplication::translate("FormaAcerca", "Autor", nullptr));
        ImageButton->setText(QString());
        TxtFuente->setText(QCoreApplication::translate("FormaAcerca", "<html><head/><body><p>Fuente</p></body></html>", nullptr));
        label->setText(QCoreApplication::translate("FormaAcerca", "Control de acceso de estacionamiento", nullptr));
        TxtContacto->setText(QCoreApplication::translate("FormaAcerca", "Contacto", nullptr));
        label_2->setText(QCoreApplication::translate("FormaAcerca", "Versi\303\263n 1.2", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("FormaAcerca", "Autor", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("FormaAcerca", "Licencia", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FormaAcerca: public Ui_FormaAcerca {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORMAACERCA_H
