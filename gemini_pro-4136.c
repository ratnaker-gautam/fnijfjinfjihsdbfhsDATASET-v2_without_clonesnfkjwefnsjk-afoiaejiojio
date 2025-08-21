//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

// Calculate the elapsed time in milliseconds between two timevals
double timeval_diff(struct timeval *start, struct timeval *end)
{
    double s = (end->tv_sec - start->tv_sec);
    double ms = (end->tv_usec - start->tv_usec) / 1000.0;
    return s * 1000.0 + ms;
}

// Run a function multiple times and measure the average elapsed time
double benchmark(void (*func)(), int iterations)
{
    struct timeval start, end;
    double total = 0.0;

    for (int i = 0; i < iterations; i++)
    {
        gettimeofday(&start, NULL);
        func();
        gettimeofday(&end, NULL);

        total += timeval_diff(&start, &end);
    }

    return total / (double)iterations;
}

// A simple function to benchmark
void my_function()
{
    int sum = 0;
    for (int i = 0; i < 1000000; i++)
    {
        sum += i;
    }
}

int main()
{
    // Determine the number of iterations to run
    int iterations = 100;

    // Warm up the CPU by running the function a few times
    for (int i = 0; i < 10; i++)
    {
        my_function();
    }

    // Benchmark the function
    double average_time = benchmark(my_function, iterations);

    // Print the results
    printf("Average elapsed time: %.2f ms\n", average_time);

    return 0;
}