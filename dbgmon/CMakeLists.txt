
target_sources(${PROJECT} PRIVATE
  dbgmon.c
  dbgmsg.c
)

target_include_directories(${PROJECT} PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(${PROJECT} PRIVATE
  pico_stdlib
)



