
add_library(leetcode STATIC)

target_sources(leetcode
  PRIVATE
    two_sum.cpp
  PUBLIC
  FILE_SET HEADERS
  BASE_DIRS .
  FILES
    two_sum.h

)

target_link_libraries(leetcode PUBLIC sandbox_shared)
