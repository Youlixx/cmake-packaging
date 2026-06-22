cmake_minimum_required(VERSION 3.26)

project(mylib-run VERSION 1.0.0 LANGUAGES C CXX)

include(GNUInstallDirs)

add_executable(mylib-run
    src/main.cpp
)

target_link_libraries(mylib-run
    PRIVATE
        mylib::mylib
)

install(
    TARGETS mylib-run
    RUNTIME
        DESTINATION ${CMAKE_INSTALL_BINDIR}
        COMPONENT app
)
