#include <cuda_runtime.h>
#include <fmt/core.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace fmt;

// Compute-heavy kernel: performs 1,000 math iterations per thread
__global__ void heavyComputeKernel(float* data, int n, int innerIterations) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) {
        float val = data[idx];
        for (int i = 0; i < innerIterations; ++i) {
            val = sinf(val) * cosf(val) + 1.00001f;
        	println("val -> {}",val); 
        }
        data[idx] = val;
    }
}

int main() {
    double targetSeconds = 60.0;
    fmt::print("Enter target runtime in seconds (e.g., 60): ");
    if (std::scanf("%lf", &targetSeconds) != 1 || targetSeconds <= 0.0) {
        fmt::println("Invalid input, defaulting to 60 seconds.");
        targetSeconds = 60.0;
    }

    const int n = 1 << 22; // ~4.19 million elements (~16 MB)
    const int innerIterations = 1000;
    size_t bytes = n * sizeof(float);

    // Allocate and initialize host memory
    std::vector<float> h_data(n, 0.5f);

    // Allocate device memory
    float* d_data = nullptr;
    cudaMalloc(&d_data, bytes);
    cudaMemcpy(d_data, h_data.data(), bytes, cudaMemcpyHostToDevice);

    int threadsPerBlock = 256;
    int blocksPerGrid = (n + threadsPerBlock - 1) / threadsPerBlock;

    fmt::println("Starting ~{:.1f}-second NVIDIA GPU workload...", targetSeconds);

    auto startTime = std::chrono::high_resolution_clock::now();
    long long launches = 0;
    double elapsed = 0.0;

    while (elapsed < targetSeconds) {
        // Launch a batch of 10 kernels before synchronizing to keep the GPU saturated
        for (int b = 0; b < 10; ++b) {
            heavyComputeKernel<<<blocksPerGrid, threadsPerBlock>>>(d_data, n, innerIterations);
            launches++;
        }
        cudaDeviceSynchronize();

        auto now = std::chrono::high_resolution_clock::now();
        elapsed = std::chrono::duration<double>(now - startTime).count();
    }

    // Copy result back so the compiler/driver doesn't optimize work away
    cudaMemcpy(h_data.data(), d_data, bytes, cudaMemcpyDeviceToHost);

    fmt::println("Done! Elapsed time: {:.2f} seconds", elapsed);
    fmt::println("Total kernel launches: {}", launches);
    fmt::println("Sample output value: {}", h_data[0]);

    cudaFree(d_data);
    return 0;
}
