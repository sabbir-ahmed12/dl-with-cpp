# A Sample Fully Connected Neural Network Using LibTorch

This is a simple fully connected feed forward neural network. This MNIST style netowrk has two linear layers (784->128->10) and a ReLU activation in between, flattens a batch of 64 dummy 28x28 grayscale images, runs a single forward pass, applies `log_softmax` to produce per-class log probabilities, and prints the output shape [64, 10]. It doesn't have any training loop.

---

### Build Process:

1. Go to `simple-nn` directory.

2. Create a `build` directory: `mkdir build`.

3. Run: `cmake -DCMAKE_PREFIX_PATH=/absolute/path/to/libtorch ..`

4. If the command runs successfully without error, run `cmake --build .`

5. If successful, run `./mnist` and it should print three tensors.


---

### Step-by-Step Code Walkthrough

#### The Network Definition (`struct MNIST_Net`)

- MNIST_Net, a struct defined to build the network and it inherits from torch::nn::Module.

- In LibTorch, neural network layers (like torch::nn::Linear) are designed to act like smart pointers. They are essentially wrappers that point to the actual heavy implementation. By initializing `fc1` and `fc2` with `nullptr`, we're creating empty pointers. We're telling C++ to create the placeholder variables now but don't build the layers yet. They get properly initialized and assigned their actual memory slightly later inside the constructor when we called `register_module`.

- The constructor `MNIST_Net()` is where the layers are built. `register_module()` does two things: it creates the actual mathematical layer, and it registers it with PyTorch so the framework knows to track its weights and biases for training.

- The `forward()` function defines the path our data takes through the network. `x.reshape({x.size(0), 784})` flattens the 2D image into a 1D array of 784 pixels.

- `fc1->forward(...)` passes the data through the first linear layer. `fc1` and `fc2` were dereferenced using the `->` operator. So, `fc1->forward(x)` means to run the `forward()` function of the underlying object.

- `torch::relu(...)` applies the ReLU activation function helping the network to learn non-linear patterns.

- `fc2->forward(x)` passes the data through the final layer.

- `torch::log_softmax(x, 1)` converts the raw output scores into probabilities for classification.


#### The `main()` Function

- `auto mnist_net = std::make_shared<MNIST_Net>();` creates an instance of the neural network.

- `torch::randn({64, 1, 28, 28})` generates a dummy input tensor filled with random numbers. The shape means: 64 images in the batch, 1 color channel, 28 pixels high and 28 pixels wide.

- `mnist_net->forward(input)` pushes the dummy images through the network.

- Finally `std::cout` prints the output we wanted to print.