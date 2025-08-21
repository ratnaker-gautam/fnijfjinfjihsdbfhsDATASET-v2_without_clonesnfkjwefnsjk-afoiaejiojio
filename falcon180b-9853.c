//Falcon-180B DATASET v1.0 Category: Educational ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, sum = 0;
    int arr[10];

    srand(time(NULL));

    // Fill array with random integers between 1 and 100
    for (i = 0; i < 10; i++) {
        arr[i] = rand() % 100 + 1;
    }

    // Print original array
    printf("Original array:\n");
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array in ascending order using bubble sort
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    printf("Sorted array in ascending order:\n");
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate sum of elements in array
    for (i = 0; i < 10; i++) {
        sum += arr[i];
    }

    // Print sum of elements in array
    printf("Sum of elements in array: %d\n", sum);

    return 0;
}