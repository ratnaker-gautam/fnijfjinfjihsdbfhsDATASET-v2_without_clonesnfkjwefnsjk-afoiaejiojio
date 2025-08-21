//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 10

int main() {
    srand(time(NULL)); // seed the random number generator

    // create an array of N random integers between 0 and 100
    int arr[N];
    for (int i = 0; i < N; i++) {
        arr[i] = rand() % 100;
    }

    // define a function to measure the execution time of a block of code
    double measure_time(void (*func)()) {
        clock_t start, end;
        start = clock();
        func();
        end = clock();
        return (double)(end - start) / CLOCKS_PER_SEC;
    }

    // define the benchmark functions
    void bench_add(void) {
        for (int i = 0; i < N; i++) {
            arr[i] += i;
        }
    }

    void bench_mul(void) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                arr[i] *= arr[j];
            }
        }
    }

    void bench_sqrt(void) {
        for (int i = 0; i < N; i++) {
            arr[i] = sqrt(arr[i]);
        }
    }

    // run the benchmarks 10 times and calculate the mean and standard deviation
    int runs = 10;
    double mean_add[runs], std_dev_add[runs];
    double mean_mul[runs], std_dev_mul[runs];
    double mean_sqrt[runs], std_dev_sqrt[runs];
    for (int i = 0; i < runs; i++) {
        bench_add();
        mean_add[i] = measure_time(bench_add);
        std_dev_add[i] = sqrt(mean_add[i] * (1 - mean_add[i]));

        bench_mul();
        mean_mul[i] = measure_time(bench_mul);
        std_dev_mul[i] = sqrt(mean_mul[i] * (1 - mean_mul[i]));

        bench_sqrt();
        mean_sqrt[i] = measure_time(bench_sqrt);
        std_dev_sqrt[i] = sqrt(mean_sqrt[i] * (1 - mean_sqrt[i]));
    }

    // print the results
    printf("Benchmark Results:\n");
    printf("--------------------\n");
    printf("Addition:\n");
    printf("Mean: %f\n", mean_add[0]);
    printf("Standard Deviation: %f\n", std_dev_add[0]);
    printf("Multiplication:\n");
    printf("Mean: %f\n", mean_mul[0]);
    printf("Standard Deviation: %f\n", std_dev_mul[0]);
    printf("Squaring:\n");
    printf("Mean: %f\n", mean_sqrt[0]);
    printf("Standard Deviation: %f\n", std_dev_sqrt[0]);

    return 0;
}