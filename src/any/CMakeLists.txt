foreach(target formatter visitors)
  add_executable(any_${target} ${target}.cpp)
  target_link_libraries(any_${target} PRIVATE sandbox_shared)
endforeach()
