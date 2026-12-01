#include "ticket.h"

#include <QPageLayout>
#include <QPageSize>

void Ticket::Imprimir(bool Prueba){

    QList<int> Resolucion = Configuracion::CargarResPag(); // Resolucion(0), Texto(1)
    int ConstResolucion = Resolucion.at(0)/100;

    // Configurar impresora
    QPrinter Printer;
    Printer.setOutputFormat(QPrinter::NativeFormat);
    Printer.setResolution(Resolucion.at(0)); // Pix * Pulg // Usar 100
    // Logo: Ancho 593, Alto 300
    // Relacion ancho: [80] mm * (100 / 25.4) = 314.96
    // 70 mm = 275.59


    // Tamanio y margenes
    QList<int> Tamanio = Configuracion::CargarTamPag(); // Alto(0), Ancho(1), Texto(2)
    Printer.setPageSize(QPageSize(QSizeF(Tamanio.at(1), Tamanio.at(0)), QPageSize::Millimeter));

    QList<int> Margenes = Configuracion::CargarMargenPag();  // Superior(0), Inferior(1), Izquierdo(2), Derecho(3)
    if (Margenes.at(4) == 1)
    {
        Printer.setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Millimeter);
    }
    else
    {
        Printer.setPageMargins(QMarginsF(Margenes.at(2), Margenes.at(0), Margenes.at(3), Margenes.at(1)), QPageLayout::Millimeter);
    }
    Printer.setPageOrientation(QPageLayout::Portrait);
    Printer.setFullPage(false);

    // Enlistar informacion
    QList<QString> Lineas;
    QList<bool> Centrado;

    // Obtener fecha y hora
    QDate FechaSistema = QDate::currentDate();
    QTime HoraSistema = QTime::currentTime();
    QString Fecha = FormatearFecha(FechaSistema);
    QString Hora = FormatearHora(HoraSistema);

    // Obtener folio
    unsigned int Folio = Configuracion::CargarFolio();

    /*
    QString FechaGuardada = Configuracion::CargarFecha();
    Configuracion::GuardarFecha(Fecha);

    if (FechaGuardada != Fecha)
    {
        Folio = 1;
        Configuracion::GuardarFolio(Folio);
    }
    */

    if (Prueba == true)
        Folio = 0;
    else
    {
        Configuracion::GuardarFolio(Folio + 1);
    }


    // Constantes de margen
    double AnchoDisp = floor((Tamanio.at(1) - Margenes.at(2) - Margenes.at(3)) * (100 * ConstResolucion / 25.4));
    double AltoDisp = floor((Tamanio.at(0) - Margenes.at(0) - Margenes.at(1) - 1) * (100 * ConstResolucion / 25.4));

    // Configuracion de caracteres
    int ConstCaracter = 6; // tam 10 = 8;
    int SaltoLinea = 14; // tam 12 = 14, tam 10 = 12 ,tam 8 = 10
    int CapCaracteres = floor(AnchoDisp / (ConstCaracter * ConstResolucion));

    QString SEPARADOR = "";
    for (int i = 0; i < CapCaracteres; i++)
    {
        SEPARADOR += "-";
    }

    // Fuente
    QFont Titulo = QFont("Times", 30, QFont::Bold);
    Titulo.setStretch(Resolucion.at(1));

    QFont Texto;
    if (QSysInfo::kernelType() == "winnt")
    {
        Texto = QFont("Courier New", 10);
        if (Resolucion.at(0) == 100)
            Texto.setStretch(floor(Resolucion.at(2) * 1.2));
        else
           Texto.setStretch(Resolucion.at(2));
    }
    else
    {
        Texto = QFont("Courier", 10);
        Texto.setStretch(Resolucion.at(2));
    }

    // Generar lineas de datos
    Lineas.append("TIENDAS CHAPUR S.A. DE C.V."); Centrado.append(true);
    Lineas.append("ESTACIONAMIENTO SOTANO CHAPUR 63"); Centrado.append(true);
    Lineas.append("R.F.C. TCA-820316-NX8"); Centrado.append(true);
    Lineas.append("DOM. FISCAL: CALLE 63 NUM. 474 POR 54 Y 56"); Centrado.append(true);
    Lineas.append("COL. CENTRO. MERIDA, YUCATAN."); Centrado.append(true);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("TICKET DE ENTRADA"); Centrado.append(true);
    Lineas.append(""); Centrado.append(false);
    Lineas.append("FECHA: " + Fecha + "   HORA: " + Hora); Centrado.append(true);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("LA PRIMERA HORA SE COBRA COMPLETA. LAS HORAS"); Centrado.append(false);
    Lineas.append("ADICIONALES DE COBRAN POR FRACCION DE 1/2 HORA."); Centrado.append(false);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("NO NOS HACEMOS RESPONSABLES DE OBJETOS DE VALOR"); Centrado.append(false);
    Lineas.append("DEJADOS EN EL INTERIOR DEL VEHICULO."); Centrado.append(false);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("EN CASO DE EXTRAVIO DEL TICKET SOLO SE DEJARA"); Centrado.append(false);
    Lineas.append("SALIR AL VEHICULO PREVIA IDENTIFICACION DEL"); Centrado.append(false);
    Lineas.append("CONDUCTOR Y PAGO DE LA TARIFA POR TICKET"); Centrado.append(false);
    Lineas.append("EXTRAVIADO ESTABLECIDA EN EL PERIODO VIGENTE."); Centrado.append(false);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("QUEJAS Y SUGERENCIAS: SUBDIRECCION OPERATIVA DE"); Centrado.append(false);
    Lineas.append("LA DIRECCION DE GOBERNACION. DOMICILIO: CALLE"); Centrado.append(false);
    Lineas.append("64 NUM. 411 POR 47-A Y 53 CENTRO. TELEFONOS:"); Centrado.append(false);
    Lineas.append("(999) 928 3162 Y 928 928 4278. EXT. 84523."); Centrado.append(false);

    Lineas.append(SEPARADOR); Centrado.append(false);

    Lineas.append("NOTA: EN CASO DE ABANDONO POR UN PERIODO MAYOR"); Centrado.append(false);
    Lineas.append("A QUINCE DIAS, SE DARA AVISO A LA SUBDIRECCION"); Centrado.append(false);
    Lineas.append("OPERATIVA DE LA DIRECCION DE GOBERNACION,"); Centrado.append(false);
    Lineas.append("PONIENDO EL VEHICULO A A DISPOSICION DE LA"); Centrado.append(false);
    Lineas.append("FISCALIA GENERAL DEL ESTADO DE YUCATAN."); Centrado.append(false);

    // Impresion de datos
    QPainter Painter(&Printer);
    int posY = 0;

    /*
    int AnchoLogo = 275 * ConstResolucion;
    int AltoLogo = 100 * ConstResolucion;
    int PosXLogo = floor( (AnchoDisp/2) - (AnchoLogo/2) );
    QPixmap Imagen = QPixmap(":/Recursos/ticket.png");
    Imagen = Imagen.scaled(AnchoLogo, AltoLogo, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    Painter.drawPixmap(PosXLogo, posY, Imagen);
    */

    Painter.setFont(Titulo);
    Painter.drawText(0, 65 * ConstResolucion, "ESTACIONAMIENTO"); //posX, posY

    Painter.setFont(Texto);
    Painter.drawText(0, 15 * ConstResolucion, "FOLIO: " + QStringLiteral("%1").arg(Folio, 10, 10, QChar('0')) ); // Num, Offset, Base, Fillchar
    posY += 95 * ConstResolucion;

    int LargoLinea;
    QString espacio;

    for (int i = 0; i < Lineas.size(); i++)
    {
        espacio = "";
        if (Centrado.at(i) == true)
        {
            LargoLinea = Lineas.at(i).length();

            if (CapCaracteres > LargoLinea)
            {
                if((CapCaracteres - Lineas.at(i).length()) % 2 != 0)
                {
                    LargoLinea += 1;
                    espacio += " ";
                }

                LargoLinea = (CapCaracteres - LargoLinea) / 2;
                for (int j = 0; j < LargoLinea; j++)
                {
                    espacio += " ";
                }
            }
        }
        Painter.drawText(0, posY, espacio + Lineas.at(i)); //posX, posY
        posY += SaltoLinea * ConstResolucion;
    }

    /*
    // Generar secuencia del codigo de barras
    QString DatosCodigoBarras = FormatearDatos(HoraSistema, Folio);
    QString CodigoBarras;
    //CodigoBarras = CodigoBarras::Codigo39(DatosCodigoBarras);
    //CodigoBarras = CodigoBarras::Codigo128(DatosCodigoBarras, 'A');
    CodigoBarras = CodigoBarras::Codigo128(Formato128C(DatosCodigoBarras), 'C');

    // Dibujar codigo de barras
    posY += 10 * ConstResolucion;
    int posX = 7 * ConstResolucion;
    for (int i = 0; i < CodigoBarras.length(); i++)
    {
        if (CodigoBarras.at(i) == "1"){
            Painter.fillRect(QRect(posX, posY, 2 * ConstResolucion, 60 * ConstResolucion), QBrush(Qt::black));
        }
        posX += 2 * ConstResolucion;
    }
    posY += (SaltoLinea + 80) * ConstResolucion;
    */

    // Dibujar punto final
    espacio = "";
    LargoLinea = 1;
    if((CapCaracteres - LargoLinea) % 2 != 0)
    {
        LargoLinea += 1;
        espacio += " ";
    }

    LargoLinea = (CapCaracteres - LargoLinea) / 2;
    for (int j = 0; j < LargoLinea; j++)
    {
        espacio += " ";
    }

    Painter.drawText(0, AltoDisp, espacio + "."); //posX, posY

    /*
    printer.newPage();
    posY = 20;
    painter.drawText(0, posY, espacio + Lineas.at(i)); //posX, posY
    */
}

QString Ticket::FormatearFecha(QDate Date){
    QString Fecha = Date.toString("dd");
    Fecha += "/";
    QString Mes = Date.toString("MMM");
    Mes = Mes.remove(3, 1);
    Fecha += Mes.toUpper() + "/";
    Fecha += Date.toString("yyyy");
    return Fecha;
}

QString Ticket::FormatearHora(QTime Time){
    QString Hora = Time.toString("hh:mm AP");
    Hora.remove(8, 1);
    return Hora;
}

QString Ticket::FormatearDatos(QTime Time, unsigned int Folio){
    QString Datos = Time.toString("hh:mm");
    Datos.remove(2, 1);
    Datos += QStringLiteral("%1").arg(Folio, 4, 10, QChar('0'));
    return Datos;
}

QList<int> Ticket::Formato128C(QString Datos){
    QList<int> DatosNumericos;
    QString Numero;

    for (int i=0; i<Datos.size(); i=i+2){
        Numero = Datos.at(0+i);
        Numero += Datos.at(1+i);
        DatosNumericos.append(Numero.toInt());
    }

    QDate date = QDate::currentDate();
    Numero = date.toString("dd");
    DatosNumericos.append(Numero.toInt());

    Numero = date.toString("MM");
    DatosNumericos.append(Numero.toInt());

    Numero = date.toString("yy");
    DatosNumericos.append(Numero.toInt());

    DatosNumericos.append(0);
    DatosNumericos.append(0);

    return DatosNumericos;
}
