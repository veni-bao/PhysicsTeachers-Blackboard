cmake_minimum_required(VERSION 3.16)
project(PhysicsBlackboard VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(PROJECT_SOURCES
    main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/canvaswidget.cpp
    src/canvaswidget.h
    src/drawingengine.cpp
    src/drawingengine.h
    src/layermanager.cpp
    src/layermanager.h
    src/selectionmanager.cpp
    src/selectionmanager.h
    src/shapes.cpp
    src/shapes.h
    src/canvasmanager.cpp
    src/canvasmanager.h
    src/transformselectionmanager.cpp
    src/transformselectionmanager.h
    src/undomanager.cpp
    src/undomanager.h
)

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)



# Set Windows subsystem to GUI for Windows builds
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()