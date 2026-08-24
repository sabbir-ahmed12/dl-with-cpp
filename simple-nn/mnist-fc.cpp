#include <iostream>
#include <torch/torch.h>

// Define the neural network structure
struct MNIST_Net : torch::nn::Module
{
    torch::nn::Linear fc1{nullptr}, fc2{nullptr};

    MNIST_Net()
    {
        // Input layer to hidden layer
        fc1 = register_module("fc1", torch::nn::Linear(784, 128));
        // Hidden layer to output layer
        fc2 = register_module("fc2", torch::nn::Linear(128, 10));
    }

    // Forward function
    torch::Tensor forward(torch::Tensor x)
    {
        x = torch::relu(fc1->forward(x.reshape({x.size(0), 784})));
        x = fc2->forward(x);

        return torch::log_softmax(x, 1);
    }
};

int main()
{
    // Create an instance of the network
    auto mnist_net = std::make_shared<MNIST_Net>();

    // Create a dummy input tensor
    auto input = torch::randn({64, 1, 28, 28});

    // Forward pass
    auto output = mnist_net->forward(input);

    std::cout << "Output size: " << output.sizes() << std::endl;

    return 0;
}