# 0. CMake Minimum version
cmake_minimum_required (VERSION 2.8)

project(freesteam)
project(freesteam LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#2. Source code dir
aux_source_directory(. SRC_MAIN)

# source files
add_subdirectory(src)
# Head files dir
include_directories(include)

# 1. find packages
find_package(GSL REQUIRED)
if (GSL_FOUND)
    message(STATUS "GSL found: " ${GSL_INCLUDE_DIR})   
    include_directories(${GSL_INCLUDE_DIR})
else(GSL_FOUND)
    message(FATAL_ERROR "GSL Not Found!")
endif (GSL_FOUND)

# library target
INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/include )
FILE(GLOB SC_FILES "${PROJECT_SOURCE_DIR}/src/*.c" "${PROJECT_SOURCE_DIR}/include/*.h")
add_library (${PROJECT_NAME} ${SC_FILES})
set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".so")

# Default install libfreesteam.so to OpenFOAM user lib path
set(path_install ${PROJECT_SOURCE_DIR}/lib)
if(DEFINED ENV{FOAM_USER_LIBBIN})
    message(STATUS "FOAM_USER_LIBBIN found, set install path to $ENV{FOAM_USER_LIBBIN}") 
    set(path_install $ENV{FOAM_USER_LIBBIN})
endif()
install (TARGETS ${PROJECT_NAME} DESTINATION ${path_install})

