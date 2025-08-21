//Code Llama-13B DATASET v1.0 Category: Educational ; Style: optimized
/*
 * Program to demonstrate optimized C programming style
 */

#include <stdio.h>

int main() {
    // Declare variables
    int i, j, k;
    int arr[10];

    // Initialize variables
    for (i = 0; i < 10; i++) {
        arr[i] = i + 1;
    }

    // Print array elements
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }

    // Use const to declare constants
    const int SIZE = 10;
    int arr2[SIZE];

    // Initialize array elements using a loop
    for (i = 0; i < SIZE; i++) {
        arr2[i] = i + 1;
    }

    // Use pointers to access array elements
    int *ptr = arr2;
    for (i = 0; i < SIZE; i++) {
        printf("%d ", *ptr);
        ptr++;
    }

    // Use arrays of pointers to store multiple arrays
    int arr3[3][3];
    int arr4[3][3];
    int arr5[3][3];

    // Initialize array elements using a loop
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            arr3[i][j] = i + j;
            arr4[i][j] = i + j + 1;
            arr5[i][j] = i + j + 2;
        }
    }

    // Print array elements using a loop
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", arr3[i][j]);
        }
        printf("\n");
    }

    return 0;
}