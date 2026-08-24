# Setting Up ONNX Runtime

Open Neural Network Exchange (ONNX) runtime provides a way to exchange deep learning models between different frameworks. Follow the steps below to setup ONNX on Ubuntu:

1. Go to the [ONNX Runtime GitHub Releases page](https://github.com/microsoft/onnxruntime/releases).

2. Look for the latest release and expand the Assets section. Download the zip according to your configuration. Notice the CUDA version if you need GPU version. If the CUDA version is `13.1`, it'll also work for `13.2` or `13.x` version as NVIDIA guarantees minor-version compatibility.

3. Once downloaded, unzip it:

```bash
tar -zxvf onnxruntime-linux-x64-gpu_cuda13-1.28.1.tgz
```

4. Store it in a dedicated folder. For example - we can put it in `/opt/` directory. You need `sudo` access to move into `/tmp/` directory.

```bash
sudo mv onnxruntime-linux-x64-gpu_cuda13-1.28.1
```

I'll rename the folder to something simple. If needed add `sudo` before the command.

```bash
mv onnxruntime-linux-x64-gpu_cuda13-1.28.1 onnxruntime-13
```

5. Now let's test our environment setup with a sample code as given below:

```C++
#include <iostream>
// Include LibTorch
#include <torch/torch.h>
// Include ONNX Runtime
#include <onnxruntime_cxx_api.h>

int main() {
    std::cout << "--- ONNX Environment Check ---" << std::endl;

    // 1. Check LibTorch & GPU Availability
    std::cout << "\nTesting LibTorch..." << std::endl;
    torch::Tensor tensor = torch::rand({2, 3});
    
    if (torch::cuda::is_available()) {
        std::cout << "[SUCCESS] LibTorch is working and GPU is DETECTED!" << std::endl;
        tensor = tensor.to(torch::kCUDA);
    } else {
        std::cout << "[WARNING] LibTorch is working, but NO GPU detected (using CPU)." << std::endl;
    }
    std::cout << "Sample Tensor created on: " << tensor.device() << std::endl;

    // 2. Check ONNX Runtime Initialization
    std::cout << "\nTesting ONNX Runtime..." << std::endl;
    try {
        // Initialize the ONNX Runtime environment
        // ORT_LOGGING_LEVEL_WARNING ensures it only prints if something goes wrong
        Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "ONNXTestEnvironment");
        
        std::cout << "[SUCCESS] ONNX Runtime environment initialized perfectly!" << std::endl;
        
        // Fetch and print the exact version of ONNX Runtime we linked against
        const char* ort_version = OrtGetApiBase()->GetVersionString();
        std::cout << "ONNX Runtime Version: " << ort_version << std::endl;
        
    } catch (const Ort::Exception& e) {
        std::cerr << "[ERROR] ONNX Runtime failed to initialize: " << e.what() << std::endl;
        return -1;
    }

    std::cout << "\n----------------------------" << std::endl;
    std::cout << "All systems go! You are ready to build." << std::endl;
    
    return 0;
}
```

6. Link the code with a `CMakeLists.txt` file. Unlike `LibTorch`, ONNX runtime doesn't use a `find_package()` config file. Instead we manually tell CMake where the headers (include) and the shared library (libonnxruntime.so) live.

```CMake
cmake_minimum_required(VERSION 3.18 FATAL_ERROR)
project(onnx-test)

# Find LibTorch
find_package(Torch REQUIRED)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${TORCH_CXX_FLAGS}")

# Define ONNX Runtime Paths
set(ONNXRUNTIME_DIR "/opt/onnxruntime-13")
set(ONNXRUNTIME_INCLUDE_DIR "${ONNXRUNTIME_DIR}/include")
set(ONNXRUNTIME_LIB "${ONNXRUNTIME_DIR}/lib/libonnxruntime.so")

# Create Executable
add_executable(TestONNX TestONNX.cpp)
set_property(TARGET TestONNX PROPERTY CXX_STANDARD 20)

# Include Headers and Link Libraries
target_include_directories(TestONNX PRIVATE ${ONNXRUNTIME_INCLUDE_DIR})
target_link_libraries(TestONNX 
    "${TORCH_LIBRARIES}" 
    ${ONNXRUNTIME_LIB}
)
```

7. If the environment setup is successful, you'll see something like:

```
--- ONNX Environment Check ---

Testing LibTorch...
[SUCCESS] LibTorch is working and GPU is DETECTED!
Sample Tensor created on: cuda:0

Testing ONNX Runtime...
[SUCCESS] ONNX Runtime environment initialized perfectly!
ONNX Runtime Version: 1.28.1

----------------------------
All systems go! You are ready to build.
```

Congratulations! We successfully setup LibTorch and ONNX which we'll use later.