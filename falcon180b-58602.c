//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

int main() {
    int arr[SIZE];
    int i, j, sum = 0, count = 0, max = 0, min = 1000, odd = 0, even = 0;
    float avg;

    // Fill array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Calculate sum of all elements
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }

    // Calculate average of all elements
    avg = (float)sum / SIZE;

    // Count even and odd numbers
    for (i = 0; i < SIZE; i++) {
        if (arr[i] % 2 == 0) {
            even++;
        } else {
            odd++;
        }
    }

    // Find maximum and minimum numbers
    for (i = 0; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Print results
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);
    printf("Even numbers: %d\n", even);
    printf("Odd numbers: %d\n", odd);
    printf("Maximum: %d\n", max);
    printf("Minimum: %d\n", min);

    return 0;
}