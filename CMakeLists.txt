cmake_minimum_required(VERSION 3.16)
project(WORK VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Qt::Sql 是可选的（需要 Qt Maintenance Tool 安装 Qt SQL 模块）
find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Sql)
if(Qt${QT_VERSION_MAJOR}Sql_FOUND)
    message(STATUS "Qt::Sql found - database support enabled")
    set(HAS_QT_SQL TRUE)
else()
    message(WARNING "Qt::Sql not found - database support disabled. Install via Qt Maintenance Tool: Qt -> Qt 6.8.3 -> Additional Libraries -> Qt SQL")
    set(HAS_QT_SQL FALSE)
endif()

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    annotatewidget.cpp annotatewidget.h annotatewidget.ui
    trainwidget.cpp trainwidget.h trainwidget.ui
    detectwidget.cpp detectwidget.h detectwidget.ui
    database/databasemanager.cpp database/databasemanager.h
    core/annotationmanager.cpp core/annotationmanager.h
    core/trainmanager.cpp core/trainmanager.h
    core/inferencemanager.cpp core/inferencemanager.h
    widgets/imageviewer.cpp widgets/imageviewer.h
    widgets/annotationrectitem.cpp widgets/annotationrectitem.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(WORK
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(WORK ${PROJECT_SOURCES})
endif()

target_include_directories(WORK PRIVATE ${CMAKE_SOURCE_DIR})

if(HAS_QT_SQL)
    target_link_libraries(WORK PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Sql
    )
    target_compile_definitions(WORK PRIVATE HAS_QT_SQL=1)
else()
    target_link_libraries(WORK PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
endif()

set_target_properties(WORK PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS WORK
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(WORK)
endif()
