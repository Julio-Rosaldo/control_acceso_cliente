# Preparar paquetes de distribución

## Alcance actual

CMake produce paquetes Release para una sola arquitectura por compilación:

- Linux: Ubuntu 26.04.1 LTS x86_64 con KDE Plasma 6.6.7, el mismo entorno de este host; `.deb` y `.tar.gz` autocontenido para pruebas.
- Windows: Windows 10/11 x64 con Qt 6.12.1 MinGW 64-bit y GCC 15.1; `.zip` con `windeployqt`, plugins de Qt y runtime MinGW junto al ejecutable.

El ZIP disponible se construyó con el kit Qt 6.12.1 MinGW 64-bit instalado en el equipo de desarrollo. La compatibilidad final debe comprobarse en una máquina Windows x64 limpia.

Qt y los plugins detectados se despliegan con `qt_generate_deploy_app_script()`. En Linux, el lanzador `bin/Control_de_Acceso` añade el directorio `lib/` al loader path y ejecuta el binario real; conserva junto al paquete Qt, SerialPort, PrintSupport y el plugin de plataforma. Las imágenes de la interfaz ya están compiladas en los recursos de la aplicación. SQLite no se distribuye porque no forma parte del target activo.

El paquete no reemplaza el sistema operativo. Aún depende de componentes base del destino (glibc, servidor gráfico, bibliotecas X11/XCB/OpenGL y, para imprimir, el servicio y driver configurados). El `.deb` declara dependencias de ejecución base. El `.tar.gz` sirve para probar la carpeta desplegada, pero no instala dependencias del sistema.

## Linux

Construir en Ubuntu 26.04.1 LTS x86_64 con KDE Plasma, Qt 6.10.2, CMake, Ninja y los paquetes de desarrollo Qt Core, Gui, Widgets, PrintSupport y SerialPort. Este es el mismo sistema objetivo que el host de desarrollo:

Nota del entorno: la VM utilizada para la migración es Kubuntu 26.04 LTS, confirmado por el usuario. VirtualBox conserva para ella la etiqueta de tipo de invitado "Ubuntu 25.04"; ese metadato está desactualizado y no describe la versión instalada.

```sh
cmake -S . -B build/linux-release -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/opt/control-de-acceso
cmake --build build/linux-release --parallel
cpack --config build/linux-release/CPackConfig.cmake -B build/linux-release -G DEB
cpack --config build/linux-release/CPackConfig.cmake -B build/linux-release -G TGZ
```

Los paquetes se crean en `build/linux-release/`. Instalar el `.deb` en una VM o equipo de prueba sin Qt:

```sh
sudo apt install ./control-de-acceso-1.0.0-Linux-x86_64.deb
/opt/control-de-acceso/bin/Control_de_Acceso
```

Los paquetes generados en la VM Linux no están incluidos en el checkout que llegó a Windows. Regenerar `.deb` y `.tar.gz` con estos comandos antes de la entrega final y conservar junto a ellos la salida de `dpkg-deb --info` y una prueba de instalación en un entorno limpio.

Para probar solo el `.tar.gz`, extraerlo y ejecutar `opt/control-de-acceso/bin/Control_de_Acceso` dentro de la carpeta extraída. Para actualizarlo, reemplazar la carpeta completa por la del nuevo paquete.

El nombre `x86_64` refleja el host de compilación; ARM requiere otra compilación nativa/cross-build probado. No construir en una distribución más nueva que el destino mínimo, porque el paquete podría requerir una glibc posterior.

## Windows

El paquete Windows de este checkout se compila en x64 con Qt 6.12.1 MinGW 64-bit y GCC 15.1, kit instalado en este equipo. Asegurar que CMake, Ninja, el kit Qt y MinGW estén en `PATH`:

```powershell
cmake -S . -B build/windows-release -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build/windows-release --parallel
cpack --config build/windows-release/CPackConfig.cmake -B dist/windows -G ZIP
```

El paquete generado está en `dist/windows/control-de-acceso-1.0.0-Windows-AMD64.zip`. Incluye el ejecutable, bibliotecas y plugins Qt desplegados con `windeployqt`, además de las DLL del runtime MinGW. Se verificó el contenido y que el ejecutable permanezca activo al arrancar desde el árbol desplegado de CPack. Falta probarlo en un Windows x64 limpio sin Qt. La compilación actual usa MinGW; si se requiere MSVC, hay que generar otro paquete usando el mismo compilador para Qt y la aplicación.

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
