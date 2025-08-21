//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MIN_VALUE -1000000000
#define MAX_VALUE 1000000000

int main() {
    int arr[100];
    int i, j, k, temp;
    int n, m, r;
    long long int sum = 0;

    // Initialize array with random values
    for (i = 0; i < 100; i++) {
        arr[i] = rand() % (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
    }

    // Find the maximum value in the array
    for (i = 0; i < 100; i++) {
        if (arr[i] > arr[j]) {
            j = i;
        }
    }

    // Swap the maximum value with the first element
    temp = arr[j];
    arr[j] = arr[0];
    arr[0] = temp;

    // Find the second maximum value
    for (i = 1; i < 100; i++) {
        if (arr[i] > arr[j]) {
            j = i;
        }
    }

    // Swap the second maximum value with the second element
    temp = arr[j];
    arr[j] = arr[1];
    arr[1] = temp;

    // Find the third maximum value
    for (i = 2; i < 100; i++) {
        if (arr[i] > arr[j]) {
            j = i;
        }
    }

    // Swap the third maximum value with the third element
    temp = arr[j];
    arr[j] = arr[2];
    arr[2] = temp;

    // Find the maximum value in the remaining elements
    for (i = 3; i < 100; i++) {
        if (arr[i] > arr[j]) {
            j = i;
        }
    }

    // Swap the maximum value with the last element
    temp = arr[j];
    arr[j] = arr[99];
    arr[99] = temp;

    // Print the optimized array
    for (i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }

    // Calculate the sum of the array
    for (i = 0; i < 100; i++) {
        sum += arr[i];
    }

    // Print the sum
    printf("\nSum: %lld\n", sum);

    return 0;
}