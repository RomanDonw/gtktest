cmake_minimum_required(VERSION 3.23)

project(gtktest LANGUAGES C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk4)

add_library(glad OBJECT "external/glad/src/gl.c")
target_include_directories(glad PUBLIC "external/glad/include/")

add_executable(${PROJECT_NAME} "src/main.c")
target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::GTK glad EGL)
