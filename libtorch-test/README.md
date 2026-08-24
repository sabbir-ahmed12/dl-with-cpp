# A Sample Program Written Using LibTorch API

This is a sample project to test if the environment setup is working correctly or not.

### Build Process:

1. Go to `libtorch-test` directory.

2. Create a `build` directory: `mkdir build`.

3. Run: `cmake -DCMAKE_PREFIX_PATH=/absolute/path/to/libtorch ..`

4. If the command runs successfully without error, run `cmake --build .`

5. If successful, run `./TestLibtorch` and it should print three tensors.