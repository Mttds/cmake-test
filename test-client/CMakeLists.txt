cmake_minimum_required(VERSION 3.20)
project(cmake_test_client)

# enable compile commands
# useful to add the 3rdparty includes in the C++ VS Code extension
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(sum REQUIRED)

add_executable(client src/client.cpp)
target_link_libraries(client mylib::sum)