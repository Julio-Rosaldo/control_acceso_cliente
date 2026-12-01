# Línea base operativa

## Propósito y alcance

Esta nota fija el comportamiento observable en el código heredado antes de modernizarlo. La PC se conserva como puente entre el Arduino y la impresora térmica: el microcontrolador lee RFID y sensores y controla la pluma; la aplicación Qt administra el puerto serie, la interfaz y la impresión.

La línea base describe lo que hace el código, no garantiza que coincida con el cableado ni con la operación física instalada. Los niveles eléctricos, periféricos y tiempos marcados «por confirmar» requieren verificación en sitio.

## Objetivo de plataforma

- Matriz de distribución definida: Ubuntu 26.04.1 LTS x86_64 con KDE Plasma 6.6.7, igual a este host, y Windows 11 x64.
- Qt 6.10.2 es la versión fijada para los dos destinos; en Windows usar el kit x64 MSVC 2022 para mantener una toolchain oficial y generar el ZIP en un host Windows nativo.
- CMake ahora prepara paquetes Linux `.deb`/`.tar.gz` y Windows `.zip`, incluyendo el runtime y plugins de Qt detectados. Los paquetes requieren probarse en equipos destino limpios; cada plataforma se compila en su propio sistema.
- La versión heredada se generó con Qt 5.14.2; usarla solo como referencia histórica.
- El firmware Arduino no depende de Qt. Se mantiene como controlador del hardware y se actualiza en coordinación con el protocolo de la PC.

## Componentes y responsabilidades

| Componente | Responsabilidad observada |
|---|---|
| Aplicación Qt | UI, conexión serie, impresión de tickets y opciones. El código SQLite permanece como legacy fuera del ejecutable. |
| Arduino | RFID MFRC522, botón, sensor de papel, detector de bobina, buzzer y activación de pluma. |
| Impresora térmica | Recibe el ticket desde la PC mediante el sistema de impresión nativo. |

## Protocolo serie actual

Configuración del firmware: 9600 baudios, timeout de lectura serie 2000 ms. El valor por defecto de una instalación nueva de Qt ahora es 9600. Las preferencias guardadas con versiones anteriores se conservan y pueden requerir corrección manual.

| Byte | Nombre | Dirección y efecto |
|---|---|---|
| `0xA1` | Inicio | Qt → Arduino. Arduino produce dos pulsos cortos de buzzer. No es una confirmación de disponibilidad ni prueba de impresión. |
| `0xB2` | Solicitud de impresión | Arduino → Qt al pulsar el botón de cliente con bobina libre. Qt responde con `0xB2`. |
| `0xC3` | Confirmación | Arduino → Qt tras recibir `0xB2`; Qt responde `0xC3`. Arduino concede el estado de entrada de cliente. |

La secuencia de cliente es: botón → Arduino envía `B2` → Qt responde `B2` → Arduino envía `C3` → Qt responde `C3` e inicia impresión → Arduino espera la señal del sensor de papel y su retiro → Arduino acciona la pluma.

El protocolo es binario y de un byte por comando. No tiene delimitador, número de secuencia, checksum ni mensaje explícito de error. Qt consume el búfer byte por byte y mantiene la transacción abierta mientras espera `C3`; el timeout del lado Qt es 2500 ms. La recepción de bytes en eventos separados se validó con un PTY. El firmware mantiene sus lecturas bloqueantes con timeout de aproximadamente 2 s.

## Flujos de operación observados

### Empleado con RFID

1. Arduino detecta una tarjeta MIFARE y autentica el sector indicado por el firmware con una clave estática compilada.
2. Lee el bloque 4 y lo compara byte por byte con el texto `EMPLEADOCHAPUR63`.
3. Coincidencia: fija acceso de empleado y acciona la pluma sin imprimir ticket.
4. No coincide o falla la autenticación: fija acceso denegado y genera una secuencia de cuatro pulsos.

El código revisado no comunica el resultado RFID a Qt. La aceptación ocurre en el Arduino; la PC no valida esa tarjeta contra su SQLite en el flujo activo.

### Cliente por botón y ticket

1. El botón se considera pulsado cuando su entrada cambia a LOW y el detector de bobina está LOW.
2. Arduino solicita el ticket por el protocolo anterior. Si la negociación falla, asigna acceso denegado.
3. Tras la confirmación, la PC imprime. Arduino espera papel y que el cliente lo retire; después acciona la pluma y espera que la bobina quede libre.
4. El timeout de 5000 ms solo activa alarmas repetidas mientras espera el papel; no cancela por sí mismo la operación.

### Impresión manual desde Qt

El botón de imprimir en Qt envía `0xA1` si el puerto está conectado e imprime un ticket de prueba/no cliente en el sentido de no esperar el ciclo de papel de Arduino. El firmware solo interpreta `0xA1` como señal sonora; no abre la pluma.

## Mapa de señales del firmware

| Pin Arduino | Nombre | Uso observado | Estado lógico/eléctrico por confirmar |
|---:|---|---|---|
| 2 | `pinBoton` | Botón de solicitud de ticket; pulsación detectada en LOW. | Sí |
| 3 | `pinCoil` | Detector de ocupación; LOW se interpreta como libre al pulsar y al final del ciclo de cliente. | Sí |
| 4 | `pinSensor` | Sensor de papel; el código espera primero salir de HIGH y luego salir de LOW. | Sí; verificar qué nivel significa papel presente y retiro. |
| 5 | `pinBuzzer` | Señales de inicio, acceso y error. | Polaridad/circuito por confirmar. |
| 6 | `pinPluma` | Salida a pluma: HIGH al iniciar, LOW durante 1500 ms para accionar. | Interfaz de potencia y estado seguro por confirmar. |
| 9 | `RST_PIN` | Reset del lector MFRC522. | Cableado por confirmar. |
| 10 | `SS_PIN` | Selección SPI del MFRC522. | Cableado por confirmar. |

Los pines 2, 3 y 4 usan `INPUT` sin resistencias internas activadas en el código. Hay que identificar resistencias/pull-ups externos antes de modificar polaridad o modo de entrada.

## Parámetros de tiempo y estados

- Antirrebote de botón: 100 ms.
- Timeout por lectura serie del MCU: 2000 ms.
- Reintento/reset del lector RFID: cada 3333 ms.
- Alarma de espera de papel: empieza tras 5000 ms y se repite; no tiene límite total en el código observado.
- Pulso de apertura de pluma: 1500 ms.
- Alarmas: inicio, dos pulsos; error, cuatro pulsos, con 100 ms encendido y 50 ms apagado.

Estos valores son los del fuente. Confirmar su intención con los tiempos reales de impresora, mecanismo y sensores.

## Hallazgos que condicionan el siguiente paso

1. Las instalaciones nuevas usan valores por defecto alineados con firmware: 9600 baudios, comandos `A1/B2/C3` y parámetros de papel equivalentes a Restaurar. Las preferencias antiguas guardadas no se sobrescriben.
2. El selector de puerto acepta nombres enumerados por Qt y rutas manuales para emuladores PTY. La apertura comprueba el resultado del sistema y reporta el error.
3. Arduino bloquea el ciclo mientras espera respuestas y sensores, y el timeout de papel no termina el ciclo. Comportamiento de seguridad ante cable desconectado o sensor averiado requiere validación física antes de cambiarlo.
4. `BaseDatos::Conectar()` está comentado en el punto de entrada, y la validación de tarjeta en la UI Qt también está comentada. La base de datos no participa en el flujo RFID activo; el código SQLite legacy se conserva fuera del target de aplicación.
5. La compilación y ejecución de Linux se comprobaron con Qt 6.10.2. Impresión nativa y hardware real siguen pendientes de validación.
6. El flujo de empaquetado CMake/CPack genera `.deb` y `.tar.gz` en Linux. Windows tiene configurado el paquete `.zip`, pero debe compilarse y empaquetarse en un host Windows para que la etapa de despliegue ejecute `windeployqt`.

## Verificaciones pendientes en sitio

- Modelo de Arduino, revisión de placa, tensión lógica, alimentación y circuito de potencia de pluma.
- Modelo del MFRC522 y tipo de tarjetas; confirmar sector, bloque, acceso y credencial esperada con tarjetas autorizadas y no autorizadas.
- Diagrama de cableado, resistencias y polaridad de botón, bobina, sensor, buzzer y actuador.
- Marca/modelo de impresora, interfaz (USB/serie/red), ancho de papel, DPI, márgenes, driver instalado y configuración de corte.
- Puerto serie real y comportamiento al abrirlo (incluido posible reset del Arduino), baudrate y formato de trama (bits/paridad/stop/flujo).
- Qué debe ocurrir operacionalmente ante atasco, falta de papel prolongada, pérdida de comunicación, reinicio de PC o Arduino y doble pulsación.
- Prueba de cada paquete en una máquina/VM limpia sin Qt; revisar dependencias del escritorio, impresión, puerto serie y permisos de usuario.
- Definir instalador Windows (MSI/Inno Setup), firma de binarios y canal de actualización si se requieren para la distribución final.

Las instrucciones y comandos para generar y validar los paquetes están en [DISTRIBUCION.md](./DISTRIBUCION.md).

## Referencias al código heredado

- Aplicación y conexión: `main.cpp`, `formaprincipal.cpp`, `Componentes/conexionserie.cpp`, `Componentes/configuracion.cpp`, `Componentes/ticket.cpp`.
- Controlador y lógica física: `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino`.
- Proyecto de construcción heredado: `Control_de_Acceso.pro` y `Makefile`.

