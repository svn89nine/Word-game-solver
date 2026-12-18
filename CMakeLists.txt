cmake_minimum_required(VERSION 3.10)
project(WordGameSolver CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

add_library(wordcore src/trie.cpp src/radix.cpp src/solver.cpp
            src/dictionary.cpp src/baselines.cpp)
target_include_directories(wordcore PUBLIC src)

add_executable(solve_cli src/solve_cli.cpp)
target_link_libraries(solve_cli wordcore)

add_executable(bench bench/bench.cpp)
target_link_libraries(bench wordcore)

find_package(Threads REQUIRED)
add_executable(server server/server.cpp)
target_link_libraries(server wordcore Threads::Threads)

enable_testing()
foreach(t test_trie test_solver test_radix test_agree)
  add_executable(${t} tests/${t}.cpp)
  target_link_libraries(${t} wordcore)
  add_test(NAME ${t} COMMAND ${t})
endforeach()
target_compile_definitions(test_agree PRIVATE
  DICT_PATH="${CMAKE_SOURCE_DIR}/data/words.txt")