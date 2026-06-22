#include "mylib/mylib.hpp"
#include "mylib/version.h"

#include <cstdio>

int mylib::add(int a, int b) {
    return a + b;
}

void mylib::print_version() {
    printf(
        "mylib version: %d.%d.%d\n",
        MYLIB_VERSION_MAJOR,
        MYLIB_VERSION_MINOR,
        MYLIB_VERSION_PATCH
    );
}
