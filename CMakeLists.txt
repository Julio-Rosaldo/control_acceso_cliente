cmake_minimum_required(VERSION 3.21)

project(Control_de_Acceso VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.10 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    PrintSupport
    SerialPort
)

qt_add_executable(Control_de_Acceso
    Componentes/basedatos.cpp
    Componentes/basedatos.h
    Componentes/codigobarras.cpp
    Componentes/codigobarras.h
    Componentes/conexionserie.cpp
    Componentes/conexionserie.h
    Componentes/configuracion.cpp
    Componentes/configuracion.h
    Componentes/ticket.cpp
    Componentes/ticket.h
    MenuPrincipal/formaacerca.cpp
    MenuPrincipal/formaacerca.h
    MenuPrincipal/formaacerca.ui
    MenuPrincipal/formaopciones.cpp
    MenuPrincipal/formaopciones.h
    MenuPrincipal/formaopciones.ui
    formaprincipal.cpp
    formaprincipal.h
    formaprincipal.ui
    main.cpp
    Recursos.qrc
)

target_include_directories(Control_de_Acceso PRIVATE
    .
)

target_link_libraries(Control_de_Acceso PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::PrintSupport
    Qt6::SerialPort
)

