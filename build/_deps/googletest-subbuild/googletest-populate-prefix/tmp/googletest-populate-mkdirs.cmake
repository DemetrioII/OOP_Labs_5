# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-src"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-build"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/tmp"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/src"
  "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/demetrio/MyCodesZZZZZ/OOP_Labs/Lab5/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
