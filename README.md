# cmake-packaging
Sample CMake files to package C++ projects

## Building and packaging
The libraries and packages can be built using the following commands:

```sh
mkdir -p build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
cpack
```

### Library package
This package only contains the shared library.

```sh
> dpkg-deb --info mylib-1.0.0-Linux-lib.deb
 new Debian package, version 2.0.
 size 2714 bytes: control archive=442 bytes.
     217 bytes,    10 lines      control
      60 bytes,     1 lines      md5sums
      64 bytes,     7 lines   *  postinst             #!/bin/sh
      61 bytes,     7 lines   *  postrm               #!/bin/sh
 Architecture: amd64
 Depends: libc6 (>= 2.2.5)
 Description: Shared library for mylib (runtime).
 Maintainer: maintainer@example.com
 Package: libmylib1
 Priority: optional
 Section: libs
 Version: 1.0.0
 Installed-Size: 39
```

```sh
> dpkg-deb -c mylib-1.0.0-Linux-lib.deb
drwxr-xr-x root/root         0 2026-06-22 23:41 ./usr/
drwxr-xr-x root/root         0 2026-06-22 23:41 ./usr/lib/
lrwxrwxrwx root/root         0 2026-06-22 23:41 ./usr/lib/libmylib.so.1 -> libmylib.so.1.0.0
-rw-r--r-- root/root     15440 2026-06-22 23:41 ./usr/lib/libmylib.so.1.0.0
```

### Development package
This package contains the header files, the static library, the CMake config file and package config files.

```sh
> dpkg-deb --info mylib-1.0.0-Linux-dev.deb
 new Debian package, version 2.0.
 size 4878 bytes: control archive=579 bytes.
     274 bytes,    10 lines      control
     544 bytes,     8 lines      md5sums
 Architecture: amd64
 Depends: libmylib1 (= 1.0.0)
 Description: Development files for mylib (headers, static library, CMake and pkg-config files).
 Maintainer: maintainer@example.com
 Package: libmylib-dev
 Priority: optional
 Section: libdevel
 Version: 1.0.0
 Installed-Size: 40
```

```sh
> dpkg-deb -c mylib-1.0.0-Linux-dev.deb
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/include/
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/include/mylib/
-rw-r--r-- root/root       304 2026-06-22 22:28 ./usr/include/mylib/mylib.hpp
-rw-r--r-- root/root       155 2026-06-22 23:46 ./usr/include/mylib/version.h
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/lib/
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/lib/cmake/
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/lib/cmake/mylib/
-rw-r--r-- root/root      1059 2026-06-22 23:46 ./usr/lib/cmake/mylib/mylibConfig.cmake
-rw-r--r-- root/root      2762 2026-06-22 23:46 ./usr/lib/cmake/mylib/mylibConfigVersion.cmake
-rw-r--r-- root/root      1325 2026-06-22 23:46 ./usr/lib/cmake/mylib/mylibTargets-release.cmake
-rw-r--r-- root/root      4615 2026-06-22 23:46 ./usr/lib/cmake/mylib/mylibTargets.cmake
-rw-r--r-- root/root      1680 2026-06-22 23:46 ./usr/lib/libmylib.a
lrwxrwxrwx root/root         0 2026-06-22 23:46 ./usr/lib/libmylib.so -> libmylib.so.1
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/lib/pkgconfig/
-rw-r--r-- root/root       285 2026-06-22 23:46 ./usr/lib/pkgconfig/mylib.pc
```

### Extra executable
A package containing an extra executable (linked dynamically to `mylib`) is also generated.

```sh
> dpkg-deb --info mylib-1.0.0-Linux-app.deb
 new Debian package, version 2.0.
 size 3804 bytes: control archive=351 bytes.
     264 bytes,    10 lines      control
      52 bytes,     1 lines      md5sums
 Architecture: amd64
 Depends: libmylib1 (= 1.0.0), libc6 (>= 2.34), libstdc++6 (>= 4.4)
 Description: Sample executable built on top of mylib.
 Maintainer: maintainer@example.com
 Package: mylib-run
 Priority: optional
 Section: utils
 Version: 1.0.0
 Installed-Size: 25
```

```sh
dpkg-deb -c mylib-1.0.0-Linux-app.deb
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/
drwxr-xr-x root/root         0 2026-06-22 23:46 ./usr/bin/
-rwxr-xr-x root/root     16864 2026-06-22 23:46 ./usr/bin/mylib-run
```

## Using the lib as a dependency in another project
When using this library in another project, the library can be pulled as a dependency and linked against via `find_package`.

```cmake
cmake_minimum_required(VERSION 3.26)

project(another_lib)

find_package(mylib 1 REQUIRED)

add_executable(main main.cpp)

target_link_libraries(main PRIVATE mylib::mylib)
# target_link_libraries(main PRIVATE mylib::mylib_static) to link against the .a library
```

Alternatively, the library ships a pkg-config file, so it can also be consumed
without CMake:

```sh
# shared library
cc main.c $(pkg-config --cflags --libs mylib) -o main

# static library
cc main.c $(pkg-config --cflags --static --libs mylib) -o main
```