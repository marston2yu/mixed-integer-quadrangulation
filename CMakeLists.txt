cmake_minimum_required(VERSION 3.22)
project(Mixed_integer_quadrangulation)

set(CMAKE_CXX_STANDARD 17)
add_compile_definitions(DATA_PATH="${PROJECT_SOURCE_DIR}/data")
add_compile_definitions(OUTPUT_DIR="${PROJECT_SOURCE_DIR}/output")
list(PREPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
add_link_options(-fuse-ld=mold) # requires clang or gcc-12.10

# Libigl
set(COMISO_ENABLE_DEBUG_OUTPUT TRUE CACHE BOOL "Enable CoMISo Debug Output")

option(LIBIGL_USE_STATIC_LIBRARY "Build static library." ON)
option(LIBIGL_GLFW "Build target igl::glfw" ON)
option(LIBIGL_COPYLEFT_COMISO "Build target igl::comiso" ON)
option(LIBIGL_OPENGL "Use OpenGL" ON)
option(LIBIGL_IMGUI "Build igl::imgui" ON)
option(LIBIGL_COPYLEFT_TETGEN "Build target igl_copyleft::tetgen" ON)
option(LIBIGL_RESTRICTED_TRIANGLE "Build target igl_restricted::triangle" ON)
option(LIBIGL_IMGUI "Build igl::imgui" ON)
option(LIBIGL_PNG "Build target igl::png" ON)
option(LIBIGL_COPYLEFT_CGAL "Build target igl_copyleft::cgal" OFF)
include(libigl)

find_package(mINI REQUIRED)
find_package(CLI11 REQUIRED)
find_package(Directional REQUIRED)

file(GLOB_RECURSE SOURCES "src/*")

add_executable(vis demo/visualize_face_constraints.cpp ${SOURCES})
target_link_libraries(vis CLI11 igl::core igl::glfw igl::imgui mINI)

add_executable(miq demo/feat_miq.cpp ${SOURCES})
target_link_libraries(miq CLI11 igl::core igl::glfw igl::imgui igl_copyleft::comiso mINI Directional)


