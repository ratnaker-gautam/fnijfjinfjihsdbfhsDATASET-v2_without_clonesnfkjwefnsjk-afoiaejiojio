//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
    int arr[SIZE];
    int i, j, n;

    // Seed the random number generator
    srand(time(NULL));

    // Populate the array with random integers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Calculate the mean
    double sum = 0, mean;
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }
    mean = sum / SIZE;

    // Calculate the standard deviation
    double deviation = 0, variance = 0;
    for (i = 0; i < SIZE; i++) {
        deviation += pow(arr[i] - mean, 2);
    }
    variance = deviation / SIZE;
    deviation = sqrt(variance);

    // Calculate the median
    int median;
    if (SIZE % 2 == 0) {
        median = (arr[SIZE / 2] + arr[SIZE / 2 - 1]) / 2;
    } else {
        median = arr[SIZE / 2];
    }

    // Print the results
    printf("Random array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Mean: %.2f\n", mean);
    printf("Standard deviation: %.2f\n", deviation);
    printf("Median: %d\n", median);

    return 0;
}