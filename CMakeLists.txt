cmake_minimum_required(VERSION 3.16)

project(utf8 LANGUAGES C VERSION 0.1.0)

include_directories(include)

add_library(array src/array.c)
add_library(utf8 src/utf8.c)
target_link_libraries(utf8 PRIVATE array)

add_executable(demo src/main.c)
target_link_libraries(demo PRIVATE utf8)

enable_testing()

add_executable(test_utf8_encode tests/test_utf8_encode.c)
target_link_libraries(test_utf8_encode PRIVATE utf8)
add_test(test_utf8_encode test_utf8_encode)

add_executable(test_utf8_decode tests/test_utf8_decode.c)
target_link_libraries(test_utf8_decode PRIVATE utf8)
add_test(test_utf8_decode test_utf8_decode)
