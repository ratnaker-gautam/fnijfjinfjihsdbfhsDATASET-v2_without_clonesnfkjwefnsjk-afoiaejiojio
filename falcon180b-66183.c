//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 100000
#define RANGE 10000

int main() {
    int i, j, n, count = 0;
    int *arr, *temp;
    int **bucket;
    double start, end;
    FILE *fp;

    // Allocate memory for array
    arr = (int *) malloc(MAX * sizeof(int));
    if (arr == NULL) {
        printf("Memory error\n");
        exit(0);
    }

    // Initialize array with random values
    srand(time(NULL));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % RANGE;
    }

    // Create buckets
    bucket = (int **) malloc(RANGE * sizeof(int *));
    for (i = 0; i < RANGE; i++) {
        bucket[i] = (int *) malloc(MAX * sizeof(int));
    }

    // Distribute elements into buckets
    for (i = 0; i < MAX; i++) {
        j = arr[i] / RANGE;
        bucket[j][count++] = arr[i];
    }

    // Sort each bucket
    for (i = 0; i < RANGE; i++) {
        for (j = 0; j < count - 1; j++) {
            if (bucket[i][j] > bucket[i][j + 1]) {
                temp = bucket[i][j];
                bucket[i][j] = bucket[i][j + 1];
                bucket[i][j + 1] = temp;
            }
        }
    }

    // Merge sorted buckets back into original array
    count = 0;
    for (i = 0; i < RANGE; i++) {
        for (j = 0; j < count; j++) {
            arr[count++] = bucket[i][j];
        }
    }

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free memory
    for (i = 0; i < RANGE; i++) {
        free(bucket[i]);
    }
    free(bucket);
    free(arr);

    return 0;
}