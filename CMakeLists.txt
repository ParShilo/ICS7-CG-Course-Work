cmake_minimum_required(VERSION 3.16)
project(MoleculeVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Threads REQUIRED)

include_directories(code)

add_executable(MoleculeVisualizer
    code/main.cpp
    code/math/Color.hpp
    code/math/Vec3.hpp
    code/math/Mat4.hpp
    code/domain/ChemicalElement.hpp
    code/domain/Molecule.hpp
    code/domain/MoleculeFactory.hpp
    code/geometry/Mesh.hpp
    code/geometry/IPrimitiveTesselator.hpp
    code/geometry/SceneObject.hpp
    code/geometry/SceneBuilder.hpp
    code/renderer/Camera.hpp
    code/renderer/FrameBuffer.hpp
    code/renderer/IShader.hpp
    code/renderer/ThreadPool.hpp
    code/renderer/SoftwareRenderer.hpp
    code/ui/RenderWidget.hpp
    code/ui/MainWindow.hpp
)

target_link_libraries(MoleculeVisualizer PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Threads::Threads
)

add_executable(Benchmark
    code/benchmark.cpp
)

target_link_libraries(Benchmark PRIVATE
    Threads::Threads
)