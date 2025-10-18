# CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(GraphProject VERSION 1.0 LANGUAGES CXX)

# Configuration C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options de compilation
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic -O2)
endif()

# Sources communes
set(COMMON_SOURCES
    src/graph.cpp
    src/vertex.cpp
    src/edge.cpp
)

set(COMMON_HEADERS
    src/graph.h
    src/vertex.h
    src/edge.h
    src/commify.h
)

# ===== VERSION CONSOLE =====
add_executable(graph_console
    src/main_console.cpp
    ${COMMON_SOURCES}
    ${COMMON_HEADERS}
)

target_include_directories(graph_console PRIVATE src)

# Liens bibliothèques système
if(UNIX AND NOT APPLE)
    target_link_libraries(graph_console m)
endif()

# ===== VERSION QT =====
# Chercher Qt (optionnel)
find_package(Qt6 QUIET COMPONENTS Core Widgets)

if(Qt6_FOUND)
    message(STATUS "✅ Qt6 trouvé - compilation version graphique")
    
    # Activation des fonctionnalités Qt
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
    
    # Sources Qt
    set(QT_SOURCES
        src/main_qt.cpp
        src/mapviewer.cpp
        src/mainwindow.cpp
        ${COMMON_SOURCES}
        ${COMMON_HEADERS}
    )
    
    # Exécutable Qt
    add_executable(graph_qt ${QT_SOURCES})
    
    # Liaison avec Qt
    target_link_libraries(graph_qt 
        Qt6::Core
        Qt6::Widgets
    )
    
    target_include_directories(graph_qt PRIVATE src)
    
    # Définitions pour Qt
    target_compile_definitions(graph_qt PRIVATE 
        QT_CORE_LIB 
        QT_WIDGETS_LIB
    )
    
else()
    message(WARNING "❌ Qt6 non trouvé - version console uniquement")
endif()

# ===== CONFIGURATION COMMUNE =====
# Créer un dossier de sortie
set_target_properties(graph_console graph_qt PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Message récapitulatif
message(STATUS "")
message(STATUS "=== CONFIGURATION TERMINÉE ===")
message(STATUS "Cibles disponibles :")
message(STATUS "  - graph_console : Version ligne de commande")
if(Qt6_FOUND)
    message(STATUS "  - graph_qt      : Version graphique avec Qt")
else()
    message(STATUS "  - graph_qt      : [NON DISPONIBLE] Qt non trouvé")
endif()
message(STATUS "")
message(STATUS "Compilation :")
message(STATUS "  cmake --build . --target graph_console")
if(Qt6_FOUND)
    message(STATUS "  cmake --build . --target graph_qt")
endif()
message(STATUS "")