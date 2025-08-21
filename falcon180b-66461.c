//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10

int main() {

    // Declare variables
    int i, j;
    int array1[SIZE];
    int array2[SIZE];
    int sum[SIZE];

    // Seed random number generator
    srand(time(NULL));

    // Fill arrays with random numbers
    for (i = 0; i < SIZE; i++) {
        array1[i] = rand() % 100;
        array2[i] = rand() % 100;
    }

    // Calculate sum of elements in each array
    for (i = 0; i < SIZE; i++) {
        sum[i] = array1[i] + array2[i];
    }

    // Print arrays and their sum
    printf("Array 1:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array1[i]);
    }
    printf("\n");

    printf("Array 2:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array2[i]);
    }
    printf("\n");

    printf("Sum:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", sum[i]);
    }
    printf("\n");

    return 0;
}