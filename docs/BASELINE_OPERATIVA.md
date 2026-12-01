# Línea base operativa

## Propósito y alcance

Esta nota fija el comportamiento observable en el código heredado antes de modernizarlo. La PC se conserva como puente entre el Arduino y la impresora térmica: el microcontrolador lee RFID y sensores y controla la pluma; la aplicación Qt administra el puerto serie, la interfaz y la impresión.

La línea base describe lo que hace el código, no garantiza que coincida con el cableado ni con la operación física instalada. Los niveles eléctricos, periféricos y tiempos marcados «por confirmar» requieren verificación en sitio.

## Objetivo de plataforma

- Qt 6.10.2 como versión objetivo inicial para Kubuntu 26.04 LTS.
- Mantener Windows y Linux como plataformas objetivo para la aplicación Qt; definir la versión de Windows y la arquitectura de compilación en la matriz de despliegue.
- La versión heredada se generó con Qt 5.14.2; usarla solo como referencia histórica.
- El firmware Arduino no depende de Qt. Se mantiene como controlador del hardware y se actualiza en coordinación con el protocolo de la PC.

## Componentes y responsabilidades

| Componente | Responsabilidad observada |
|---|---|
| Aplicación Qt | UI, conexión serie, impresión de tickets, opciones, administración SQLite prevista en componentes presentes. |
| Arduino | RFID MFRC522, botón, sensor de papel, detector de bobina, buzzer y activación de pluma. |
| Impresora térmica | Recibe el ticket desde la PC mediante el sistema de impresión nativo. |

## Protocolo serie actual

Configuración del firmware: 9600 baudios, timeout de lectura serie 2000 ms. El código heredado de Qt usa 1200 como valor por defecto si no hay configuración guardada; por tanto, la conexión no es fiable hasta que se configura explícitamente a 9600.

| Byte | Nombre | Dirección y efecto |
|---|---|---|
| `0xA1` | Inicio | Qt → Arduino. Arduino produce dos pulsos cortos de buzzer. No es una confirmación de disponibilidad ni prueba de impresión. |
| `0xB2` | Solicitud de impresión | Arduino → Qt al pulsar el botón de cliente con bobina libre. Qt responde con `0xB2`. |
| `0xC3` | Confirmación | Arduino → Qt tras recibir `0xB2`; Qt responde `0xC3`. Arduino concede el estado de entrada de cliente. |

La secuencia de cliente es: botón → Arduino envía `B2` → Qt responde `B2` → Arduino envía `C3` → Qt responde `C3` e inicia impresión → Arduino espera la señal del sensor de papel y su retiro → Arduino acciona la pluma.

El protocolo es binario y de un byte por comando. No tiene delimitador, número de secuencia, checksum ni mensaje explícito de error. La aplicación asume que `C3` está disponible al leer la respuesta; debe probarse con respuestas fragmentadas o tardías. Qt también limpia buffers antes de contestar, lo cual puede descartar bytes pendientes. Ambos extremos tienen lecturas bloqueantes con timeout de aproximadamente 2 s.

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

1. Los valores por defecto Qt no corresponden al firmware: baudrate Qt `1200` vs MCU `9600`; comandos Qt `255` vs `A1/B2/C3`. `RestaurarComandos()` guarda los bytes correctos, pero no se observa una llamada obligatoria al inicio.
2. La lectura Qt del segundo byte de respuesta puede acceder a una posición inexistente si los bytes llegan en momentos separados; no debe tratarse `readyRead` como un mensaje completo.
3. Arduino bloquea el ciclo mientras espera respuestas y sensores, y el timeout de papel no termina el ciclo. Comportamiento de seguridad ante cable desconectado o sensor averiado requiere validación física antes de cambiarlo.
4. `BaseDatos::Conectar()` está comentado en el punto de entrada, y la validación de tarjeta en la UI Qt también está comentada. La base de datos no participa en el flujo RFID activo descrito arriba.
5. El proyecto Qt incluye fuentes presentes en el árbol que no están declaradas en el `.pro`; primero habrá que reconciliar el conjunto real de fuentes para obtener una compilación limpia.

## Verificaciones pendientes en sitio

- Modelo de Arduino, revisión de placa, tensión lógica, alimentación y circuito de potencia de pluma.
- Modelo del MFRC522 y tipo de tarjetas; confirmar sector, bloque, acceso y credencial esperada con tarjetas autorizadas y no autorizadas.
- Diagrama de cableado, resistencias y polaridad de botón, bobina, sensor, buzzer y actuador.
- Marca/modelo de impresora, interfaz (USB/serie/red), ancho de papel, DPI, márgenes, driver instalado y configuración de corte.
- Puerto serie real y comportamiento al abrirlo (incluido posible reset del Arduino), baudrate y formato de trama (bits/paridad/stop/flujo).
- Qué debe ocurrir operacionalmente ante atasco, falta de papel prolongada, pérdida de comunicación, reinicio de PC o Arduino y doble pulsación.
- Versión y arquitectura de Windows objetivo para construir y distribuir Qt 6 en ambos sistemas.

## Referencias al código heredado

- Aplicación y conexión: `main.cpp`, `formaprincipal.cpp`, `Componentes/conexionserie.cpp`, `Componentes/configuracion.cpp`, `Componentes/ticket.cpp`.
- Controlador y lógica física: `Control_de_Acceso_MCU/Control_de_Acceso_MCU.ino`.
- Proyecto de construcción heredado: `Control_de_Acceso.pro` y `Makefile`.

