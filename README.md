# Control de Acceso

Aplicación de escritorio para operar un sistema de control de acceso vehicular con Arduino, lector RFID, sensores y una pluma de estacionamiento. La PC coordina la comunicación serie y genera los tickets mediante la impresora configurada en el sistema operativo.

## Contexto

Este proyecto moderniza el reemplazo electrónico de un sistema de pluma de estacionamiento obsoleto. El sistema original se sustituyó por una aplicación Qt y un controlador Arduino. La PC se conserva como puente entre el microcontrolador y la impresora térmica: el Arduino controla la lectura RFID y las señales físicas, mientras que la PC administra la interfaz, el protocolo serie y la impresión.

La aplicación activa está migrada a Qt 6 y se construye con CMake. El firmware contraparte está en `Control_de_Acceso_MCU/`.

## Funciones

- Interfaz Qt con secciones Inicio, Opciones y Acerca de.
- Conexión configurable a un puerto serie y selección de velocidad.
- Intercambio asíncrono de comandos binarios con Arduino, con procesamiento byte a byte, manejo de errores y timeout de confirmación.
- Generación de tickets con folio, fecha y hora mediante la impresora nativa del sistema operativo.
- Configuración de tamaño, resolución y márgenes del ticket.
- Preferencias persistentes mediante `QSettings`.
- Firmware para lectura RFID, solicitud de ticket por botón, sensores, buzzer y accionamiento de la pluma.
- Paquetes CPack para Linux (`.deb` y `.tar.gz`) y Windows (`.zip`).

## Arquitectura y flujo

```text
Lector RFID / botón / sensores
              │
              ▼
       Arduino (firmware) ◄──────► Aplicación Qt en la PC ──────► Impresora del sistema
          │                         puerto serie USB/COM                 ticket
          └──────────────────────────────────────────────────────────────► pluma
```

En el flujo de cliente, el Arduino envía `0xB2` cuando se solicita un ticket. La aplicación responde `0xB2`; después el Arduino envía `0xC3` y la aplicación responde `0xC3` antes de imprimir. El Arduino espera la detección y retiro del papel antes de accionar la pluma. El comando `0xA1` indica inicio/conexión y genera una señal sonora en el firmware; la impresión manual desde Qt no inicia el ciclo de apertura.

La autorización RFID de empleado se ejecuta en el firmware. El Arduino lee una tarjeta MIFARE y compara el bloque configurado con la credencial esperada; esta decisión no se consulta en una base de datos de la PC. SQLite y el código asociado se retiraron porque no participaban en el flujo activo.

El protocolo actual usa 9600 baudios y un byte por comando. Qt mantiene una transacción mientras espera `0xC3`, con timeout de 2500 ms. El firmware usa un timeout de lectura serie de 2000 ms. El protocolo no tiene delimitador, checksum ni número de secuencia.

## Componentes principales

| Ruta | Contenido |
|---|---|
| `CMakeLists.txt` | Construcción Qt 6 y configuración de CPack. |
| `main.cpp`, `formaprincipal.*` | Inicio y ventana principal de la aplicación. |
| `MenuPrincipal/` | Vistas de opciones y acerca de. |
| `Componentes/conexionserie.*` | Puerto serie y máquina de estados del protocolo. |
| `Componentes/ticket.*` | Composición e impresión del ticket con Qt PrintSupport. |
| `Componentes/configuracion.*` | Preferencias con `QSettings`. |
| `Recursos.qrc`, `Recursos/` | Imágenes, iconos y licencia integrados en la aplicación. |
| `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino` | Firmware Arduino contraparte. |
| `Programador_RFID/`, `Control_de_Salida_MCU/` | Sketches auxiliares para preparar tarjetas y para una variante de control de salida. |
| `Esquemas Electronica/`, `Conexiones.jpg` | Proyectos Fritzing y fotografía anotada del montaje electrónico. |
| `scripts/` y `windows/` | Lanzador Linux y recursos de Windows para compilación. |
| `docs/` | Línea base operativa, estado de migración, distribución y procedimientos de compilación. |

Los archivos generados de Qt y CMake deben permanecer en `build/`; los paquetes finales se generan en `dist/`.

## Recursos de hardware y sketches auxiliares

Estos archivos complementan el firmware principal, pero no forman parte de la compilación de la aplicación Qt:

| Recurso | Descripción y alcance |
|---|---|
| [Conexiones.jpg](./Conexiones.jpg) | Fotografía anotada de un montaje con Arduino Nano, lector RFID, buzzer, conexiones para botón, sensor y bobina, optoacoplador/relé y terminales de alimentación. Sirve como referencia visual del prototipo; no confirma que el cableado instalado hoy sea idéntico ni especifica por completo tensiones, polaridades o aislamiento. |
| [Control de Acceso.fzz](<./Esquemas Electronica/Control de Acceso.fzz>) | Proyecto Fritzing del montaje/control de acceso. |
| [Diagrama RC522.fzz](<./Esquemas Electronica/Diagrama RC522.fzz>) | Proyecto Fritzing dedicado a la conexión del lector RC522. |
| [Optoacoplador.fzz](<./Esquemas Electronica/Optoacoplador.fzz>) | Proyecto Fritzing de un circuito con optoacoplador; verificar componentes, función y valores antes de reproducirlo. |
| [RFID-RC522-v2.fzpz](<./Esquemas Electronica/RFID-RC522-v2.fzpz>) | Paquete de parte para incorporar el modelo RC522 a Fritzing. |
| [Programador_RFID.ino](./Programador_RFID/Programador_RFID.ino) | Sketch independiente para tarjetas MIFARE Classic. Lee el sector 1, escribe la credencial en el bloque 4, actualiza la llave del bloque trailer 7 y verifica la escritura por puerto serie. Las escrituras sobrescriben datos y la llave del sector; usar únicamente tarjetas de prueba autorizadas y confirmar el contenido antes de ejecutar. |
| [Control_de_Salida_MCU.ino](./Control_de_Salida_MCU/Control_de_Salida_MCU.ino) | Variante de firmware para salida. Conserva el intercambio `A1/B2/C3`, pero no define el sensor de papel y usa una espera fija de 4 segundos antes de abrir la pluma del cliente. No es el firmware principal descrito en la sección de arquitectura. |
| [Qt Icons.png](./Qt%20Icons.png) | Captura de una herramienta de referencia de iconos estándar de Qt; no es un recurso usado directamente por la aplicación ni un esquema Arduino. |

Los proyectos `.fzz` son archivos editables de Fritzing; el `.fzpz` es una parte empaquetada de esa herramienta. Los esquemas y la fotografía son material de diseño/referencia, no una certificación eléctrica ni un as-built. La [línea base operativa](docs/BASELINE_OPERATIVA.md) registra señales y puntos que aún requieren confirmación en sitio. Antes de energizar o conectar la pluma, contrastar cada esquema con el circuito real y verificar alimentación, niveles lógicos, polaridad, aislamiento y etapa de potencia.

## Requisitos

### Aplicación de escritorio

- CMake 3.21 o posterior.
- Compilador de C++17.
- Qt 6.10 o posterior, con Core, Gui, Widgets, PrintSupport y SerialPort.
- Ninja recomendado como generador de CMake.

Cada plataforma debe compilarse con un kit Qt y un compilador de la misma plataforma y arquitectura. El paquete de Windows actual se genera con Qt 6.12.1 MinGW 64-bit y GCC 15.1. Linux se validó en Kubuntu 26.04 LTS x86_64 con Qt 6.10.2.

### Firmware

- Arduino IDE o toolchain compatible con la placa que se use en la instalación.
- Biblioteca Arduino `MFRC522`.
- Lector RFID MFRC522 y periféricos conectados conforme al cableado de la instalación.

La placa y el cableado deben confirmarse en sitio; el repositorio no fija un modelo de placa específico.

## Compilar la aplicación

Desde la raíz del repositorio:

### Linux

En Ubuntu/Kubuntu, instalar las herramientas y módulos de desarrollo:

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-serialport-dev
```

Configurar y compilar en modo Release:

```sh
cmake -S . -B build/linux-release -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/opt/control-de-acceso
cmake --build build/linux-release --parallel
```

Para una compilación de desarrollo, usar `-DCMAKE_BUILD_TYPE=Debug`; el ejecutable de build Linux se llama `Control_de_Acceso-real`:

```sh
cmake -S . -B build/linux-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/linux-debug --parallel
./build/linux-debug/Control_de_Acceso-real
```

### Windows

Usar un kit Qt MinGW x64 con su compilador MinGW correspondiente. El entorno actual necesita anteponer al `PATH` el directorio de MinGW, el `bin` del kit Qt, CMake y Ninja. La guía contiene los comandos PowerShell exactos y los pasos para comprobar el ZIP:

- [Generar manualmente los binarios Windows](docs/GENERAR_BINARIOS_WINDOWS.md)

## Crear paquetes distribuibles

La configuración CMake instala la aplicación y despliega las bibliotecas y plugins Qt necesarios para CPack. Windows incluye además el runtime MinGW. Construir en el sistema destino de cada plataforma y comprobar el paquete en una máquina o VM limpia antes de distribuirlo.

- [Distribución Linux, Windows y macOS](docs/DISTRIBUCION.md): dependencias, comandos CPack, contenido y pruebas de aceptación.
- Linux produce `.deb` y `.tar.gz` en `dist/linux/`.
- Windows produce `.zip` en `dist/windows/`.
- macOS produce `.dmg` con una aplicación `.app` autocontenida en `dist/macos/`.

Los paquetes todavía requieren aceptación en un Windows limpio y pruebas con el Arduino y la impresora físicos. El paquete Linux declara CUPS como dependencia del `.deb`; la impresora y su driver se configuran en el sistema destino.

## Cargar el firmware

1. Abrir `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino` en Arduino IDE.
2. Instalar la biblioteca `MFRC522` si no está disponible.
3. Seleccionar la placa y el puerto que correspondan al hardware instalado.
4. Compilar y cargar el firmware.
5. Configurar la aplicación con el puerto serie correspondiente y 9600 baudios.

Los valores de pines y la lógica de sensores están descritos en [BASELINE_OPERATIVA.md](docs/BASELINE_OPERATIVA.md). No asumir la polaridad ni el cableado a partir del código: confirmar las señales con el hardware instalado.

## Configuración inicial de la aplicación

En **Opciones**:

1. Seleccionar o escribir el puerto serie y guardarlo.
2. Confirmar 9600 baudios y los comandos `A1`, `B2` y `C3`, que son los valores por defecto del firmware actual.
3. Ajustar tamaño, resolución y márgenes de papel para la impresora instalada.
4. Revisar el folio actual; su reinicio está disponible desde Acerca de mediante diez pulsaciones sobre el icono correspondiente.

La aplicación guarda opciones con `QSettings` bajo la organización `Julio Rosaldo` y el nombre `Control Acceso`. Las preferencias anteriores se conservan; actualizar el programa no las reemplaza automáticamente por los valores predeterminados actuales. Una instalación nueva deja el puerto sin seleccionar.

## Seguridad y límites operativos

El firmware contiene la clave MIFARE y el valor esperado para autorizar la tarjeta de empleado. No son secretos protegidos por el protocolo ni deben tratarse como credenciales seguras; revisar el mecanismo de autorización antes de usarlo en una instalación con requisitos de seguridad modernos.

El Arduino usa esperas bloqueantes al negociar la impresión, detectar el papel y esperar la liberación del sensor de ocupación. Una alarma de falta de papel no cancela por sí sola el ciclo. La PC no recibe el resultado de autorización RFID. Antes de operar una pluma real, confirmar en sitio pines, niveles eléctricos, actuador, sensores, estados seguros y comportamiento ante fallas de comunicación o falta de papel.

La compilación y las pruebas de interfaz/protocolo emulado no demuestran que funcionen una impresora física, los permisos del puerto serie, el cableado ni el mecanismo de la pluma. Estas pruebas requieren equipo conectado y condiciones controladas.

## Documentación del proyecto

- [Línea base operativa y protocolo](docs/BASELINE_OPERATIVA.md)
- [Estado de migración Qt 6](docs/ESTADO_MIGRACION_QT6.md)
- [Guía para retomar la validación Linux](docs/GUIA_RETOMAR_MIGRACION_LINUX.md)
- [Procedimiento manual de compilación Windows](docs/GENERAR_BINARIOS_WINDOWS.md)
- [Preparación y validación de paquetes](docs/DISTRIBUCION.md)

## Licencia

El componente Qt se distribuye bajo LGPL 3.0. El texto de la licencia se incluye en [Recursos/lgpl-3.0.txt](Recursos/lgpl-3.0.txt) y se muestra desde la vista Acerca de. Consultar también las licencias y condiciones de la biblioteca Arduino `MFRC522` y de cualquier componente adicional usado en la distribución.
