# Guía para retomar la migración Qt 6 en Linux

Este documento resume la validación en Ubuntu 26.04 de 64 bits con Qt 6.10.2 y los pasos aún pendientes con hardware real.

## Objetivo y alcance

- Migrar la aplicación de escritorio Qt heredada a Qt 6 y conservar compatibilidad Windows/Linux.
- La PC sigue siendo el puente entre el Arduino y la impresora térmica: la PC imprime; el Arduino lee RFID y sensores y controla la pluma.
- `Control_Acceso` corresponde a un scrapeo histórico de Windows Forms. No es parte de la migración Qt y debe ignorarse.
- `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino` sí es el firmware contraparte de la aplicación Qt.
- No rediseñar el hardware ni cambiar el protocolo Arduino en la primera validación Linux.

El contexto operativo y el comportamiento original están descritos en [BASELINE_OPERATIVA.md](./BASELINE_OPERATIVA.md). El inventario técnico del port y su historial de compilación están en [ESTADO_MIGRACION_QT6.md](./ESTADO_MIGRACION_QT6.md).

## Estado confirmado al entregar

- La versión histórica de Qt fue 5.14.2; el objetivo actual es Qt 6.10 como mínimo.
- La aplicación ya tiene un `CMakeLists.txt` con `find_package(Qt6 6.10 REQUIRED ...)`. Para la ruta moderna se debe usar CMake; el `.pro` se conserva solo como referencia heredada.
- El proyecto completo compiló en Windows con Qt 6.12.1 mediante LLVM MinGW 17.0.6 y MinGW GCC 15.1.
- El kit GCC de Windows necesitó anteponer `C:\Qt\Tools\mingw1510_64\bin` al `PATH` del proceso porque `cc1plus.exe` no encontraba una DLL de runtime. Esto es específico del entorno Windows y no implica un fallo del proyecto en Linux.
- La recepción serie Qt es asíncrona. Procesa los bytes del búfer uno por uno, usa los estados `Inactiva`/`EsperandoConfirmacion` y timeout de 2500 ms; no ejecuta un bucle de espera ni imprime hasta completar `B2`/`C3`.
- En Ubuntu 26.04 con Qt 6.10.2 la configuración CMake, compilación, arranque de UI, navegación, recursos y cierre ya se validaron. La máquina de estados se probó con PTY; impresión y hardware físico siguen pendientes.
- Los defaults para instalaciones nuevas ya corresponden al firmware: 9600 baudios, comandos `A1`/`B2`/`C3` y parámetros de papel equivalentes a Restaurar.
- El selector de puerto permite escribir una ruta manual, incluidos `/dev/pts/N`; `QSerialPort::open()` valida si puede abrirse.
- SQLite es un flujo legacy desconectado: `Componentes/basedatos.*` se conserva, pero no forma parte del ejecutable ni requiere Qt SQL/plugin SQLite.

## Archivos principales

- `CMakeLists.txt`: construcción Qt 6; incluye Core, Gui, Widgets, PrintSupport y SerialPort.
- `main.cpp`, `formaprincipal.*`, `MenuPrincipal/`: entrada y UI Qt.
- `Componentes/conexionserie.*`: protocolo asíncrono serie y reconexión.
- `Componentes/ticket.*`: composición del ticket mediante `QPrinter`/`QPainter`.
- `Componentes/configuracion.*`: preferencias persistidas en `QSettings`.
- `Componentes/basedatos.*`: código SQLite legacy preservado, fuera del build y sin llamadas activas.
- `Recursos.qrc` y `Recursos/`: recursos embebidos requeridos por la UI.
- `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino`: firmware Arduino.

Los headers `.ui_*.h`, `Makefile`, `.o`, ejecutables y otros archivos generados que ya aparezcan junto a los fuentes vienen de la construcción qmake anterior. No deben ser la fuente de verdad de la compilación CMake. Mantener los productos Linux en un directorio de build separado.

## Plataforma y dependencias Linux

El índice oficial de paquetes de Ubuntu Resolute (26.04 LTS) publica Qt 6.10.2, incluyendo `qt6-base-dev` y `qt6-serialport-dev`: [qt6-base-dev](https://packages.ubuntu.com/resolute/qt6-base-dev), [qt6-serialport-dev](https://packages.ubuntu.com/resolute/qt6-serialport-dev).

En la VM, instalar herramientas y módulos de desarrollo:

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-serialport-dev
```

`qt6-base-dev` contiene los módulos base utilizados aquí, incluidos Widgets y PrintSupport; `qt6-serialport-dev` aporta SerialPort. No instalar paquetes Qt 5 para resolver dependencias de esta aplicación.

Registrar las versiones efectivamente instaladas antes de compilar:

```sh
cmake --version
apt-cache policy qt6-base-dev qt6-serialport-dev
```

El paquete es de la sección `universe`; si APT no lo encuentra, comprobar que el repositorio Universe esté habilitado.

## Compilación desde cero

Copiar o clonar el proyecto a una carpeta del disco Linux de la VM (por ejemplo, `~/src/control_acceso_cliente`). Evitar generar los objetos CMake dentro de una carpeta compartida de VirtualBox montada desde Windows. Desde la raíz del proyecto:

```sh
cmake -S . -B build/linux-qt6 -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/linux-qt6 --parallel
```

El ejecutable esperado es `build/linux-qt6/Control_de_Acceso`. Para ejecutarlo desde la raíz:

```sh
./build/linux-qt6/Control_de_Acceso
```

Si CMake falla, guardar la salida completa y corregir primero errores de configuración, include, compilador o módulos ausentes. Confirmar qué Qt detectó CMake en `build/linux-qt6/CMakeCache.txt` (`Qt6_DIR`) y que el prefijo pertenezca a `/usr`, no a una instalación Qt 5 ni a un kit Windows compartido.

## Primer arranque y configuración

La aplicación persiste preferencias con `QSettings` bajo la organización `Julio Rosaldo` y la aplicación `Control Acceso`. Las preferencias de Windows no migran automáticamente a la VM.

Los defaults para una instalación nueva ya están alineados con el firmware: 9600 baudios, comandos `A1`/`B2`/`C3` y disposición de papel equivalente a Restaurar. Aún hay que seleccionar y guardar el puerto real. Si se conservaron valores antiguos en `QSettings`, restaurar los comandos/disposición o introducir los valores correctos; las preferencias existentes no se sobrescriben automáticamente.

El flujo RFID activo está en el firmware; SQLite no participa en la autorización actual. El código `Componentes/basedatos.*` se conserva como referencia, pero no se compila ni enlaza en la aplicación y el target no requiere Qt SQL.

## Lista de verificación Linux

1. Configuración CMake desde una carpeta de build limpia y compilación completa.
2. Arranque de la ventana en X11/Wayland, navegación por las vistas y cierre.
3. Recursos gráficos, texto en español, iconos y licencia cargan correctamente.
4. Registrar warnings/runtime plugins. No declarar impresión verificada solo porque se creó `QPrinter`.
5. Probar la máquina de estados serie con un par PTY/emulador: la ruta `/dev/pts/N` se puede escribir en el selector editable. Verificar `B2`, `C3` en eventos separados, byte inesperado, timeout y desconexión. No ejecutar una prueba que abra la pluma real sin control del sitio.
6. Luego, si se dispone del Arduino, habilitar USB passthrough en VirtualBox. El dispositivo USB se entrega al invitado y deja de estar disponible en Windows mientras está conectado a la VM; ver [soporte USB en VirtualBox](https://download.virtualbox.org/virtualbox/7.2.22/UserManual.pdf).
7. Revisar permisos serie en el invitado (`/dev/ttyACM*` o `/dev/ttyUSB*`, grupo `dialout` en Ubuntu). No ejecutar la aplicación como root como workaround.
8. La prueba final de la pluma, papel y ticket debe hacerse en el hardware físico y validar también el driver/sistema de impresión de Ubuntu 26.04/KDE.

## Protocolo y criterios de no regresión

El protocolo que debe permanecer intacto durante la compilación Linux es: `A1` Qt→MCU (buzzer de inicio), `B2` MCU→Qt (solicitud), respuesta `B2` Qt→MCU, `C3` MCU→Qt (confirmación), respuesta `C3` Qt→MCU e impresión del ticket por la PC. El firmware conserva 9600 baudios y `Serial.setTimeout(2000)`. Consultar la línea base antes de modificar sensores, RFID, tiempos o comportamiento mecánico.

La prueba de serie debe confirmar que bytes recibidos en distintos eventos `readyRead` se procesan correctamente, que un `C3` inesperado no produce ticket, que al vencer el temporizador se cancela la transacción y que se manda la respuesta `C3` antes de imprimir. El timeout Qt es 2500 ms para dar margen de transporte frente a la espera de 2000 ms del firmware.

## Qué pedir/registrar al continuar

Al continuar en otra sesión, indicar que se lea primero esta guía, [BASELINE_OPERATIVA.md](./BASELINE_OPERATIVA.md) y [ESTADO_MIGRACION_QT6.md](./ESTADO_MIGRACION_QT6.md). La siguiente validación requiere el Arduino conectado, permisos serie del usuario, impresora/driver configurados y pruebas físicas controladas. Mantener separada la evidencia de compilación, UI, impresión, protocolo serie y operación física.
