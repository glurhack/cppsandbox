
if(NOT TARGET Boost::headers)
  add_library(boost_headers_interface INTERFACE)
  target_include_directories(boost_headers_interface SYSTEM INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/boost")
  add_library(Boost::headers ALIAS boost_headers_interface)

endif()




if(BUILD_TESTING)
  add_subdirectory(googletest)
endif()

