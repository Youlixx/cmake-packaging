cmake_minimum_required(VERSION 3.26)

project(
    mylib
    VERSION 1.0.0
    DESCRIPTION "A tiny sample library to showcase CMake/CPack packaging"
    HOMEPAGE_URL "https://github.com/Youlixx/cmake-packaging"
    LANGUAGES C CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

########################################################################################
# Version header generation                                                            #
########################################################################################

set(MYLIB_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(MYLIB_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(MYLIB_VERSION_PATCH ${PROJECT_VERSION_PATCH})

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/mylib/version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/mylib/version.h
    @ONLY
)

########################################################################################
# Object library (compiled once, shared by both the shared and static targets)         #
########################################################################################

add_library(mylib_objects OBJECT
    src/mylib.cpp
)

set_target_properties(mylib_objects PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(mylib_objects
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

########################################################################################
# Shared library                                                                       #
########################################################################################

add_library(mylib SHARED $<TARGET_OBJECTS:mylib_objects>)
add_library(mylib::mylib ALIAS mylib)

target_link_libraries(mylib PUBLIC mylib_objects)

set_target_properties(mylib PROPERTIES
    OUTPUT_NAME mylib
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

########################################################################################
# Static library                                                                       #
########################################################################################

add_library(mylib_static STATIC $<TARGET_OBJECTS:mylib_objects>)
add_library(mylib::mylib_static ALIAS mylib_static)

target_link_libraries(mylib_static PUBLIC mylib_objects)

set_target_properties(mylib_static PROPERTIES
    OUTPUT_NAME mylib
)

########################################################################################
# Install                                                                              #
########################################################################################

install(
    TARGETS mylib mylib_static mylib_objects
    EXPORT  mylibTargets

    LIBRARY
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
        COMPONENT lib
        NAMELINK_COMPONENT dev

    ARCHIVE
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
        COMPONENT dev

    RUNTIME
        DESTINATION ${CMAKE_INSTALL_BINDIR}
        COMPONENT lib

    INCLUDES
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/mylib
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    COMPONENT dev
    FILES_MATCHING PATTERN PATTERN "*.hpp" PATTERN "*.h"
)

install(
    DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/generated/mylib
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    COMPONENT dev
    PATTERN "*.hpp" PATTERN "*.h"
)

########################################################################################
# CMake package config files                                                           #
########################################################################################

set(MYLIB_INSTALL_CMAKEDIR ${CMAKE_INSTALL_LIBDIR}/cmake/mylib)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/mylibConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/mylibConfig.cmake
    INSTALL_DESTINATION ${MYLIB_INSTALL_CMAKEDIR}
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/mylibConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/mylibConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/mylibConfigVersion.cmake
    DESTINATION ${MYLIB_INSTALL_CMAKEDIR}
    COMPONENT dev
)

install(
    EXPORT mylibTargets
    FILE mylibTargets.cmake
    NAMESPACE mylib::
    DESTINATION ${MYLIB_INSTALL_CMAKEDIR}
    COMPONENT dev
)

########################################################################################
# Package config file for pkg-config                                                   #
########################################################################################

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/mylib.pc.in
    ${CMAKE_CURRENT_BINARY_DIR}/mylib.pc
    @ONLY
)

install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/mylib.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
    COMPONENT dev
)

########################################################################################
# CPack configuration for Debian packages                                              #
########################################################################################

set(CPACK_GENERATOR DEB)

set(CPACK_PACKAGE_NAME mylib)
set(CPACK_PACKAGE_VENDOR "example")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
set(CPACK_PACKAGE_CONTACT "maintainer@example.com")

set(CPACK_DEB_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL lib dev)

set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE ${CMAKE_LIBRARY_ARCHITECTURE})

set(CPACK_DEBIAN_LIB_PACKAGE_NAME "libmylib${PROJECT_VERSION_MAJOR}")
set(CPACK_DEBIAN_LIB_PACKAGE_SECTION libs)
set(CPACK_COMPONENT_LIB_DESCRIPTION "Shared library for mylib (runtime).")

set(CPACK_DEBIAN_DEV_PACKAGE_NAME "libmylib-dev")
set(CPACK_DEBIAN_DEV_PACKAGE_SECTION libdevel)
set(CPACK_COMPONENT_DEV_DESCRIPTION "Development files for mylib (headers, CMake and pkg-config files).")
set(CPACK_COMPONENT_DEV_DEPENDS lib)

set(CPACK_DEBIAN_ENABLE_COMPONENT_DEPENDS ON)

include(CPack)
