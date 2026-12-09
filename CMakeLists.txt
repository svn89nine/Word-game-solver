cmake_minimum_required(VERSION 3.10)
project(WordGameSolver CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

add_library(wordcore src/trie.cpp)
target_include_directories(wordcore PUBLIC src)

enable_testing()
add_executable(test_trie tests/test_trie.cpp)
target_link_libraries(test_trie wordcore)
add_test(NAME test_trie COMMAND test_trie)
