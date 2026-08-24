# Setting Up Environment for C++ Distributions of PyTorch in Ubuntu

### Check the CUDA Version

Run the following command to find the CUDA version supported on your machine:

```bash
nvidia-smi
```

The version of CUDA shows in the terminal is the version supported on your GPU card.

### Check the CUDA Compiler Available

Run the following command to find the CUDA compiler version:

```bash
nvcc --version
```

This version may or may not match the CUDA version printed by the previous command.

---

### Install CUDA Toolkit

If you need to update CUDA version or install a new version of CUDA follow the steps below:

1. Go to: https://developer.nvidia.com/cuda-downloads

2. Select operating system, architecture and OS, OS version and installer type (local). 

3. You'll get installation instruction to install CUDA Toolkit.

---

### Install LibTorch

1. Go to: https://pytorch.org/get-started/locally/#supported-linux-distributions
2. Select the configuration that matches your system and it should provide a link if `LibTorch` is selected.
3. Download from the terminal using `wget`. For example: 

```bash
wget https://download.pytorch.org/libtorch/cu126/libtorch-shared-with-deps-2.13.0%2Bcu126.zip
```

4. Once downloaded, extract using `unzip` command. For example:

```bash
unzip libtorch-shared-with-deps-latest.zip
```

5. In order to test if `LibTorch` is setup correctly, run the [example](https://docs.pytorch.org/cppdocs/installing.html#minimal-example) code using `CMake`. If it fails because of missing CuDNN (libcudnn), NCCL (libnccl), NVSHMEM (libnvshmem) libraries, follow the next steps.

6. You can search for those libraries from terminal using: `apt search cudnn`, `apt search nccl` or `apt search nvshmem` command. Notice the CUDA version associated with the file names. You need to install the one that matches your system CUDA toolkit version. Before that, you need to update the repository by using: `sudo apt-get update`

7. Suppose you've CUDA version 13, so you need to use the command: 

```bash
sudo apt-get install libcudnn9-cuda-13 libnccl2 libnccl-dev
```

It'll install `CuDNN` and `NCCL` libraries for you.

8. You can install the `NVSHMEM` library similar way using: 

```bash
sudo apt install libnvshmem3-cuda-13
```

However, the code expects the library to be in `/path/to/libtorch/lib` directory. So, you need to find the directory where `libnvshmem` is and copy the files to `libtorch/lib` directory.

9. Find the `libnvshmem` installed directory using the following command:

```bash
find / -name 'libnvshmem_host.so.3*' 2>/dev/null
```
10. Copy the files:

```bash
sudo cp -P <dir-from-find>/libnvshmem_host.so.3* /path/to/libtorch/lib/
```

11. Now try building the code and run. If you've installed everything correctly, it should build and run without any error.