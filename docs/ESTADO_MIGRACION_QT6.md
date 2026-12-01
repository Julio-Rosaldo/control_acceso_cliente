# Estado de la migración a Qt 6

Para retomar la validación en Kubuntu/Linux desde una sesión nueva, seguir [GUIA_RETOMAR_MIGRACION_LINUX.md](./GUIA_RETOMAR_MIGRACION_LINUX.md). La línea base anterior al port está en [BASELINE_OPERATIVA.md](./BASELINE_OPERATIVA.md).

Revisión del entorno y compilación: 1 de diciembre de 2026.

## Módulos Qt

Qt 6.12.1 está instalado en este equipo. En los kits Windows revisados están presentes:

- Qt Widgets
- Qt SQL y el plugin SQLite
- Qt Print Support
- Qt SerialPort: headers, configuración CMake, librería y DLL

Los nombres de Qt SerialPort no cambiaron en Qt 6:

- qmake, tanto Qt 5 como Qt 6: QT += serialport
- CMake: find_package(Qt6 REQUIRED COMPONENTS SerialPort) y Qt6::SerialPort (con Qt 5 el target versionado es Qt5::SerialPort)
- API C++: siguen siendo QSerialPort, QSerialPortInfo, <QSerialPort> y <QSerialPortInfo>
- En Kubuntu 26.04, el paquete de desarrollo es qt6-serialport-dev

La documentación de Qt indica que el módulo es generalmente compatible a nivel de código fuente con Qt 5 y que sus consumidores suelen requerir pocos o ningún cambio, aparte del sistema de construcción. [Qt Serial Port en Qt 6](https://doc.qt.io/qt-6/qtserialport-index.html), [cambios del módulo al migrar a Qt 6](https://doc.qt.io/qt-6/qtserialport-changes-qt6.html).

Los nombres y el enlace de Print Support/SQL también permanecen como componentes PrintSupport y Sql en Qt 6; lo que sí cambió es parte de la API de impresión, ya portada en el código. [Cambios de Qt Print Support](https://doc.qt.io/qt-6/printsupport-changes-qt6.html).

## Kits y compilación local

- Kit usado: Qt 6.12.1 llvm-mingw_64 con Clang/LLVM MinGW 17.0.6.
- CMake 3.30 y Ninja.
- Configuración CMake y compilación completa de Control_de_Acceso.exe: correctas.
- Los kits LLVM MinGW y MinGW GCC 15.1 compilan el ejecutable. Para GCC fue necesario incluir temporalmente `C:\Qt\Tools\mingw1510_64\bin` en `PATH`.
- Configuración de CMake: directorio temporal del sistema, control-acceso-qt6-llvm-build; no se agregaron productos de compilación al repositorio.

La primera compilación reveló dos asuntos que se corrigieron: CMake necesitaba la raíz del proyecto en las rutas de inclusión, y los fuentes incluían headers de UI Qt 5 que estaban generados y guardados en el directorio fuente; ahora toman los headers generados por AUTOUIC. También se añadió basedatos.cpp/.h a las fuentes declaradas en el proyecto qmake heredado, y se portó la API de página de QPrinter.

Se limpiaron las advertencias detectadas: los botones de QMessageBox ahora se traducen mediante sus botones estándar, los recorridos usan `size()` en vez de `count()` y se comprueba el resultado de abrir el recurso de licencia. Si el recurso no está disponible, la ventana muestra un texto de respaldo.

## Diagnóstico del kit MinGW GCC

El fallo inicial no era una incompatibilidad de Qt ni del código. El ejecutable `g++.exe` arrancaba, pero no encontraba las DLL de tiempo de ejecución requeridas al iniciar `cc1plus.exe` porque el directorio `C:\Qt\Tools\mingw1510_64\bin` no estaba en el `PATH` de esta sesión. `cc1plus` terminaba con el código de Windows `0xC0000135` (dependencia DLL no encontrada).

Al anteponer ese directorio al `PATH`, una compilación C++ mínima funcionó; después CMake identificó GCC 15.1.0 y compiló la aplicación completa contra el kit Qt 6.12.1 `mingw_64`. El `PATH` solo se modificó en la sesión de verificación, no de forma permanente en Windows.

## Comunicación serie asíncrona

La aplicación Qt ahora procesa el protocolo existente con estados `Inactiva` y `EsperandoConfirmacion`. El manejador consume el búfer recibido byte por byte, por lo que no supone que `B2` y `C3` lleguen en la misma lectura. Se eliminó la espera activa con `processEvents()`, se añadió un timeout de 2500 ms para `C3`, y se cancela la transacción si se cierra o se pierde el puerto. El ticket se imprime únicamente después de recibir `C3` y enviar la confirmación de vuelta al Arduino.

El firmware no requirió cambios: conserva los bytes `A1`, `B2` y `C3` a 9600 baudios, con sus lecturas bloqueantes limitadas por el timeout actual de 2000 ms. El margen adicional del timeout en Qt permite tolerar latencia del transporte USB/serie. Esta modificación se compiló con LLVM MinGW y GCC MinGW; falta probar el intercambio y el tiempo límite con el hardware real.

## Límites de esta verificación

La compilación local demuestra compatibilidad con Qt 6.12.1 para Windows usando LLVM MinGW y MinGW GCC 15.1. No demuestra aún compilación en Kubuntu con Qt 6.10.2 ni ejecución de UI, impresión, SQLite o comunicación con el Arduino. Se requiere validar esos flujos en sus entornos y con el hardware real.
