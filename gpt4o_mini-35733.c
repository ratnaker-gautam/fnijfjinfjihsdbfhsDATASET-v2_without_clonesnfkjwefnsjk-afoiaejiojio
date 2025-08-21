//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ITERATIONS 1000000

// Function for calculating Fibonacci numbers (used for benchmarking)
unsigned long long fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

// Function for a random number operation (simulating survival skills)
void random_operations(int iterations) {
    int rand_int;
    for (int i = 0; i < iterations; i++) {
        rand_int = rand() % 100;
        if (rand_int < 50) {
            // Simulating a scavenging operation
            continue;
        } else {
            // Simulating a combat scenario
            volatile int combat = pow(rand_int, 2);
        }
    }
}

// Struct to represent a Survivor with a unique ID and strength
typedef struct {
    int id;
    int strength;
} Survivor;

// Function to create a survivor
Survivor create_survivor(int id) {
    Survivor new_survivor;
    new_survivor.id = id;
    new_survivor.strength = rand() % 100;
    return new_survivor;
}

// Function to benchmark the performance of survivor creation
void benchmark_survivor_creation(int num_survivors) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    for (int i = 0; i < num_survivors; i++) {
        Survivor survivor = create_survivor(i);
    }
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to create %d survivors: %f seconds\n", num_survivors, cpu_time_used);
}

// Main function representing the last enclave of humanity
int main() {
    printf("Welcome to the Post-Apocalyptic Survivor Benchmark!\n");
    srand(time(NULL));

    // Benchmark Fibonacci calculation
    clock_t start_fib, end_fib;
    double fib_time_used;

    printf("\nStarting Fibonacci Benchmark...\n");
    start_fib = clock();
    unsigned long long result = fib(30); // Calculate fib(30)
    end_fib = clock();

    fib_time_used = ((double)(end_fib - start_fib)) / CLOCKS_PER_SEC;
    printf("Fibonacci of 30: %llu\n", result);
    printf("Time taken for Fibonacci calculation: %f seconds\n", fib_time_used);

    // Benchmark Random operations
    printf("\nStarting Random Operations Benchmark...\n");
    clock_t start_rand, end_rand;
    start_rand = clock();
    random_operations(NUM_ITERATIONS);
    end_rand = clock();

    double rand_time_used = ((double)(end_rand - start_rand)) / CLOCKS_PER_SEC;
    printf("Time taken for %d random operations: %f seconds\n", NUM_ITERATIONS, rand_time_used);

    // Benchmark Survivor creation
    printf("\nStarting Survivor Creation Benchmark...\n");
    benchmark_survivor_creation(1000);

    printf("\nAll benchmarks completed! May your endurance endure!\n");
    return 0;
}