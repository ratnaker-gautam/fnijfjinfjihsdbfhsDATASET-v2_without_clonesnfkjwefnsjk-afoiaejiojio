//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random numbers
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to measure the time taken by a function
double measure_time(void (*function)(int), int n) {
    clock_t start, end;
    double time_taken;

    // Start the clock
    start = clock();

    // Call the function n times
    for (int i = 0; i < n; i++) {
        function(generate_random_number(1, 100));
    }

    // Stop the clock
    end = clock();

    // Calculate the time taken
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    return time_taken;
}

// Function to perform a simple calculation
void simple_calculation(int n) {
    int sum = 0;

    for (int i = 0; i < n; i++) {
        sum += i;
    }
}

// Function to perform a complex calculation
void complex_calculation(int n) {
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        sum += i * i * i;
    }
}

// Main function
int main() {
    int n = 1000000;

    // Measure the time taken by the simple calculation
    double simple_time = measure_time(simple_calculation, n);

    // Measure the time taken by the complex calculation
    double complex_time = measure_time(complex_calculation, n);

    // Print the results
    printf("Simple calculation time: %f seconds\n", simple_time);
    printf("Complex calculation time: %f seconds\n", complex_time);

    return 0;
}