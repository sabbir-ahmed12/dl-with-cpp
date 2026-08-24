#include <iostream>
// Include LibTorch
#include <torch/torch.h>
// Include ONNX Runtime
#include <onnxruntime_cxx_api.h>

int main()
{
    std::cout << "--- ONNX Environment Check ---" << std::endl;

    // 1. Check LibTorch & GPU Availability
    std::cout << "\nTesting LibTorch..." << std::endl;
    torch::Tensor tensor = torch::rand({2, 3});

    if (torch::cuda::is_available())
    {
        std::cout << "[SUCCESS] LibTorch is working and GPU is DETECTED!" << std::endl;
        tensor = tensor.to(torch::kCUDA);
    }
    else
    {
        std::cout << "[WARNING] LibTorch is working, but NO GPU detected (using CPU)." << std::endl;
    }
    std::cout << "Sample Tensor created on: " << tensor.device() << std::endl;

    // 2. Check ONNX Runtime Initialization
    std::cout << "\nTesting ONNX Runtime..." << std::endl;
    try
    {
        // Initialize the ONNX Runtime environment
        // ORT_LOGGING_LEVEL_WARNING ensures it only prints if something goes wrong
        Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "ONNXTestEnvironment");

        std::cout << "[SUCCESS] ONNX Runtime environment initialized perfectly!" << std::endl;

        // Fetch and print the exact version of ONNX Runtime we linked against
        const char *ort_version = OrtGetApiBase()->GetVersionString();
        std::cout << "ONNX Runtime Version: " << ort_version << std::endl;
    }
    catch (const Ort::Exception &e)
    {
        std::cerr << "[ERROR] ONNX Runtime failed to initialize: " << e.what() << std::endl;
        return -1;
    }

    std::cout << "\n----------------------------" << std::endl;
    std::cout << "All systems go! You are ready to build." << std::endl;

    return 0;
}