cmake_minimum_required(VERSION 4.2)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(sandbox LANGUAGES CXX)

option(ENABLE_SANITIZERS "Enable Address and Undefined Behavior sanitizers" ON)
option(ENABLE_CLANG_TIDY "Run clang-tidy during build" ON)

option(SANDBOX_BUILD_EXAMPLES "Build examples programs" ON)

set(BUILD_SHARED_LIBS OFF)
set(CMAKE_BUILD_TYPE DEBUG)
add_library(sandbox_options INTERFACE)
if(MSVC)
  target_compile_options(sandbox_options INTERFACE /W4 /permissive- /EHs-c-)
  target_compile_definitions(sandbox_options INTERFACE _HAS_EXCEPTIONS=0)
else()
  target_compile_options(sandbox_options INTERFACE
    -fno-exceptions
    -Werror
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wnon-virtual-dtor
  )
  #  if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  #    target_compile_options(sandbox_options INTERFACE -stdlib=libc++)
  #    target_link_options(sandbox_options INTERFACE -stdlib=libc++)
  #  endif()
endif()

target_compile_definitions(sandbox_options INTERFACE
  BOOST_NO_EXCEPTIONS
  BOOST_EXCEPTION_DISABLE
)

if(ENABLE_SANITIZERS)
  if(MSVC)
    target_compile_options(sandbox_options INTERFACE /fsanitize=address)
  else()
    target_compile_options(sandbox_options INTERFACE
      -fsanitize=address,undefined
      -fno-omit-frame-pointer
    )
    target_link_options(sandbox_options INTERFACE -fsanitize=address,undefined)
  endif()
endif()

include(CTest)

add_subdirectory(external)
add_subdirectory(src)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

