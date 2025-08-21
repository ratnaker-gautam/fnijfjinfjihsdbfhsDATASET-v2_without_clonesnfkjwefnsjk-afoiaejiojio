//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int i, j, k;
    double start, end;
    int arr[SIZE];

    // Initialize array
    for (i = 0; i < SIZE; i++) {
        arr[i] = i;
    }

    // Shuffle array
    for (i = 0; i < SIZE; i++) {
        j = rand() % SIZE;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Sort array using bubble sort
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Measure time taken for sorting
    start = clock();
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    end = clock();

    // Print time taken for sorting
    printf("Time taken for sorting: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}