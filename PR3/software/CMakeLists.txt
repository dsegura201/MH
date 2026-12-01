cmake_minimum_required(VERSION 3.10)

project(mh_p1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(run_all_cases
  main.cpp
  src/randomsearch.cpp
  src/greedy.cpp
  src/localsearch.cpp
  src/simulatedannealing.cpp
  src/bmb.cpp
  src/ilsbl.cpp
  src/ilses.cpp
  src/parproblem.cpp
  src/geneticbase.cpp
  src/agg.cpp
  src/age.cpp
  src/memeticbase.cpp
  src/amall.cpp
  src/amrand.cpp
  src/ambest.cpp
)

target_include_directories(run_all_cases PRIVATE
  common
  inc
)

# ============================================================
# GoogleTest (optional)
# ============================================================

# include(FetchContent)
#
# FetchContent_Declare(
#   googletest
#   URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
# )
#
# set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
#
# FetchContent_MakeAvailable(googletest)
#
# enable_testing()
#
# file(GLOB TEST "test/*.cpp")
#
# add_executable(all_test ${TEST})
#
# target_link_libraries(all_test GTest::gtest_main)
#
# gtest_discover_tests(all_test)