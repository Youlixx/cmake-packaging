cmake_minimum_required(VERSION 3.26)

project(mylib VERSION 1.0.1)

add_subdirectory(mylib)
add_subdirectory(mylib-run)

########################################################################################
# CPack -> three Debian packages                                                       #
#                                                                                      #
#   * libmylib<MAJOR>  (component "lib") -> runtime .so                                #
#   * libmylib-dev     (component "dev") -> headers, .a, cmake/pkg-config files        #
#   * mylib-run        (component "app") -> executable, depends on the runtime         #
#                                                                                      #
# CPack must be included exactly once, so the whole package set is configured          #
# here at the top level after every component's install rules are known.               #
########################################################################################

set(CPACK_GENERATOR DEB)

set(CPACK_PACKAGE_NAME mylib)
set(CPACK_PACKAGE_VENDOR "example")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_CONTACT "maintainer@example.com")

set(CPACK_DEB_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL lib dev app)

# Setup dependency tracking for the shared library package.
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS_PRIVATE_DIRS "${CMAKE_BINARY_DIR}/mylib")

execute_process(
    COMMAND dpkg --print-architecture
    OUTPUT_VARIABLE CPACK_DEBIAN_PACKAGE_ARCHITECTURE
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(CPACK_DEBIAN_ENABLE_COMPONENT_DEPENDS ON)

set(CPACK_DEBIAN_LIB_PACKAGE_NAME "libmylib${PROJECT_VERSION_MAJOR}")
set(CPACK_DEBIAN_LIB_PACKAGE_SECTION libs)
set(CPACK_COMPONENT_LIB_DESCRIPTION "Shared library for mylib (runtime).")

set(CPACK_DEBIAN_DEV_PACKAGE_NAME "libmylib-dev")
set(CPACK_DEBIAN_DEV_PACKAGE_SECTION libdevel)
set(CPACK_COMPONENT_DEV_DESCRIPTION "Development files for mylib (headers, static library, CMake and pkg-config files).")
set(CPACK_COMPONENT_DEV_DEPENDS lib)

set(CPACK_DEBIAN_APP_PACKAGE_NAME "mylib-run")
set(CPACK_DEBIAN_APP_PACKAGE_SECTION utils)
set(CPACK_COMPONENT_APP_DESCRIPTION "Sample executable built on top of mylib.")
set(CPACK_COMPONENT_APP_DEPENDS lib)

include(CPack)