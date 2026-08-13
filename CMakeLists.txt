cmake_minimum_required(VERSION 3.16)
project(Game)

# set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(glfw)
add_subdirectory(cglm)

add_library(glad STATIC glad/src/glad.c)
target_include_directories(glad PUBLIC glad/include)

add_library(cgltf INTERFACE)
target_include_directories(cgltf INTERFACE ${CMAKE_SOURCE_DIR}/cgltf)
# target_compile_definitions(cgltf INTERFACE CGLTF_IMPLEMENTATION)

add_library(astbimage INTERFACE)
target_include_directories(cgltf INTERFACE ${CMAKE_SOURCE_DIR}/astbimage)
# target_compile_definitions(cgltf INTERFACE STB_IMAGE_IMPLEMENTATION)

file(GLOB_RECURSE SOURCES "src/*.c")

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE glfw glad opengl32 cglm cgltf)
target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_options(${PROJECT_NAME} PRIVATE
    -g          # включить отладочную информацию
    -gdwarf-4   # формат DWARF 4, совместимый с GDB
    -O0         # отключить оптимизации — иначе брейкпоинты "прыгают"
)