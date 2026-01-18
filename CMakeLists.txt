cmake_minimum_required(VERSION 3.20)
project(sscc_cli VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SSCC_BUILD_TESTS "Build unit tests" ON)

add_library(sscc
  src/mod10.cpp
  src/sscc_validator.cpp
)

target_include_directories(sscc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(sscc_cli app/main.cpp)
target_link_libraries(sscc_cli PRIVATE sscc)

if(SSCC_BUILD_TESTS)
  include(CTest)
  # Make CMake aware of vendored Catch2 install (prefix contains lib/cmake/Catch2)
  list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/libs/Catch2")
  # Find Catch2 v3 via config package (uses the vendored prefix if not installed system-wide)
  find_package(Catch2 3 CONFIG REQUIRED)
  # Import Catch2 CMake helpers (provides catch_discover_tests)
  include(Catch)

  add_executable(sscc_tests
    tests/test_sscc_validator.cpp
    tests/test_sscc_edges.cpp
    tests/test_mod10.cpp
  )

  target_link_libraries(sscc_tests PRIVATE sscc Catch2::Catch2WithMain)
  
  catch_discover_tests(sscc_tests)
endif()
