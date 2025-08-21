//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_N 1000000

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate 1000000 random numbers
    int numbers[MAX_N];
    for (int i = 0; i < MAX_N; i++) {
        numbers[i] = rand() % 1000000;
    }

    // Calculate Fibonacci sequence
    int fibonacci[MAX_N];
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    for (int i = 2; i < MAX_N; i++) {
        fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
    }

    // Calculate the mean and standard deviation of the Fibonacci sequence
    double mean = 0;
    double stddev = 0;
    for (int i = 0; i < MAX_N; i++) {
        mean += fibonacci[i];
    }
    mean /= MAX_N;

    for (int i = 0; i < MAX_N; i++) {
        stddev += pow(fibonacci[i] - mean, 2);
    }
    stddev = sqrt(stddev / (MAX_N - 1));

    // Print the mean and standard deviation of the Fibonacci sequence
    printf("Mean: %f\n", mean);
    printf("Standard deviation: %f\n", stddev);

    // Plot the Fibonacci sequence
    for (int i = 0; i < MAX_N; i++) {
        printf("%d ", fibonacci[i]);
    }
    printf("\n");

    return 0;
}