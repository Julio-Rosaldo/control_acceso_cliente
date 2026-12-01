# Generar el paquete de macOS

El proyecto genera una imagen `.dmg` con `Control de Acceso.app` y las bibliotecas, frameworks y plugins Qt requeridos. Construye en un Mac con el kit Qt para la arquitectura destino.

## Entorno de referencia

- macOS con Xcode y Command Line Tools.
- Qt 6.10 o posterior, módulos Core, Gui, Widgets, PrintSupport y SerialPort.
- CMake 3.21 o posterior y Ninja.
- Apple Silicon produce `arm64`; Intel requiere Qt y compilador para `x86_64`. No mezclar arquitecturas.

## Compilar y empaquetar

Desde la raíz del repositorio, ajusta `CMAKE_PREFIX_PATH` a la carpeta `macos` del kit Qt instalado:

```sh
export PATH="$HOME/Qt/Tools/CMake/CMake.app/Contents/bin:$HOME/Qt/Tools/Ninja:$HOME/Qt/6.12.1/macos/bin:$PATH"
cmake -S . -B build/macos-release -G Ninja \\
  -DCMAKE_BUILD_TYPE=Release \\
  -DCMAKE_PREFIX_PATH="$HOME/Qt/6.12.1/macos"
cmake --build build/macos-release --parallel
mkdir -p dist/macos
cpack --config build/macos-release/CPackConfig.cmake -B dist/macos -G DragNDrop
```

El paquete esperado se llama `dist/macos/control-de-acceso-1.0.0-Darwin-arm64.dmg` en Apple Silicon. CPack instala `Control de Acceso.app` y el script de despliegue Qt incorpora las dependencias. El identificador del bundle es `mx.com.chapur.control-de-acceso`.

## Revisión y prueba

Monta el DMG, copia la aplicación a `/Applications` y ábrela. Comprueba Inicio, Opciones, Acerca de y cierre. En un Mac limpio sin Qt, valida también que abra sin el SDK instalado. La prueba del paquete no verifica una impresora, Arduino, permisos del puerto serie ni el actuador.

Para distribuir fuera de un entorno interno, firma el bundle con una identidad Developer ID y notarízalo con una cuenta Apple Developer. Este proceso requiere credenciales y no está incluido en la generación local del paquete; un DMG sin firma/notarización puede mostrar advertencias de Gatekeeper.
