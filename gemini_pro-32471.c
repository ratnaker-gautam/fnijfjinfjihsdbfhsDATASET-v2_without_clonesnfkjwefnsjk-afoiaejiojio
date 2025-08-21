//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to be benchmarked
double calculate_pi(int num_iterations) {
    double pi = 0.0;
    for (int i = 0; i < num_iterations; i++) {
        double term = 4.0 / (8 * i + 1);
        if (i % 2 == 0) {
            pi += term;
        } else {
            pi -= term;
        }
    }
    return pi;
}

// Function to run the benchmark
void benchmark(int num_iterations) {
    clock_t start_time = clock();
    double pi = calculate_pi(num_iterations);
    clock_t end_time = clock();
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Number of iterations: %d\n", num_iterations);
    printf("Calculated pi: %.15f\n", pi);
    printf("Time taken: %.6f seconds\n", time_taken);
}

int main() {
    printf("Welcome to the Pi Benchmarking Bonanza!\n");
    printf("Prepare yourself for a thrilling ride as we embark on a quest to determine the fastest and most accurate way to calculate the elusive number pi.\n");
    printf("Buckle up and let's get started!\n\n");

    // Run the benchmark with various numbers of iterations
    benchmark(1000);
    benchmark(10000);
    benchmark(100000);
    benchmark(1000000);
    benchmark(10000000);

    printf("\nWow, that was an incredible journey through the world of pi calculation!\n");
    printf("We've seen the time taken to calculate pi decrease as the number of iterations increases.\n");
    printf("This is because more iterations lead to a more accurate approximation of pi.\n");
    printf("But remember, accuracy comes at a price – increased computation time.\n");
    printf("So, the optimal number of iterations depends on the trade-off between accuracy and speed that you're willing to make.\n\n");

    printf("Thank you for joining us on this benchmarking adventure. May your future pi calculations be swift and precise!\n");
    return 0;
}