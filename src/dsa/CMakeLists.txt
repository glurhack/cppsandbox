
foreach(dsa qsort)
  add_executable(dsa_${dsa} ${dsa}.cpp)
  target_link_libraries(dsa_${dsa} PRIVATE sandbox_shared)
endforeach()
