//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BENCHMARK_ITERATIONS 10000
#define BENCHMARK_MEMORY_SIZE (1UL << 20)

int main(void)
{
    // Create a large array of integers to benchmark memory allocation
    int arr[BENCHMARK_MEMORY_SIZE];

    // Initialize the array with random values
    for (size_t i = 0; i < BENCHMARK_MEMORY_SIZE; i++) {
        arr[i] = rand();
    }

    // Create a temporary file to store the benchmark results
    char temp_file[100];
    snprintf(temp_file, sizeof(temp_file), "/tmp/benchmark_%ld.txt", (long)getpid());
    FILE *fp = fopen(temp_file, "w");

    // Benchmark memory allocation with different sizes
    for (size_t size = 1; size <= BENCHMARK_MEMORY_SIZE; size <<= 1) {
        // Allocate memory for the array
        void *mem = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

        // Check if the memory allocation was successful
        if (mem == MAP_FAILED) {
            perror("mmap");
            continue;
        }

        // Copy the array into the new memory space
        memcpy(mem, arr, size * sizeof(int));

        // Unmap the memory
        munmap(mem, size);

        // Measure the time taken for the memory allocation and copy operation
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);
        memcpy(mem, arr, size * sizeof(int));
        clock_gettime(CLOCK_MONOTONIC, &end);
        double time_taken = (end.tv_sec - start.tv_sec) * 1000000000.0 + (end.tv_nsec - start.tv_nsec) * 100000000.0;

        // Print the results to the temporary file
        fprintf(fp, "%zu %f\n", size, time_taken);
    }

    // Clean up the temporary file
    fclose(fp);
    unlink(temp_file);

    return 0;
}