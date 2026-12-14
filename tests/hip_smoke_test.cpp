
#include <hip/hip_runtime.h>
#include <iostream>
#include <cstdlib>

// Check HIP operations for errors.
void checkHip(hipError_t result, const char* operation)
{
    if (result != hipSuccess)
    {
        std::cerr << operation << " failed: "
                  << hipGetErrorString(result) << std::endl;

        std::exit(EXIT_FAILURE);
    }
}

// Kernel executed on the GPU.
__global__ void smokeTest(int* deviceValue)
{
    *deviceValue = 42;
}

int main()
{
    int hostValue = 0;
    int* deviceValue = nullptr;

    // Allocate memory on the GPU.
    checkHip(
        hipMalloc(&deviceValue, sizeof(int)),
        "hipMalloc"
    );

    // Launch one workgroup containing one thread.
    hipLaunchKernelGGL(
        smokeTest,
        dim3(1),
        dim3(1),
        0,
        0,
        deviceValue
    );

    // Check kernel launch and wait for completion.
    checkHip(hipGetLastError(), "Kernel launch");
    checkHip(hipDeviceSynchronize(), "Synchronization");

    // Copy the result from GPU to CPU.
    checkHip(
        hipMemcpy(
            &hostValue,
            deviceValue,
            sizeof(int),
            hipMemcpyDeviceToHost
        ),
        "hipMemcpy"
    );

    // Release GPU memory.
    checkHip(hipFree(deviceValue), "hipFree");

    // Verify correctness.
    if (hostValue == 42)
    {
        std::cout << "HIP smoke test PASSED: "
                  << hostValue << std::endl;

        return EXIT_SUCCESS;
    }

    std::cerr << "HIP smoke test FAILED: "
              << hostValue << std::endl;

    return EXIT_FAILURE;
}
