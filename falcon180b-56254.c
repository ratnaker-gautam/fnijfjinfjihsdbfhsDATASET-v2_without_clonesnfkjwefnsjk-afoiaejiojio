//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int arr[SIZE];
    int i, j, sum = 0;

    // Fill the array with random integers between 1 and 100
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
    }

    // Print the original array
    printf("Original array:\n");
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
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the sum of the elements in the array
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }

    // Print the sum
    printf("Sum of the elements in the array: %d\n", sum);

    return 0;
}