cmake_minimum_required(VERSION 3.16)

project(canvas-with-figures
    VERSION 0.1
    LANGUAGES CXX
)

# CMake settings
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Qt dependencies
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Header files
set(HEADERS
    include/MainWindow.h

    include/figures/Figure.h
    include/figures/Point.h

    include/figures/Ellipse.h
    include/figures/Rectangle.h
    include/figures/Line.h
    include/figures/Square.h
    include/figures/Circle.h
    include/figures/Ring.h
    include/figures/House.h
    include/figures/Trapezoid.h
    include/figures/Rhomb.h
    include/figures/Quadrilateral.h

    include/DynamicArray.h
    include/DynamicList.h
)

# Source files
set(SOURCES
    src/main.cpp
    src/MainWindow.cpp

    src/figures/Figure.cpp
    src/figures/Ellipse.cpp
    src/figures/Rectangle.cpp
    src/figures/Line.cpp
    src/figures/Square.cpp
    src/figures/Circle.cpp
    src/figures/Ring.cpp
    src/figures/House.cpp
    src/figures/Trapezoid.cpp
    src/figures/Rhomb.cpp
    src/figures/Quadrilateral.cpp

    src/DynamicArray.cpp
    src/DynamicList.cpp
)

# UI files
set(UI_FILES
    src/MainWindow.ui
)

# Qt resource files
set(RESOURCES
    resources/resources_file.qrc
)

# Executable
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(canvas-with-figures
        MANUAL_FINALIZATION
        ${SOURCES}
        ${HEADERS}
        ${UI_FILES}
        ${RESOURCES}
    )
else()
    add_executable(canvas-with-figures
        ${SOURCES}
        ${HEADERS}
        ${UI_FILES}
        ${RESOURCES}
    )
endif()

# Link Qt libraries
target_link_libraries(canvas-with-figures
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
)

# Include directories
target_include_directories(canvas-with-figures
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Target properties
set_target_properties(canvas-with-figures PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)

# Installation
include(GNUInstallDirs)

install(TARGETS canvas-with-figures
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Qt 6 finalization
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(canvas-with-figures)
endif()
