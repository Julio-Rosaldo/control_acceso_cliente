cmake_minimum_required(VERSION 3.21)

project(Control_de_Acceso VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include(GNUInstallDirs)

# El Qt empaquetado por esta distribución contiene plugins sin RPATH ELF;
# los binarios de runtime se instalan en el mismo prefijo de despliegue.
if(UNIX AND NOT APPLE)
    set(QT_DEPLOY_FORCE_ADJUST_RPATHS OFF)
    set(CMAKE_INSTALL_RPATH "$ORIGIN/../lib")
endif()

find_package(Qt6 6.10 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    PrintSupport
    SerialPort
)

qt_add_executable(Control_de_Acceso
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

if(WIN32)
    enable_language(RC)
    set(CONTROL_DE_ACCESO_ICON "${PROJECT_SOURCE_DIR}/Recursos/access_control.ico")
    configure_file(
        windows/control_de_acceso.rc.in
        "${CMAKE_CURRENT_BINARY_DIR}/control_de_acceso.rc"
        @ONLY
    )
    target_sources(Control_de_Acceso PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/control_de_acceso.rc")
endif()

if(APPLE)
    set_target_properties(Control_de_Acceso PROPERTIES
        OUTPUT_NAME "Control de Acceso"
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Control de Acceso"
        MACOSX_BUNDLE_GUI_IDENTIFIER "mx.com.chapur.control-de-acceso"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    )
endif()

target_include_directories(Control_de_Acceso PRIVATE
    .
)

target_link_libraries(Control_de_Acceso PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::PrintSupport
    Qt6::SerialPort
)

if(UNIX AND NOT APPLE)
    # El lanzador añade lib/ al loader path para usar el runtime empaquetado.
    set_target_properties(Control_de_Acceso PROPERTIES OUTPUT_NAME "Control_de_Acceso-real")
endif()

# Instala el ejecutable y despliega las bibliotecas y plugins de Qt junto a él.
# La API de Qt requiere compilar e instalar en el mismo sistema destino.
install(TARGETS Control_de_Acceso
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(UNIX AND NOT APPLE)
    install(PROGRAMS scripts/control-de-acceso.sh
        DESTINATION ${CMAKE_INSTALL_BINDIR}
        RENAME Control_de_Acceso
    )
endif()

if(WIN32)
    qt_generate_deploy_app_script(
        TARGET Control_de_Acceso
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
        NO_TRANSLATIONS
    )
elseif(APPLE)
    qt_generate_deploy_app_script(
        TARGET Control_de_Acceso
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
        NO_TRANSLATIONS
    )
elseif(UNIX AND NOT APPLE)
    qt_generate_deploy_app_script(
        TARGET Control_de_Acceso
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
        # Limita plugins Linux a los que corresponden con la aplicacion.
        INCLUDE_PLUGIN_TYPES platforms printsupport
        INCLUDE_PLUGINS qwayland
        EXCLUDE_PLUGIN_TYPES egldeviceintegrations generic
        EXCLUDE_PLUGINS qeglfs-emu-integration
        NO_TRANSLATIONS
    )
endif()
install(SCRIPT ${deploy_script})

if(WIN32)
    # Qt despliega sus DLL; incluir tambien el runtime del compilador MinGW.
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    install(FILES
        "${MINGW_BIN_DIR}/libstdc++-6.dll"
        "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll"
        "${MINGW_BIN_DIR}/libwinpthread-1.dll"
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
endif()

set(CPACK_PACKAGE_NAME "control-de-acceso")
set(CPACK_PACKAGE_VENDOR "Control de Acceso")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Control de acceso con Arduino y lector RFID")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_INSTALL_DIRECTORY "Control de Acceso")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")

if(WIN32)
    # ZIP autocontenido, listo para extraer o para envolver luego en un instalador.
    set(CPACK_GENERATOR ZIP)
elseif(UNIX AND NOT APPLE)
    # DEB para Ubuntu/Kubuntu y TGZ genérico con el mismo árbol autocontenido.
    set(CPACK_GENERATOR "DEB;TGZ")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/opt/control-de-acceso")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Control de Acceso")
    # Qt imprime en Linux mediante CUPS; instalar el servicio en destinos limpios.
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6, libstdc++6, libgcc-s1, libgl1, libx11-6, libxcb1, libxkbcommon0, cups")
    set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
elseif(APPLE)
    set(CPACK_GENERATOR DragNDrop)
    set(CPACK_DMG_VOLUME_NAME "Control de Acceso ${PROJECT_VERSION}")
    set(CPACK_DMG_FORMAT UDZO)
endif()

include(CPack)
