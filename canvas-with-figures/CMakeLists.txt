cmake_minimum_required(VERSION 3.16)

project(canvas-with-figures
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_HEADERS
    include/MainWindow.h
    include/StyleLoader.h
    include/FigureContainer.h
    include/DynamicArray.h
    include/DynamicList.h

    include/figures/FigureStyle.h
    include/figures/Point.h
    include/figures/Figure.h
    include/figures/PolygonFigure.h
    include/figures/FigureFactory.h
    include/figures/Circle.h
    include/figures/Ellipse.h
    include/figures/Quadrilateral.h
    include/figures/Rectangle.h
    include/figures/Square.h
    include/figures/Line.h
    include/figures/Ring.h
    include/figures/House.h
    include/figures/Trapezoid.h
    include/figures/Rhomb.h
)

set(PROJECT_SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/StyleLoader.cpp
    src/DynamicArray.cpp
    src/DynamicList.cpp

    src/figures/Figure.cpp
    src/figures/PolygonFigure.cpp
    src/figures/FigureFactory.cpp
    src/figures/Circle.cpp
    src/figures/Ellipse.cpp
    src/figures/Quadrilateral.cpp
    src/figures/Rectangle.cpp
    src/figures/Square.cpp
    src/figures/Line.cpp
    src/figures/Ring.cpp
    src/figures/House.cpp
    src/figures/Trapezoid.cpp
    src/figures/Rhomb.cpp
)

set(PROJECT_UI
    src/MainWindow.ui
)

set(PROJECT_RESOURCES
    resources/resources_file.qrc
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(canvas-with-figures
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
        ${PROJECT_UI}
        ${PROJECT_RESOURCES}
    )
else()
    add_executable(canvas-with-figures
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
        ${PROJECT_UI}
        ${PROJECT_RESOURCES}
    )
endif()

target_link_libraries(canvas-with-figures
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
)

target_include_directories(canvas-with-figures
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_target_properties(canvas-with-figures PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)

include(GNUInstallDirs)

install(TARGETS canvas-with-figures
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(canvas-with-figures)
endif()
