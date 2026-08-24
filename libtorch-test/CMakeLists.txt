cmake_minimum_required(VERSION 3.18 FATAL_ERROR)
project(test_libtorch)

find_package(Torch REQUIRED)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${TORCH_CXX_FLAGS}")

add_executable(TestLibtorch TestLibtorch.cpp)
target_link_libraries(TestLibtorch "${TORCH_LIBRARIES}")
set_property(TARGET TestLibtorch PROPERTY CXX_STANDARD 20)