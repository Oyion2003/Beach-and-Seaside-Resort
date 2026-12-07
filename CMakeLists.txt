cmake_minimum_required(VERSION 3.10)
project(BeachResort CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(BeachResort ${SOURCES})

# compatibility/ makes <GLUT/glut.h>, <GL/glut.h> and <GL/freeglut.h> all work (see README)
target_include_directories(BeachResort PRIVATE include compatibility)

if(WIN32)
    # MinGW-w64 + freeglut (e.g. MSYS2: pacman -S mingw-w64-x86_64-freeglut)
    target_link_libraries(BeachResort freeglut opengl32 glu32)
else()
    if(APPLE)
        set(CMAKE_FIND_FRAMEWORK LAST)                 # prefer Homebrew FreeGLUT over Apple's old GLUT
        target_compile_definitions(BeachResort PRIVATE GL_SILENCE_DEPRECATION)
    endif()
    find_package(OpenGL REQUIRED)
    find_package(GLUT REQUIRED)
    target_include_directories(BeachResort PRIVATE ${GLUT_INCLUDE_DIR})
    target_link_libraries(BeachResort ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES} ${OPENGL_glu_LIBRARY})
endif()
