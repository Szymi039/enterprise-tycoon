cmake_minimum_required(VERSION 3.18)
project(symulacja-przed)
add_executable(${CMAKE_PROJECT_NAME} src/main.cpp)

set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES CXX_STANDARD 23)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE include)

if(MINGW)
  target_link_libraries(${CMAKE_PROJECT_NAME} "-lstdc++exp")
endif()
