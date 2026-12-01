#ifndef FORMAACERCA_H
#define FORMAACERCA_H

#include <QWidget>
#include <QMessageBox>
#include <QStyle>

#include <QTextStream>

#include <QDesktopServices>
#include <QUrl>
#include <QDir>

#include "Componentes/configuracion.h"

namespace Ui {
class FormaAcerca;
}

class FormaAcerca : public QWidget
{
    Q_OBJECT

public:
    explicit FormaAcerca(QWidget *parent = nullptr);
    ~FormaAcerca();

private:
    Ui::FormaAcerca *ui;
    QWidget *MainWindow;
    int Contador = 0;

private slots:
    void ReiniciarFolio();
};

#endif // FORMAACERCA_H
