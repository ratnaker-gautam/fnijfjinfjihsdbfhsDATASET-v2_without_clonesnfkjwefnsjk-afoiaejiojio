//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <limits.h>
#include <ctype.h>

#define MAX_ITERATIONS 100000
#define MIN_SIZE 1024
#define MAX_SIZE 1024*1024
#define INCREMENT 16

int main() {
    srand(time(NULL));
    int i, j, k, l;
    long long int sum = 0;
    char str[1024];
    char *p;
    float f;
    double d;

    // Initialize array with random values
    int arr[MAX_SIZE];
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % (MIN_SIZE - 1) + 1;
    }

    // Perform random operations on the array
    for (i = 0; i < MAX_ITERATIONS; i++) {
        // Choose a random index
        j = rand() % MAX_SIZE;

        // Choose a random operation (addition, subtraction, multiplication, division)
        k = rand() % 4;

        // Perform the operation
        switch (k) {
            case 0:
                arr[j] += INCREMENT;
                break;
            case 1:
                arr[j] -= INCREMENT;
                break;
            case 2:
                arr[j] *= INCREMENT;
                break;
            case 3:
                arr[j] /= INCREMENT;
                break;
        }

        // Check for overflow
        if (arr[j] < 0) {
            arr[j] = 0;
        }

        // Print the array every 10 iterations
        if (i % 10 == 0) {
            for (p = str; p < &arr[0]; p++) {
                *p = arr[j];
            }
            printf("Array after %d iterations: %s\n", i, str);
        }
    }

    // Calculate the sum of all elements in the array
    for (i = 0; i < MAX_SIZE; i++) {
        sum += arr[i];
    }

    // Calculate the average of all elements in the array
    d = (double)sum / MAX_SIZE;

    // Print the results
    printf("Sum: %lld\n", sum);
    printf("Average: %f\n", d);

    return 0;
}