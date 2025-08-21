//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int *arr;
    int size;
    int i;
    int sum = 0;
    clock_t start_time, end_time;

    // Allocate memory for the array
    arr = (int *) malloc(MAX_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Initialize the array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    // Check if the size is within the bounds of the array
    if (size <= 0 || size > MAX_SIZE) {
        printf("Invalid size\n");
        free(arr);
        return 1;
    }

    // Compute the sum of the array
    start_time = clock();
    for (i = 0; i < size; i++) {
        sum += arr[i];
    }
    end_time = clock();

    // Print the result and the time taken to compute it
    printf("Sum of the first %d elements: %d\n", size, sum);
    printf("Time taken: %ld microseconds\n", (end_time - start_time) / CLOCKS_PER_SEC);

    // Free the memory allocated for the array
    free(arr);
    return 0;
}