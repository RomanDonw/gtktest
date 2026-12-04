cmake_minimum_required(VERSION 3.23)

project(gtktest LANGUAGES C)

# ===========================

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk4)

# ===========================

# tried new organization styling using separate folder. looks better.
add_library(OGL INTERFACE)
target_include_directories(OGL INTERFACE "interface/")
if(WIN32)
    target_compile_definitions(OGL INTERFACE __OGL_USE_WIN32)
    target_link_libraries(OGL INTERFACE opengl32)
else()
    find_package(OpenGL REQUIRED)
    if(OpenGL_EGL_FOUND)
        target_compile_definitions(OGL INTERFACE __OGL_USE_EGL)
        target_link_libraries(OGL INTERFACE OpenGL::EGL)
    elseif(OpenGL_GLX_FOUND)
        target_compile_definitions(OGL INTERFACE __OGL_USE_GLX)
        target_link_libraries(OGL INTERFACE OpenGL::GLX)
    else()
        message(FATAL_ERROR "Unsupported OpenGL platform-dependent implementation.")
    endif()
endif()

# ===========================

add_library(glad OBJECT "external/glad/src/gl.c")
target_include_directories(glad PUBLIC "external/glad/include/")

# ===========================

add_executable(${PROJECT_NAME} "src/main.c")
target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::GTK glad OGL)