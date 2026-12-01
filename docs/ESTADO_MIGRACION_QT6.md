# Estado de la migración a Qt 6

Para retomar la validación en Ubuntu 26.04/KDE desde una sesión nueva, seguir [GUIA_RETOMAR_MIGRACION_LINUX.md](./GUIA_RETOMAR_MIGRACION_LINUX.md). La línea base anterior al port está en [BASELINE_OPERATIVA.md](./BASELINE_OPERATIVA.md). La matriz de entrega Linux/Windows 11 y los comandos para CPack están en [DISTRIBUCION.md](./DISTRIBUCION.md).

Revisión del entorno y compilación: 1 de diciembre de 2026.

## Módulos Qt y construcción Linux

La aplicación activa requiere Qt Core, Gui, Widgets, PrintSupport y SerialPort. SQLite y Qt SQL fueron retirados porque el flujo activo no los utiliza.

El proyecto fija Qt 6.10 como mínimo. En este equipo se instalaron y verificaron Qt 6.10.2, CMake 4.2.3, Ninja 1.13.2 y G++ 15.2. La configuración CMake y compilación limpia Linux terminaron correctamente. Los productos de esa comprobación quedaron en `/tmp/control-acceso-qt6-check`.

El paquete Windows actual se genera con Qt 6.12.1 MinGW 64-bit y GCC 15.1. CMake es el único sistema de construcción activo.

## Revisión de UI y configuración inicial

Se añadió una barra superior visible con navegación a Inicio, Opciones, Acerca de y Salir. Se verificó el arranque en Wayland, las vistas y pestañas, recursos gráficos, licencia y cierre.

Para instalaciones nuevas, los valores por defecto ahora coinciden con el firmware: 9600 baudios, bytes `A1`, `B2`, `C3` y disposición de papel equivalente a Restaurar. No se sobrescriben preferencias previas guardadas. El puerto queda sin configurar hasta que se elija uno; el selector admite nombres enumerados y rutas manuales como `/dev/pts/N`.

## Distribución Windows y documentación

El ZIP Windows se construye con Qt 6.12.1 MinGW x64/GCC 15.1. La versión visible de la aplicación en Acerca de es 1.2. La documentación del proyecto ya está versionada con Git junto al código; su historial de cambios se consulta con el historial del repositorio.

## Comunicación serie asíncrona

La aplicación procesa el protocolo con estados `Inactiva` y `EsperandoConfirmacion`, consume bytes individualmente y tiene timeout Qt de 2500 ms para `C3`. En PTY se comprobó respuesta `B2`, recepción de `C3` en un evento separado, byte inesperado y timeout; la impresión se sustituyó por un contador durante esa prueba. La apertura directa de rutas PTY ahora está permitida y se valida mediante `QSerialPort::open()`.

El firmware conserva los bytes `A1`, `B2` y `C3` a 9600 baudios, con lecturas limitadas por timeout de 2000 ms. El intercambio no se ha probado con Arduino real.

## Límites de esta verificación

La UI y el protocolo emulado no validan impresión nativa, impresora térmica, permisos USB/serie ni el actuador. En este sistema `lpstat` no reporta impresoras configuradas. La prueba final de ticket, papel, sensores y pluma sigue pendiente con hardware físico.

## Diagnóstico del kit MinGW GCC

El fallo inicial no era una incompatibilidad de Qt ni del código. El ejecutable `g++.exe` arrancaba, pero no encontraba las DLL de tiempo de ejecución requeridas al iniciar `cc1plus.exe` porque el directorio `C:\Qt\Tools\mingw1510_64\bin` no estaba en el `PATH` de esta sesión. `cc1plus` terminaba con el código de Windows `0xC0000135` (dependencia DLL no encontrada).

Al anteponer ese directorio al `PATH`, una compilación C++ mínima funcionó; después CMake identificó GCC 15.1.0 y compiló la aplicación completa contra el kit Qt 6.12.1 `mingw_64`. El `PATH` solo se modificó en la sesión de verificación, no de forma permanente en Windows.
