cmake_minimum_required(VERSION 3.16)
project(DhammaWareHub VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Lõi không phụ thuộc Qt: đọc tờ khai và trạng thái. Lớp khay (Qt) được thêm sau.
add_library(hubcore src/json.cpp src/members.cpp src/status.cpp)
target_include_directories(hubcore PUBLIC include)

add_executable(hub-cli src/cli.cpp)
target_link_libraries(hub-cli PRIVATE hubcore)

enable_testing()
add_executable(hub-tests tests/test_main.cpp)
target_link_libraries(hub-tests PRIVATE hubcore)
add_test(NAME hub-tests COMMAND hub-tests)
