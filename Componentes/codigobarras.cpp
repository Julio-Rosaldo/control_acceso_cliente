#include "codigobarras.h"

QString CodigoBarras::Codigo39(QString Datos){
    QString Salida;
    Salida += "1001011011010";

    for (int i = 0; i < Datos.length(); i++){
        Salida += Secuencia39(Datos.at(i).toLatin1());
    }

    Salida += "1001011011010";
    return Salida;
}

QString CodigoBarras::Secuencia39(char Caracter){
    QString Secuencia;

    switch (Caracter){
    // Alfabeto
    case 'A':
        Secuencia = "1101010010110";
        break;
    case 'B':
        Secuencia = "1011010010110";
        break;
    case 'C':
        Secuencia = "1101101001010";
        break;
    case 'D':
        Secuencia = "1010110010110";
        break;
    case 'E':
        Secuencia = "1101011001010";
        break;
    case 'F':
        Secuencia = "1011011001010";
        break;
    case 'G':
        Secuencia = "1010100110110";
        break;
    case 'H':
        Secuencia = "1101010011010";
        break;
    case 'I':
        Secuencia = "1011010011010";
        break;
    case 'J':
        Secuencia = "1010110011010";
        break;
    case 'K':
        Secuencia = "1101010100110";
        break;
    case 'L':
        Secuencia = "1011010100110";
        break;
    case 'M':
        Secuencia = "1101101010010";
        break;
    case 'N':
        Secuencia = "1010110100110";
        break;
    case 'O':
        Secuencia = "1101011010010";
        break;
    case 'P':
        Secuencia = "1011011010010";
        break;
    case 'Q':
        Secuencia = "1010101100110";
        break;
    case 'R':
        Secuencia = "1101010110010";
        break;
    case 'S':
        Secuencia = "1011010110010";
        break;
    case 'T':
        Secuencia = "1010110110010";
        break;
    case 'U':
        Secuencia = "1100101010110";
        break;
    case 'V':
        Secuencia = "1001101010110";
        break;
    case 'W':
        Secuencia = "1100110101010";
        break;
    case 'X':
        Secuencia = "1001011010110";
        break;
    case 'Y':
        Secuencia = "1100101101010";
        break;
    case 'Z':
        Secuencia = "1001101101010";
        break;
    // Numeros
    case '0':
        Secuencia = "1010011011010";
        break;
    case '1':
        Secuencia = "1101001010110";
        break;
    case '2':
        Secuencia = "1011001010110";
        break;
    case '3':
        Secuencia = "1101100101010";
        break;
    case '4':
        Secuencia = "1010011010110";
        break;
    case '5':
        Secuencia = "1101001101010";
        break;
    case '6':
        Secuencia = "1011001101010";
        break;
    case '7':
        Secuencia = "1010010110110";
        break;
    case '8':
        Secuencia = "1101001011010";
        break;
    case '9':
        Secuencia = "1011001011010";
        break;
    // Caracteres especiales
    case ' ':
        Secuencia = "1001101011010";
        break;
    case '-':
        Secuencia = "1001010110110";
        break;
    case '$':
        Secuencia = "1001001001010";
        break;
    case '%':
        Secuencia = "1010010010010";
        break;
    case '.':
        Secuencia = "1100101011010";
        break;
    case '/':
        Secuencia = "1001001010010";
        break;
    case '+':
        Secuencia = "1001010010010";
        break;
    case '*':
        Secuencia = "1001011011010";
        break;
    }

    return Secuencia;
}


QString CodigoBarras::Codigo128(QString Datos, char CodigoInicio){
    QList<int> Valores;

    for (int i = 0; i < Datos.size(); i++){
        Valores.append(Valor128(Datos.at(i).toLatin1()));
    }

    return Codigo128(Valores, CodigoInicio);
}


QString CodigoBarras::Codigo128(QList<int> Datos, char CodigoInicio){
    QString Secuencia;
    int Checksum;

    switch (CodigoInicio){
    case 'A':
        Secuencia += "11010000100";
        Checksum = 103;
        break;
    case 'B':
        Secuencia += "11010010000";
        Checksum = 104;
        break;
    case 'C':
        Secuencia += "11010011100";
        Checksum = 105;
        break;
    default:
        return Secuencia;
    }

    for (int i = 0; i < Datos.size(); i++){
        Secuencia += Secuencia128(Datos.at(i));
    }

    for (int i = 0; i < Datos.size(); i++){
        Checksum = Checksum + Datos.at(i) * (i+1);
    }
    Checksum = Checksum % 103;
    qDebug() << "Modulo: " << Checksum;
    Secuencia += Secuencia128(Checksum);

    Secuencia += "1100011101011";
    return Secuencia;
}


int CodigoBarras::Valor128(char Caracter){
    int Valor;

    switch (Caracter){
    case ' ':
        Valor = 0;
        break;
    case '!':
        Valor = 1;
        break;
    case '"':
        Valor = 2;
        break;
    case '#':
        Valor = 3;
        break;
    case '$':
        Valor = 4;
        break;
    case '%':
        Valor = 5;
        break;
    case '&':
        Valor = 6;
        break;
    case '\'':
        Valor = 7;
        break;
    case '(':
        Valor = 8;
        break;
    case ')':
        Valor = 9;
        break;
    case '*':
        Valor = 10;
        break;
    case '+':
        Valor = 11;
        break;
    case ',':
        Valor = 12;
        break;
    case '-':
        Valor = 13;
        break;
    case '.':
        Valor = 14;
        break;
    case '/':
        Valor = 15;
        break;
    // Numeros
    case '0':
        Valor = 16;
        break;
    case '1':
        Valor = 17;
        break;
    case '2':
        Valor = 18;
        break;
    case '3':
        Valor = 19;
        break;
    case '4':
        Valor = 20;
        break;
    case '5':
        Valor = 21;
        break;
    case '6':
        Valor = 22;
        break;
    case '7':
        Valor = 23;
        break;
    case '8':
        Valor = 24;
        break;
    case '9':
        Valor = 25;
        break;
    // Caracteres especiales
    case ':':
        Valor = 26;
        break;
    case ';':
        Valor = 27;
        break;
    case '<':
        Valor = 28;
        break;
    case '=':
        Valor = 29;
        break;
    case '>':
        Valor = 30;
        break;
    case '?':
        Valor = 31;
        break;
    case '@':
        Valor = 32;
        break;
    // Alfabeto
    case 'A':
        Valor = 33;
        break;
    case 'B':
        Valor = 34;
        break;
    case 'C':
        Valor = 35;
        break;
    case 'D':
        Valor = 36;
        break;
    case 'E':
        Valor = 37;
        break;
    case 'F':
        Valor = 38;
        break;
    case 'G':
        Valor = 39;
        break;
    case 'H':
        Valor = 40;
        break;
    case 'I':
        Valor = 41;
        break;
    case 'J':
        Valor = 42;
        break;
    case 'K':
        Valor = 43;
        break;
    case 'L':
        Valor = 44;
        break;
    case 'M':
        Valor = 45;
        break;
    case 'N':
        Valor = 46;
        break;
    case 'O':
        Valor = 47;
        break;
    case 'P':
        Valor = 48;
        break;
    case 'Q':
        Valor = 49;
        break;
    case 'R':
        Valor = 50;
        break;
    case 'S':
        Valor = 51;
        break;
    case 'T':
        Valor = 52;
        break;
    case 'U':
        Valor = 53;
        break;
    case 'V':
        Valor = 54;
        break;
    case 'W':
        Valor = 55;
        break;
    case 'X':
        Valor = 56;
        break;
    case 'Y':
        Valor = 57;
        break;
    case 'Z':
        Valor = 58;
        break;
    // Caracteres especiales
    case '[':
        Valor = 59;
        break;
    case '\\':
        Valor = 60;
        break;
    case ']':
        Valor = 61;
        break;
    case '^':
        Valor = 62;
        break;
    case '_':
        Valor = 63;
        break;
    case '`':
        Valor = 64;
        break;
    // Alfabeto en minusculas
    case 'a':
        Valor = 65;
        break;
    case 'b':
        Valor = 66;
        break;
    case 'c':
        Valor = 67;
        break;
    case 'd':
        Valor = 68;
        break;
    case 'e':
        Valor = 69;
        break;
    case 'f':
        Valor = 70;
        break;
    case 'g':
        Valor = 71;
        break;
    case 'h':
        Valor = 72;
        break;
    case 'i':
        Valor = 73;
        break;
    case 'j':
        Valor = 74;
        break;
    case 'k':
        Valor = 75;
        break;
    case 'l':
        Valor = 76;
        break;
    case 'm':
        Valor = 77;
        break;
    case 'n':
        Valor = 78;
        break;
    case 'o':
        Valor = 79;
        break;
    case 'p':
        Valor = 80;
        break;
    case 'q':
        Valor = 81;
        break;
    case 'r':
        Valor = 82;
        break;
    case 's':
        Valor = 83;
        break;
    case 't':
        Valor = 84;
        break;
    case 'u':
        Valor = 85;
        break;
    case 'v':
        Valor = 86;
        break;
    case 'w':
        Valor = 87;
        break;
    case 'x':
        Valor = 88;
        break;
    case 'y':
        Valor = 89;
        break;
    case 'z':
        Valor = 90;
        break;
    // Caracteres especiales
    case '{':
        Valor = 91;
        break;
    case '|':
        Valor = 92;
        break;
    case '}':
        Valor = 93;
        break;
    case '~':
        Valor = 94;
        break;
    default:
        Valor = -1;
    }

    return Valor;
}


QString CodigoBarras::Secuencia128(int Valor){
    QString Secuencia;

    switch (Valor){
    // Caracteres especiales
    case 0:
        Secuencia = "11011001100";
        break;
    case 1:
        Secuencia = "11001101100";
        break;
    case 2:
        Secuencia = "11001100110";
        break;
    case 3:
        Secuencia = "10010011000";
        break;
    case 4:
        Secuencia = "10010001100";
        break;
    case 5:
        Secuencia = "10001001100";
        break;
    case 6:
        Secuencia = "10011001000";
        break;
    case 7:
        Secuencia = "10011000100";
        break;
    case 8:
        Secuencia = "10001100100";
        break;
    case 9:
        Secuencia = "11001001000";
        break;
    case 10:
        Secuencia = "11001000100";
        break;
    case 11:
        Secuencia = "11000100100";
        break;
    case 12:
        Secuencia = "10110011100";
        break;
    case 13:
        Secuencia = "10011011100";
        break;
    case 14:
        Secuencia = "10011001110";
        break;
    case 15:
        Secuencia = "10111001100";
        break;
    // Numeros
    case 16:
        Secuencia = "10011101100";
        break;
    case 17:
        Secuencia = "10011100110";
        break;
    case 18:
        Secuencia = "11001110010";
        break;
    case 19:
        Secuencia = "11001011100";
        break;
    case 20:
        Secuencia = "11001001110";
        break;
    case 21:
        Secuencia = "11011100100";
        break;
    case 22:
        Secuencia = "11001110100";
        break;
    case 23:
        Secuencia = "11101101110";
        break;
    case 24:
        Secuencia = "11101001100";
        break;
    case 25:
        Secuencia = "11100101100";
        break;
    // Caracteres especiales
    case 26:
        Secuencia = "11100100110";
        break;
    case 27:
        Secuencia = "11101100100";
        break;
    case 28:
        Secuencia = "11100110100";
        break;
    case 29:
        Secuencia = "11100110010";
        break;
    case 30:
        Secuencia = "11011011000";
        break;
    case 31:
        Secuencia = "11011000110";
        break;
    case 32:
        Secuencia = "11000110110";
        break;
    // Alfabeto
    case 33:
        Secuencia = "10100011000";
        break;
    case 34:
        Secuencia = "10001011000";
        break;
    case 35:
        Secuencia = "10001000110";
        break;
    case 36:
        Secuencia = "10110001000";
        break;
    case 37:
        Secuencia = "10001101000";
        break;
    case 38:
        Secuencia = "10001100010";
        break;
    case 39:
        Secuencia = "11010001000";
        break;
    case 40:
        Secuencia = "11000101000";
        break;
    case 41:
        Secuencia = "11000100010";
        break;
    case 42:
        Secuencia = "10110111000";
        break;
    case 43:
        Secuencia = "10110001110";
        break;
    case 44:
        Secuencia = "10001101110";
        break;
    case 45:
        Secuencia = "10111011000";
        break;
    case 46:
        Secuencia = "10111000110";
        break;
    case 47:
        Secuencia = "10001110110";
        break;
    case 48:
        Secuencia = "11101110110";
        break;
    case 49:
        Secuencia = "11010001110";
        break;
    case 50:
        Secuencia = "11000101110";
        break;
    case 51:
        Secuencia = "11011101000";
        break;
    case 52:
        Secuencia = "11011100010";
        break;
    case 53:
        Secuencia = "11011101110";
        break;
    case 54:
        Secuencia = "11101011000";
        break;
    case 55:
        Secuencia = "11101000110";
        break;
    case 56:
        Secuencia = "11100010110";
        break;
    case 57:
        Secuencia = "11101101000";
        break;
    case 58:
        Secuencia = "11101100010";
        break;
    // Caracteres especiales
    case 59:
        Secuencia = "11100011010";
        break;
    case 60:
        Secuencia = "11101111010";
        break;
    case 61:
        Secuencia = "11001000010";
        break;
    case 62:
        Secuencia = "11110001010";
        break;
    case 63:
        Secuencia = "10100110000";
        break;
    case 64:
        Secuencia = "10100001100";
        break;
    // Comandos/alfabeto en minusculas
    case 65:
        Secuencia = "10010110000";
        break;
    case 66:
        Secuencia = "10010000110";
        break;
    case 67:
        Secuencia = "10000101100";
        break;
    case 68:
        Secuencia = "10000100110";
        break;
    case 69:
        Secuencia = "10110010000";
        break;
    case 70:
        Secuencia = "10110000100";
        break;
    case 71:
        Secuencia = "10011010000";
        break;
    case 72:
        Secuencia = "10011000010";
        break;
    case 73:
        Secuencia = "10000110100";
        break;
    case 74:
        Secuencia = "10000110010";
        break;
    case 75:
        Secuencia = "11000010010";
        break;
    case 76:
        Secuencia = "11001010000";
        break;
    case 77:
        Secuencia = "11110111010";
        break;
    case 78:
        Secuencia = "11000010100";
        break;
    case 79:
        Secuencia = "10001111010";
        break;
    case 80:
        Secuencia = "10100111100";
        break;
    case 81:
        Secuencia = "10010111100";
        break;
    case 82:
        Secuencia = "10010011110";
        break;
    case 83:
        Secuencia = "10111100100";
        break;
    case 84:
        Secuencia = "10011110100";
        break;
    case 85:
        Secuencia = "10011110010";
        break;
    case 86:
        Secuencia = "11110100100";
        break;
    case 87:
        Secuencia = "11110010100";
        break;
    case 88:
        Secuencia = "11110010010";
        break;
    case 89:
        Secuencia = "11011011110";
        break;
    case 90:
        Secuencia = "11011110110";
        break;
    // Comandos/caracteres especiales
    case 91:
        Secuencia = "11110110110";
        break;
    case 92:
        Secuencia = "10101111000";
        break;
    case 93:
        Secuencia = "10100011110";
        break;
    case 94:
        Secuencia = "10001011110";
        break;
    // Comandos
    case 95:
        Secuencia = "10111101000";
        break;
    case 96:
        Secuencia = "10111100010";
        break;
    case 97:
        Secuencia = "11110101000";
        break;
    case 98:
        Secuencia = "11110100010";
        break;
    case 99:
        Secuencia = "10111011110";
        break;
    case 100:
        Secuencia = "10111101110";
        break;
    case 101:
        Secuencia = "11101011110";
        break;
    case 102:
        Secuencia = "11110101110";
        break;
    case 103:
        Secuencia = "11010000100";
        break;
    case 104:
        Secuencia = "11010010000";
        break;
    case 105:
        Secuencia = "11010011100";
        break;
    }

    return Secuencia;
}
