cmake_minimum_required(VERSION 3.20)
project(cmake_test)

# C++ standard version to use
set(CMAKE_CXX_STANDARD 17)            # C++ standard, e.g., 11, 14, 17, 20, ...
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # make it required (fail if compiler doesn't support it)
set(CMAKE_CXX_EXTENSIONS OFF)         # disable compiler-specific extensions for portability

# enable compile commands
# useful to add the 3rdparty includes in the C++ VS Code extension
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# find the installed 3rdparty package (Eigen3 by documentation)
find_package(Eigen3 REQUIRED)

add_library(sum lib/sum.cpp)

# BUILD_INTERFACE and INSTALL_INTERFACE
# specifications to avoid the error:
# CMake Error in CMakeLists.txt:
#  Target "sum" INTERFACE_INCLUDE_DIRECTORIES property contains path:
#
#    "/root/test/include"
#
#  which is prefixed in the source directory.
#
# this is because while installing the /root/test/include does not exist
# so we have to make it agnostic
target_include_directories(
    sum PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(hello src/hello.cpp)
target_link_libraries(hello sum Eigen3::Eigen)

# install our lib package
install(
    DIRECTORY include/
    DESTINATION include
)

install(
    TARGETS sum
    EXPORT sum-targets
    ARCHIVE DESTINATION lib
)

install(
    EXPORT sum-targets
    NAMESPACE mylib::
    DESTINATION lib/cmake/sum
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/sum-config.cmake.in sum-config.cmake COPYONLY)

install(
    FILES
    ${CMAKE_BINARY_DIR}/sum-config.cmake
    DESTINATION lib/cmake/sum
)