//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define MAX_ITER 1000

int is_power_of_two(int n);

int main() {
    int i, j, k, count = 0;
    int *arr;
    int max_val = 0;

    // Allocate memory for the array
    arr = (int *)malloc(N * sizeof(int));
    if (arr == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    // Fill the array with random values
    for (i = 0; i < N; i++) {
        arr[i] = rand() % 100;
    }

    // Count the number of power of two values in the array
    for (i = 0; i < N; i++) {
        if (is_power_of_two(arr[i])) {
            count++;
        }
    }

    // Calculate the maximum value in the array
    for (i = 0; i < N; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    // Sort the array in ascending order
    for (i = 0; i < N; i++) {
        for (j = 0; j < N - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                k = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = k;
            }
        }
    }

    // Calculate the average value in the array
    double avg = 0;
    for (i = 0; i < N; i++) {
        avg += arr[i];
    }
    avg /= N;

    // Print the results
    printf("Number of power of two values: %d\n", count);
    printf("Maximum value: %d\n", max_val);
    printf("Average value: %.2f\n", avg);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

// Function to check if a number is a power of two
int is_power_of_two(int n) {
    int i = 0;
    while (n > 1) {
        if (n % 2!= 0) {
            return 0;
        }
        n /= 2;
        i++;
    }
    if (i == MAX_ITER) {
        return 0;
    }
    return 1;
}