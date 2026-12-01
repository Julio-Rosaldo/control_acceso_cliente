# Generar manualmente los binarios de Windows

Esta guía describe cómo compilar y empaquetar Control de Acceso para Windows x64 desde un checkout del repositorio. El resultado es un ZIP autocontenido para extraer y ejecutar; no es un instalador MSI.

## Kit utilizado por el proyecto

La configuración que se ha usado para generar el paquete es:

- Windows x64.
- Qt 6.12.1 para MinGW 64-bit, instalado en `C:\Qt\6.12.1\mingw_64`.
- MinGW GCC 15.1, instalado en `C:\Qt\Tools\mingw1510_64`.
- CMake, en `C:\Qt\Tools\CMake_64`.
- Ninja, en `C:\Qt\Tools\Ninja`.

El proyecto requiere Qt 6.10 o posterior y los módulos Core, Gui, Widgets, PrintSupport y SerialPort. Al instalar Qt, selecciona el kit MinGW de 64 bits y esos módulos. La versión del compilador debe ser compatible con el kit de Qt: no mezcles Qt compilado para MinGW con un compilador MSVC, ni combines arquitecturas de 32 y 64 bits. Si las rutas de tu instalación son distintas, adapta los comandos de esta guía.

## 1. Abrir PowerShell en la raíz del proyecto

La raíz es la carpeta que contiene `CMakeLists.txt`. Por ejemplo:

```powershell
Set-Location C:\Users\Julio\Documents\control_acceso_cliente
```

Confirma que estás en la raíz:

```powershell
Test-Path .\CMakeLists.txt
```

El resultado debe ser `True`.

## 2. Preparar y comprobar el entorno

Anteponer al `PATH` las herramientas del kit MinGW, Qt, CMake y Ninja. Esto afecta solamente a la ventana actual de PowerShell:

```powershell
$env:PATH = "C:\Qt\Tools\mingw1510_64\bin;C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;$env:PATH"
```

Comprueba que PowerShell encuentra las herramientas esperadas:

```powershell
Get-Command cmake, ninja, g++, windeployqt
cmake --version
ninja --version
g++ --version
windeployqt --version
```

`g++` debe ser MinGW de 64 bits y corresponder al kit instalado. Si `windeployqt` no se encuentra, confirma que la carpeta `bin` de Qt esté en el `PATH`. No continúes si CMake selecciona otro compilador o una instalación distinta de Qt.

## 3. Configurar una compilación Release limpia

Se usa una carpeta de compilación dedicada para Windows. Si ya existe y se sospecha que conserva una configuración anterior, elimínala antes de configurar; esto no toca `dist/` ni el código fuente:

```powershell
Remove-Item -Recurse -Force .\build\windows-release-manual -ErrorAction SilentlyContinue
cmake -S . -B build/windows-release-manual -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
```

La configuración debe terminar correctamente y detectar los cinco módulos Qt requeridos. Si informa que falta `Qt6SerialPort`, instala el módulo SerialPort para el mismo kit MinGW y vuelve a configurar. `CMAKE_PREFIX_PATH` debe apuntar a la carpeta del kit Qt, no a su subcarpeta `bin`.

## 4. Compilar

```powershell
cmake --build build/windows-release-manual --parallel
```

El ejecutable intermedio se genera en `build/windows-release-manual/Control_de_Acceso.exe`. CPack instalará el ejecutable en el árbol empaquetado y ejecutará el despliegue de Qt; no copies el EXE por separado para distribuirlo.

## 5. Generar el ZIP distribuible

```powershell
New-Item -ItemType Directory -Force .\dist\windows | Out-Null
cpack --config build/windows-release-manual/CPackConfig.cmake -B dist/windows -G ZIP
```

El archivo esperado para la versión actual es:

```text
dist/windows/control-de-acceso-1.0.0-Windows-AMD64.zip
```

El número de versión se obtiene de `project(... VERSION ...)` en `CMakeLists.txt`. Si se actualiza esa versión o cambia la arquitectura del entorno de compilación, también cambiará el nombre del paquete.

El ZIP incluye el ejecutable, las DLL de Qt necesarias, los plugins de plataforma e impresión y las DLL del runtime MinGW. La configuración CMake del proyecto invoca el despliegue de Qt al instalar para CPack e incorpora explícitamente `libstdc++-6.dll`, `libgcc_s_seh-1.dll` y `libwinpthread-1.dll`. Los recursos gráficos se compilan dentro de la aplicación.

## 6. Revisar el paquete

Confirma que se generó un solo ZIP y calcula su hash SHA-256 para poder identificar exactamente el archivo entregado:

```powershell
$package = Get-ChildItem .\dist\windows\control-de-acceso-*.zip |
  Sort-Object LastWriteTime -Descending |
  Select-Object -First 1
$package | Format-List FullName, Length, LastWriteTime
Get-FileHash -LiteralPath $package.FullName -Algorithm SHA256
tar -tf $package.FullName | Select-Object -First 60
```

La lista debe incluir una carpeta raíz del paquete, `bin/Control_de_Acceso.exe`, DLL en `bin/` y plugins como `plugins/platforms/qwindows.dll`. Si falta el ejecutable o el plugin `qwindows.dll`, no entregues ese ZIP.

## 7. Probar en una extracción limpia

Extrae el ZIP a una carpeta temporal y arranca la aplicación desde allí:

```powershell
$testDir = Join-Path $env:TEMP "Control-de-Acceso-Windows"
New-Item -ItemType Directory -Force $testDir | Out-Null
Expand-Archive -LiteralPath $package.FullName -DestinationPath $testDir -Force
$exe = Get-ChildItem $testDir -Recurse -Filter Control_de_Acceso.exe |
  Select-Object -First 1
if (-not $exe) { throw "No se encontro Control_de_Acceso.exe en el paquete" }
Start-Process -FilePath $exe.FullName -WorkingDirectory $exe.DirectoryName
```

Comprueba que abre la ventana, que Inicio, Opciones y Acerca de se muestran correctamente y que la aplicación puede cerrarse. Esta prueba local no sustituye la validación en una instalación limpia de Windows sin Qt. La comunicación serie, el Arduino y la impresión térmica requieren conectar el hardware correspondiente.

## Problemas frecuentes

- **CMake detecta otro Qt o compilador:** cierra procesos de compilación anteriores, revisa el orden de `PATH`, elimina `build/windows-release-manual` y repite la configuración. Comprueba la ruta reportada para el compilador en la salida de CMake.
- **No encuentra `Qt6SerialPort` u otro módulo:** instala ese módulo en el kit Qt MinGW 64-bit usado y confirma que `CMAKE_PREFIX_PATH` apunta a dicho kit.
- **Error al iniciar `cc1plus.exe` o faltan DLL de MinGW durante la compilación:** antepone `C:\Qt\Tools\mingw1510_64\bin` al `PATH` de esa sesión.
- **La app compila pero falla al abrir desde el ZIP:** ejecuta desde la carpeta extraída manteniendo toda la estructura del ZIP. No distribuyas solo el EXE ni elimines las carpetas `bin` o `plugins`.
- **No se genera un ZIP:** revisa que la compilación terminó sin errores y que `build/windows-release-manual/CPackConfig.cmake` existe; luego ejecuta CPack con esa ruta.
- **Advertencias sobre componentes gráficos opcionales:** algunos avisos sobre Vulkan o `dxcompiler.dll` pueden corresponder a características opcionales. La aceptación depende de que el despliegue termine y la UI abra en el equipo de destino.

## Añadir el paquete al repositorio (opcional)

El `.gitignore` permite versionar los ZIP de `dist/windows/` y mantiene ignorado el directorio temporal de CPack. Comprueba si Git ignora el paquete y revisa el estado:

```powershell
git check-ignore -v $package.FullName
git status --short
```

Si `git check-ignore` no muestra el paquete y el estado lo lista como archivo nuevo, se puede añadir explícitamente:

```powershell
git add -- dist/windows/control-de-acceso-1.0.0-Windows-AMD64.zip
```

Actualiza el nombre del comando si CMake produjo otro nombre de paquete. Generar el ZIP no lo añade automáticamente al índice de Git.
