#include "formaacerca.h"
#include <ui_formaacerca.h>
#include <QPushButton>

FormaAcerca::FormaAcerca(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormaAcerca)
{
    ui->setupUi(this);
    MainWindow = parent;

    connect(ui->ImageButton, SIGNAL (released()), this, SLOT (ReiniciarFolio()));
    ui->tabWidget->setCurrentIndex(0);

    // Cargar recursos graficos
    /*
    QPixmap Logo = *new QPixmap(":/Recursos/access_control.png");
    int w = ui->Imagen->width();
    int h = ui->Imagen->height();
    Logo = Logo.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->Imagen->setPixmap(Logo);
    */

    /*
    ui->LinkLabel->setText("<a href=\"http://example.com/\">Click Here!</a>");
    ui->LinkLabel->setTextFormat(Qt::RichText);
    ui->LinkLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    */

    ui->TxtAutor->setText("Copyright © 2020 por Julio Cesar Rosaldo Pacheco.\n"
                          "Todos los derechos reservados.");

    ui->TxtContacto->setText("Contacto: <a href='mailto:julio.rosaldo@live.com.mx'>julio.rosaldo@live.com.mx</a>");
    ui->TxtContacto->setOpenExternalLinks(true);

    ui->TxtFuente->setText("Esta aplicación esta construida con el toolkit Qt, cuyo código fuente puede descargarse desde: "
                        "<a href='https://code.qt.io/'>code.qt.io</a>");
    ui->TxtFuente->setOpenExternalLinks(true);

    if (QSysInfo::kernelType() == "winnt")
    {
        ui->TxtSistema->setText("Plataforma: Windows\n"
                                "Versión: " + QSysInfo::kernelVersion());
    }
    else
    {
        ui->TxtSistema->setText("Plataforma: " + QSysInfo::kernelType() + "\n"
                                "Versión: " + QSysInfo::kernelVersion());
    }

    //ui->TxtNucleo->setText("Versión: " + QSysInfo::kernelVersion());


    QFile Licencia;
    QString Texto;
    Licencia.setFileName(":/Recursos/lgpl-3.0.txt");
    if (Licencia.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream FileStream(&Licencia);
        while (!FileStream.atEnd())
        {
            Texto += FileStream.readLine() + "\n";
        }
        Licencia.close();
    }
    else
    {
        Texto = "No se pudo cargar el texto de la licencia.";
    }
    ui->Licencia->setText(Texto);
    ui->Licencia->setReadOnly(true);
}

FormaAcerca::~FormaAcerca()
{
    delete ui;
}


void FormaAcerca::ReiniciarFolio(){
    Contador++;
    if (Contador < 10)
        return;

    Contador = 0;
    QMessageBox Pregunta(QMessageBox::Question, "Reiniciar contador", "¿Reiniciar el contador?",
                               QMessageBox::Yes | QMessageBox::No, MainWindow);
    Pregunta.button(QMessageBox::Yes)->setText("Si");
    Pregunta.button(QMessageBox::No)->setText("No");
    Pregunta.setWindowIcon(QIcon(":/Recursos/access_control.png"));

    if (Pregunta.exec() == QMessageBox::No)
        return;

    Configuracion::GuardarFolio(1);
}
