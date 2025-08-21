//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

int main() {
    int i, n, *arr;
    double start_time, end_time;

    // Initialize random seed
    srand(time(NULL));

    // Get array size from user
    printf("Enter array size: ");
    scanf("%d", &n);

    // Allocate memory for array
    arr = (int*)malloc(n * sizeof(int));

    // Populate array with random numbers
    for (i = 0; i < n; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    // Print unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Start timer
    start_time = clock();

    // Perform bucket sort
    int buckets[MAX_SIZE];
    memset(buckets, 0, sizeof(buckets));
    for (i = 0; i < n; i++) {
        buckets[arr[i]]++;
    }
    for (i = 0; i < MAX_SIZE; i++) {
        while (buckets[i] > 0) {
            arr[--n] = i;
            buckets[i]--;
        }
    }

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Stop timer
    end_time = clock();
    printf("Time taken: %lf seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}