# 0. CMake Minimum version
cmake_minimum_required(VERSION 2.8...3.12 FATAL_ERROR)


project(freesteam)
if(${CMAKE_VERSION} VERSION_LESS "3.3") 
else()
    set(CMAKE_CXX_STANDARD 11)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()


#2. Source code dir
# aux_source_directory(. SRC_MAIN)

# # source files
# add_subdirectory(src)
# # Head files dir
# include_directories(include)

INCLUDE_DIRECTORIES( ${PROJECT_SOURCE_DIR}/include )
FILE(GLOB SC_FILES "${PROJECT_SOURCE_DIR}/src/*.c" "${PROJECT_SOURCE_DIR}/include/*.h")

# 1. GSL package
# 1.1 check GSL_ROOT_DIR environment
if( EXISTS "$ENV{GSL_ROOT_DIR}" )
    file( TO_CMAKE_PATH "$ENV{GSL_ROOT_DIR}" GSL_ROOT_DIR )
    set( GSL_ROOT_DIR "${GSL_ROOT_DIR}" CACHE PATH "Prefix for GSL installation." )
else()
    message(STATUS "GSL_ROOT_DIR is not in envrionment variable, try to find locally")
    if( EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gsl-2.6/gsl" )
        set( GSL_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/gsl-2.6/gsl" CACHE PATH "Prefix for GSL installation." )
        message(STATUS "GSL_ROOT_DIR found: " ${GSL_ROOT_DIR})
    else()
        message(FATAL_ERROR "GSL_ROOT_DIR is not defined! please use the following command\n export GSL_ROOT_DIR=root_dir_gsl")
    endif()
endif()
# find package
if(${CMAKE_VERSION} VERSION_LESS "3.3") 
    message(STATUS "Your cmake version less than 3.3, can not automatically find GSL package ")
else()
    find_package(GSL)
endif()

# 1.2 find GSL package according to GSL_ROOT_DIR
if (GSL_FOUND)
    message(STATUS "GSL include path found: " ${GSL_INCLUDE_DIR} )   
    message(STATUS "GSL libraries found: " ${GSL_LIBRARIES} )   
else(GSL_FOUND)
    set(GSL_INCLUDE_DIR "${GSL_ROOT_DIR}/include" CACHE FILEPATH "include path of GSL")
    set(GSL_LIBRARY_DIR "${GSL_ROOT_DIR}/lib" CACHE FILEPATH "lib path of GSL")
    set(GSL_LIBRARY gsl)
    set(GSL_CBLAS_LIBRARY gslcblas)
    # check include path
    if(EXISTS ${GSL_INCLUDE_DIR})
    else()
        message(FATAL_ERROR "GSL include path Not Found by cmake ! try to set it manyally:\n cmake -DGSL_INCLUDE_DIR=include_path_of_GSL .. ")
    endif()
    # check libgsl.a
    if(EXISTS ${GSL_LIBRARY_DIR}/lib${GSL_LIBRARY}.a)
    else()
        message(FATAL_ERROR "library does not exist: " ${GSL_LIBRARY_DIR}/lib${GSL_LIBRARY}.a)
    endif()
    if(EXISTS ${GSL_LIBRARY_DIR}/lib${GSL_CBLAS_LIBRARY}.a)
    else()
        message(FATAL_ERROR "library does not exist: " ${GSL_LIBRARY_DIR}/lib${GSL_CBLAS_LIBRARY}.a)
    endif()
    link_directories(${GSL_ROOT_DIR}/lib)
    set( GSL_LIBRARIES ${GSL_LIBRARY} ${GSL_CBLAS_LIBRARY} )
    message(STATUS "GSL include path found: " ${GSL_INCLUDE_DIR} )  
    message(STATUS "GSL library path found: " ${GSL_ROOT_DIR}/lib )     
endif (GSL_FOUND)
include_directories(${GSL_INCLUDE_DIR})

add_library (${PROJECT_NAME} SHARED ${SC_FILES})
set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".so")
# specify gsl libraries path for freesteam
set_target_properties(${PROJECT_NAME} PROPERTIES INSTALL_RPATH ${GSL_ROOT_DIR}/lib)
target_link_libraries(${PROJECT_NAME} ${GSL_LIBRARIES})

# Default install libfreesteam.so to OpenFOAM user lib path
set(path_install ${PROJECT_SOURCE_DIR}/lib)
if(DEFINED ENV{FOAM_USER_LIBBIN})
    message(STATUS "FOAM_USER_LIBBIN found, set install path to $ENV{FOAM_USER_LIBBIN}") 
    set(path_install $ENV{FOAM_USER_LIBBIN})
endif()

install (TARGETS ${PROJECT_NAME} DESTINATION ${path_install})
install (TARGETS ${PROJECT_NAME} DESTINATION ${PROJECT_SOURCE_DIR}/lib)
