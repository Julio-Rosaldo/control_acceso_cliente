# Preparar paquetes de distribución

## Alcance actual

CMake produce paquetes Release para una sola arquitectura por compilación:

- Linux: Ubuntu 26.04.1 LTS x86_64 con KDE Plasma 6.6.7, el mismo entorno de este host; `.deb` y `.tar.gz` autocontenido para pruebas.
- Windows: Windows 10/11 x64 con Qt 6.12.1 MinGW 64-bit y GCC 15.1; `.zip` con `windeployqt`, plugins de Qt y runtime MinGW junto al ejecutable.
- macOS: `.dmg` con el bundle `.app` y frameworks/plugins de Qt desplegados. El paquete debe generarse nativamente para cada arquitectura (Apple Silicon o Intel); este checkout se prepara en Apple Silicon.

El ZIP disponible se construyó con el kit Qt 6.12.1 MinGW 64-bit instalado en el equipo de desarrollo. La compatibilidad final debe comprobarse en una máquina Windows x64 limpia.

Qt y los plugins detectados se despliegan con `qt_generate_deploy_app_script()`. En Linux, el lanzador `bin/Control_de_Acceso` añade el directorio `lib/` al loader path y ejecuta el binario real; conserva junto al paquete Qt, SerialPort, PrintSupport y el plugin de plataforma. Las imágenes de la interfaz ya están compiladas en los recursos de la aplicación. SQLite no se distribuye porque no forma parte del target activo.

El paquete no reemplaza el sistema operativo. Aún depende de componentes base del destino (glibc, servidor gráfico y bibliotecas X11/XCB/OpenGL). El `.deb` declara dependencias de ejecución base e instala CUPS para habilitar la impresión; agregar una impresora y su driver sigue siendo una configuración del destino. El `.tar.gz` sirve para probar la carpeta desplegada, pero no instala dependencias del sistema: CUPS debe estar instalado y configurado aparte.

## Linux

### Entorno de compilación

Generar los paquetes en Ubuntu/Kubuntu 26.04 LTS x86_64, igual que el destino previsto, con Qt 6.10 o posterior. El proyecto requiere Qt Core, Gui, Widgets, PrintSupport y SerialPort; en Ubuntu, `qt6-base-dev` aporta los módulos base y `qt6-serialport-dev` aporta SerialPort. CMake usa Ninja y el compilador C++ disponible en el sistema.

Nota del entorno: la VM utilizada para la migración es Kubuntu 26.04 LTS, confirmado por el usuario. VirtualBox conserva para ella la etiqueta de tipo de invitado "Ubuntu 25.04"; ese metadato está desactualizado y no describe la versión instalada.

Instalar las herramientas y módulos de desarrollo (requiere conexión a Internet):

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-serialport-dev
```

`libcups2-dev` es opcional para compilar esta aplicación. Si falta, CMake puede mostrar `Could NOT find Cups`; es una detección de los archivos de desarrollo y no impide compilar ni empaquetar. El paquete `.deb` declara `cups` como dependencia de ejecución. El `.tar.gz` no instala dependencias del sistema.

### Compilar y crear los paquetes

Desde la raíz del repositorio, usar una carpeta de compilación limpia. Eliminar únicamente la carpeta de build anterior; conservar `dist/`, que contiene los paquetes de distribución:

```sh
rm -rf build/linux-release
cmake -S . -B build/linux-release -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/opt/control-de-acceso
cmake --build build/linux-release --parallel
cpack --config build/linux-release/CPackConfig.cmake -B dist/linux -G DEB
cpack --config build/linux-release/CPackConfig.cmake -B dist/linux -G TGZ
```

Los archivos resultantes están en `dist/linux/`:

- `control-de-acceso-1.0.0-Linux-x86_64.deb`: paquete Debian instalable; declara CUPS y las bibliotecas base como dependencias.
- `control-de-acceso-1.0.0-Linux-x86_64.tar.gz`: árbol desplegado de la aplicación y Qt. No instala dependencias del sistema y requiere CUPS ya instalado para imprimir.

El paquete se puede revisar antes de distribuirlo:

```sh
dpkg-deb --info dist/linux/control-de-acceso-1.0.0-Linux-x86_64.deb
dpkg-deb --contents dist/linux/control-de-acceso-1.0.0-Linux-x86_64.deb
tar -tzf dist/linux/control-de-acceso-1.0.0-Linux-x86_64.tar.gz | head
```

Para probar el `.deb` en Ubuntu/Kubuntu, instalarlo en una VM o equipo de prueba sin Qt. APT resolverá la dependencia CUPS:

```sh
sudo apt install ./dist/linux/control-de-acceso-1.0.0-Linux-x86_64.deb
/opt/control-de-acceso/bin/Control_de_Acceso
```

Para probar el `.tar.gz` sin instalarlo, extraerlo y lanzar la app desde el directorio raíz del paquete:

```sh
mkdir -p /tmp/control-de-acceso-prueba
tar -xzf dist/linux/control-de-acceso-1.0.0-Linux-x86_64.tar.gz -C /tmp/control-de-acceso-prueba
/tmp/control-de-acceso-prueba/control-de-acceso-1.0.0-Linux-x86_64/opt/control-de-acceso/bin/Control_de_Acceso
```

En cualquiera de las pruebas, ejecutar desde una sesión gráfica Linux. Revisar que abra la ventana, navegar Inicio/Opciones/Acerca de y cerrar la aplicación. Para validar impresión, configurar una impresora y su driver en CUPS; incluir CUPS en el `.deb` no incorpora una impresora física ni su driver específico.

Antes de entregar, conservar el `.deb`, el `.tar.gz` y la salida de `dpkg-deb --info`. El `.gitignore` permite agregar estos dos tipos de paquete en `dist/linux/`; `dist/linux/_CPack_Packages/` se mantiene ignorado porque es área temporal de CPack. Verificarlo con:

```sh
git check-ignore -v dist/linux/control-de-acceso-1.0.0-Linux-x86_64.deb dist/linux/control-de-acceso-1.0.0-Linux-x86_64.tar.gz
git status --short
```

`git check-ignore` no debe listar los paquetes; `git status` debe mostrarlos como archivos nuevos (`??`) si aún no están versionados. No hace falta agregarlos al índice automáticamente.

El nombre `x86_64` refleja el host de compilación; ARM requiere otra compilación nativa/cross-build probado. No construir en una distribución más nueva que el destino mínimo, porque el paquete podría requerir una glibc posterior.

## Windows

El paquete Windows de este checkout se compila en x64 con Qt 6.12.1 MinGW 64-bit y GCC 15.1, kit instalado en este equipo. El procedimiento manual completo, los comandos PowerShell, la verificación del ZIP y los problemas frecuentes están en [GENERAR_BINARIOS_WINDOWS.md](./GENERAR_BINARIOS_WINDOWS.md). Asegurar que CMake, Ninja, el kit Qt y MinGW estén en `PATH`:

```powershell
cmake -S . -B build/windows-release -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build/windows-release --parallel
cpack --config build/windows-release/CPackConfig.cmake -B dist/windows -G ZIP
```

El paquete generado está en `dist/windows/control-de-acceso-1.0.0-Windows-AMD64.zip`. Incluye el ejecutable, bibliotecas y plugins Qt desplegados con `windeployqt`, además de las DLL del runtime MinGW. Se verificó el contenido y que el ejecutable permanezca activo al arrancar desde el árbol desplegado de CPack. Falta probarlo en un Windows x64 limpio sin Qt. La compilación actual usa MinGW; si se requiere MSVC, hay que generar otro paquete usando el mismo compilador para Qt y la aplicación.

## macOS

El paquete macOS se genera como imagen `.dmg` que contiene `Control de Acceso.app`, con frameworks y plugins Qt desplegados dentro del bundle mediante `qt_generate_deploy_app_script()`. Compilar en un Mac usando el kit Qt macOS de la arquitectura destino; el binario de este entorno Apple Silicon es `arm64`. Los pasos están en [GENERAR_BINARIOS_MACOS.md](./GENERAR_BINARIOS_MACOS.md).

El paquete está listo para pruebas y distribución interna. La distribución pública puede requerir firma Developer ID y notarización; no se configuran sin credenciales de firma. Probar el DMG en un Mac limpio, además de validar puerto serie e impresión física.

## Prueba de aceptación de cada paquete

1. Instalar o extraer en una VM limpia que no tenga Qt ni el SDK.
2. Arrancar la UI, abrir Opciones y confirmar que aparece el puerto sin configurar y los valores por defecto esperados.
3. Confirmar que Inicio, Opciones, Acerca de y Salir funcionan.
4. Conectar un emulador serie y verificar respuesta, fragmentación y timeout.
5. Comprobar impresoras detectadas y una impresión de prueba con el driver del destino.
6. Registrar por separado el resultado de Arduino, impresora física, distribución, arquitectura y versión del sistema.

La compilación Linux se comprobó en Kubuntu 26.04 LTS x86_64 con Qt 6.10.2. El ZIP Windows se genera con Qt 6.12.1 MinGW 64-bit. La validación final requiere arrancar el paquete en Windows sin Qt y hacer las pruebas del flujo con Arduino e impresora físicos.

## Limpieza de componentes legacy

Se retiraron del árbol actual el proyecto qmake/Qt 5, ejecutables y objetos antiguos, el instalador de 2020, el flujo SQLite y almacenamiento local, el generador de código de barras, la pestaña inactiva de registros y recursos sin referencias. El historial Git conserva los archivos anteriores. El firmware de `Control_de_Acceso_MCU` no se modificó.
