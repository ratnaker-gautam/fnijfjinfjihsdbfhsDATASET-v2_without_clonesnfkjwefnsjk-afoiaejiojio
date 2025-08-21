//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int main()
{
    int arr[MAX_SIZE];
    int i, j, k;

    // Initialize array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Allocate memory for bucket array and bucket count array
    int bucket_count[MAX_SIZE];
    int *bucket = (int*) malloc(MAX_SIZE * sizeof(int));

    // Fill bucket array with elements from input array
    for (i = 0; i < MAX_SIZE; i++) {
        bucket_count[i] = 0;
        for (j = 0; j < MAX_SIZE; j++) {
            if (arr[j] < arr[i]) {
                bucket[bucket_count[i]] = arr[j];
                bucket_count[i]++;
            }
        }
    }

    // Initialize temporary array and merged array
    int temp[MAX_SIZE];
    int *merged = (int*) malloc(MAX_SIZE * sizeof(int));

    // Merge elements from each bucket into temporary array
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < bucket_count[i]; j++) {
            temp[j] = bucket[i];
        }
    }

    // Copy elements from temporary array to merged array
    for (i = 0; i < MAX_SIZE; i++) {
        merged[i] = temp[i];
    }

    // Free memory allocated for input array
    free(arr);

    // Free memory allocated for temporary array
    free(temp);

    // Free memory allocated for bucket array
    free(bucket);

    // Free memory allocated for bucket count array
    free(bucket_count);

    // Free memory allocated for merged array
    free(merged);

    // Output sorted array
    printf("Sorted array: ");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", merged[i]);
    }
    printf("\n");

    // Exit
    return 0;
}