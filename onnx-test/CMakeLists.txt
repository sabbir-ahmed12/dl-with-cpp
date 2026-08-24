cmake_minimum_required(VERSION 3.18 FATAL_ERROR)
project(onnx-test)

# --- 1. Find LibTorch ---
find_package(Torch REQUIRED)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${TORCH_CXX_FLAGS}")

# --- 2. Define ONNX Runtime Paths ---
set(ONNXRUNTIME_DIR "/opt/onnxruntime-13")
set(ONNXRUNTIME_INCLUDE_DIR "${ONNXRUNTIME_DIR}/include")
set(ONNXRUNTIME_LIB "${ONNXRUNTIME_DIR}/lib/libonnxruntime.so")

# --- 3. Create Executable ---
add_executable(TestONNX TestONNX.cpp)
set_property(TARGET TestONNX PROPERTY CXX_STANDARD 20)

# --- 4. Include Headers & Link Libraries ---
target_include_directories(TestONNX PRIVATE ${ONNXRUNTIME_INCLUDE_DIR})
target_link_libraries(TestONNX 
    "${TORCH_LIBRARIES}" 
    ${ONNXRUNTIME_LIB}
)
