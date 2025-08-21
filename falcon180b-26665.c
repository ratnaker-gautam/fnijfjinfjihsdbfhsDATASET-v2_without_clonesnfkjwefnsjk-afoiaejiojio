//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_VALUE 100
#define MIN_VALUE 1

int main() {
    int arr[SIZE];
    int i, j, sum = 0, prod = 1;

    // Fill the array with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % MAX_VALUE + MIN_VALUE;
    }

    // Print the initial array
    printf("Initial array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array in ascending order
    for (i = 0; i < SIZE - 1; i++) {
        for (j = i + 1; j < SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array in ascending order:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the sum and product of the array elements
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
        prod *= arr[i];
    }

    // Print the sum and product
    printf("Sum of array elements: %d\n", sum);
    printf("Product of array elements: %d\n", prod);

    return 0;
}