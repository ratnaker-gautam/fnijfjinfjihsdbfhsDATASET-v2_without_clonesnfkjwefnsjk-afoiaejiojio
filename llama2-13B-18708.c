//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, k;
    long long int num_ops = 1000000;
    int arr[100];

    // Initialize the array with some random values
    for (i = 0; i < 100; i++) {
        arr[i] = rand() % 10;
    }

    // Perform a million operations on the array
    for (i = 0; i < num_ops; i++) {
        for (j = 0; j < 100; j++) {
            k = arr[j];
            if (k % 2 == 0) {
                k *= 2;
            } else {
                k /= 2;
            }
            arr[j] = k;
        }
    }

    // Print the final values of the array
    for (j = 0; j < 100; j++) {
        printf("%d ", arr[j]);
    }

    // Measure the time taken for the operations
    clock_t start, end;
    double elapsed_time = 0;

    start = clock();
    for (i = 0; i < num_ops; i++) {
        for (j = 0; j < 100; j++) {
            k = arr[j];
            if (k % 2 == 0) {
                k *= 2;
            } else {
                k /= 2;
            }
            arr[j] = k;
        }
    }

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Surprise! It took %f seconds to perform %d operations on an array of size %d!\n", elapsed_time, num_ops, 100);

    return 0;
}