# Preparar paquetes de distribución

## Alcance actual

CMake produce paquetes Release para una sola arquitectura por compilación:

- Linux: Ubuntu 26.04.1 LTS x86_64 con KDE Plasma 6.6.7, el mismo entorno de este host; `.deb` y `.tar.gz` autocontenido para pruebas.
- Windows: Windows 11 x64 con Qt 6.10.2 MSVC 2022 x64; `.zip` con `windeployqt` y el runtime de Qt junto al ejecutable.

Qt 6.10 lista Windows 11 x86_64 con MSVC 2022 como configuración soportada. La versión y la arquitectura quedan alineadas con el kit definido aquí; [matriz oficial de plataformas soportadas por Qt 6.10](https://doc.qt.io/qt-6.10/supported-platforms.html).

Qt y los plugins detectados se despliegan con `qt_generate_deploy_app_script()`. En Linux, el lanzador `bin/Control_de_Acceso` añade el directorio `lib/` al loader path y ejecuta el binario real; conserva junto al paquete Qt, SerialPort, PrintSupport y el plugin de plataforma. Las imágenes de la interfaz ya están compiladas en los recursos de la aplicación. SQLite no se distribuye porque no forma parte del target activo.

El paquete no reemplaza el sistema operativo. Aún depende de componentes base del destino (glibc, servidor gráfico, bibliotecas X11/XCB/OpenGL y, para imprimir, el servicio y driver configurados). El `.deb` declara dependencias de ejecución base. El `.tar.gz` sirve para probar la carpeta desplegada, pero no instala dependencias del sistema.

## Linux

Construir en Ubuntu 26.04.1 LTS x86_64 con KDE Plasma, Qt 6.10.2, CMake, Ninja y los paquetes de desarrollo Qt Core, Gui, Widgets, PrintSupport y SerialPort. Este es el mismo sistema objetivo que el host de desarrollo:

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

Para probar solo el `.tar.gz`, extraerlo y ejecutar `opt/control-de-acceso/bin/Control_de_Acceso` dentro de la carpeta extraída. Para actualizarlo, reemplazar la carpeta completa por la del nuevo paquete.

El nombre `x86_64` refleja el host de compilación; ARM requiere otra compilación nativa/cross-build probado. No construir en una distribución más nueva que el destino mínimo, porque el paquete podría requerir una glibc posterior.

## Windows

Construir en un host Windows 11 x64 con Qt 6.10.2 para MSVC 2022 x64 y Visual Studio 2022 Build Tools. Abrir **Developer PowerShell for VS 2022** para que estén configurados el compilador y el Windows SDK; confirmar que CMake y Ninja estén disponibles:

```powershell
cmake -S . -B build/windows-release -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.10.2/msvc2022_64"
cmake --build build/windows-release --parallel
cpack --config build/windows-release/CPackConfig.cmake -B build/windows-release -G ZIP
```

El `.zip` contiene el `.exe`, bibliotecas y plugins de Qt. Para MSVC, instala el redistribuible oficial de Microsoft en los equipos destino; no copies DLL de runtime de Visual Studio desde el equipo de desarrollo. Más adelante puede envolverse el mismo árbol en un instalador Inno Setup o MSI, sin cambiar la compilación.

## Prueba de aceptación de cada paquete

1. Instalar/extractar en una VM limpia que no tenga Qt ni el SDK.
2. Arrancar la UI, abrir Opciones y confirmar que aparece el puerto sin configurar y los valores por defecto esperados.
3. Confirmar que Inicio, Opciones, Acerca de y Salir funcionan.
4. Conectar un emulador serie y verificar respuesta, fragmentación y timeout.
5. Comprobar impresoras detectadas y una impresión de prueba con el driver del destino.
6. Registrar por separado el resultado de Arduino, impresora física, distribución, arquitectura y versión del sistema.

La compilación y creación de paquetes Linux se comprobaron en Ubuntu 26.04.1 x86_64 con Qt 6.10.2. El `.zip` Windows requiere ejecutar el flujo en Windows 11. Todavía no se ha podido validar ningún paquete en un destino limpio sin Qt ni hardware de impresión.
