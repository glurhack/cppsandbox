add_library(sandbox_shared STATIC)
target_sources(sandbox_shared
  PRIVATE
    shared.cpp
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ../include
    FILES
      ../include/sandbox/shared.h
)
target_link_libraries(sandbox_shared PUBLIC sandbox_options Boost::headers)


add_library(sandbox_lib STATIC)

target_sources(sandbox_lib
  PRIVATE
    base.cpp
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS .
    FILES
      base.h
)

target_link_libraries(sandbox_lib PUBLIC sandbox_shared)

add_executable(sandbox_main)

target_sources(sandbox_main PRIVATE
  main.cpp
)

target_link_libraries(sandbox_main PRIVATE
  sandbox_lib
)

foreach(example_name echo_server echo_client)
  add_executable(${example_name} ./networking/${example_name}.cpp)
  target_link_libraries(${example_name} PRIVATE sandbox_shared)
endforeach()

add_subdirectory(dsa)
add_subdirectory(any)
add_subdirectory(leetcode)
