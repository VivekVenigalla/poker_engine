# ------------------------------- 1. Setup
cmake_minimum_required(VERSION 3.20)
project(poker_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

set(WARNINGS -Wall -Wextra -Wpedantic)

# -------------------------------- 2. Core library
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(app_core STATIC ${LIB_SOURCES})
target_include_directories(app_core PUBLIC include)
target_compile_options(app_core PRIVATE ${WARNINGS})

# -------------------------------- 3. Applications
file(GLOB APP_SOURCES CONFIGURE_DEPENDS "apps/*.cpp")
foreach(app_src ${APP_SOURCES})
  get_filename_component(app_name ${app_src} NAME_WE)
  add_executable(${app_name} ${app_src})
  target_link_libraries(${app_name} PRIVATE app_core)
  target_compile_options(${app_name} PRIVATE ${WARNINGS})
endforeach()

# -------------------------------- 4. GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.2
  SYSTEM
)
FetchContent_MakeAvailable(googletest)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  target_compile_options(gtest PRIVATE -Wno-character-conversion)
endif()

# -------------------------------- 5. Unit tests
enable_testing()
include(GoogleTest)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")
add_executable(unit_tests ${TEST_SOURCES})
target_link_libraries(unit_tests PRIVATE app_core GTest::gtest_main)
target_compile_options(unit_tests PRIVATE ${WARNINGS})
gtest_discover_tests(unit_tests)
