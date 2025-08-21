//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int arr[SIZE];
    int i, j;
    clock_t start, end;

    // Initialize array
    for (i = 0; i < SIZE; i++) {
        arr[i] = i;
    }

    // Shuffle array
    for (i = 0; i < SIZE; i++) {
        int index = rand() % SIZE;
        int temp = arr[i];
        arr[i] = arr[index];
        arr[index] = temp;
    }

    // Bubble sort
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Measure time
    start = clock();
    for (i = 0; i < SIZE; i++) {
        if (arr[i]!= i) {
            printf("Error: Array is not sorted correctly.\n");
            exit(1);
        }
    }
    end = clock();

    // Print time taken
    double time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %lf seconds\n", time_taken);

    return 0;
}