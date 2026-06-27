cmake_minimum_required(VERSION 3.10)

project(P2-GPUShaderToy VERSION 1.0 LANGUAGES CXX)

set(RESOURCES_DIR "${CMAKE_SOURCE_DIR}/resources")

# Configuració de C++11
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Add a compiler flag
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -fPIC -Wno-deprecated-declarations")

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

cmake_policy(SET CMP0100 NEW)
set(OpenGL_GL_PREFERENCE GLVND)
# Make this a GUI application on Windows
if(WIN32)
    set(CMAKE_WIN32_EXECUTABLE ON)
endif()

# Afegir fitxers del projecte
# Afegir els fitxers font
file(GLOB SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.hpp"
    "src/Scene/*.cpp"
    "src/Scene/*.hpp"
    "src/Scene/GPUGeometricObjects/*.cpp"
    "src/Scene/GPUGeometricObjects/*.hpp"
    "src/Scene/GPULights/*.cpp"
    "src/Scene/GPULights/*.hpp"
    "src/Scene/GPUMaterial/*.cpp"
    "src/Scene/GPUMaterial/*.hpp"
    "src/Scene/GPUShaders/*.cpp"
    "src/Scene/GPUShaders/*.hpp"
    "src/Utilities/*.cpp"
    "src/Utilities/*.hpp"
    "src/Resources/*.cpp"
    "src/Resources/*.hpp"
    "external/imgui/*.cpp"                           # Fitxers principals de Dear ImGui
    "external/imgui/backends/imgui_impl_glfw.cpp"    # Backend GLFW
    "external/imgui/backends/imgui_impl_opengl3.cpp" # Backend OpenGL
    "external/ImGuiFileDialog/ImGuiFileDialog.cpp"   # File Dialog
    "external/ImGuiFileDialog/stb/*.cpp"             # File Dialog
)

# Find Packages
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(nlohmann_json 3.11.3 REQUIRED)

find_package(PkgConfig REQUIRED)

# find the GLFW package
pkg_search_module(GLFW REQUIRED glfw3)

# Paths per a Homebrew (macOS)
if(APPLE)
    execute_process(COMMAND brew --prefix glew OUTPUT_VARIABLE GLEW_PREFIX OUTPUT_STRIP_TRAILING_WHITESPACE)

    #set(GLEW_INCLUDE_DIR /opt/homebrew/include)
    #set(GLEW_LIBRARY /opt/homebrew/lib/libGLEW.a)
    set(GLEW_LIBRARIES GLEW::GLEW)
    set(GLEW_INCLUDE_DIR ${GLEW_PREFIX}/include)
    #if(EXISTS "${GLEW_PREFIX}/lib/libGLEW.dylib")
    #    set(GLEW_LIBRARIES "${GLEW_PREFIX}/lib/libGLEW.dylib")
    #elseif(EXISTS "${GLEW_PREFIX}/lib/libGLEW.a")
    #    set(GLEW_LIBRARIES "${GLEW_PREFIX}/lib/libGLEW.a")
    #else()
    #    message(FATAL_ERROR "GLEW library not found under ${GLEW_PREFIX}/lib")
    #endif()
endif()


include_directories (
    src
    external 
    external/imgui 
    external/ImGuiFileDialog 
    external/glm 
    external/imgui/backends
    /usr/local/include/
    )



# Create the executable
add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
    ${GLEW_LIBRARIES}
    ${GLFW_LIBRARIES}
    ${OPENGL_LIBRARIES}
    nlohmann_json::nlohmann_json
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
    RESOURCES_DIR="${RESOURCES_DIR}"
)

