//Falcon-180B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int n;
    int i;
    int temp;
    int count = 0;
    double start_time, end_time;

    srand(time(NULL));

    // Populating array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    start_time = clock();

    // Sorting array using bubble sort
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (n = 0; n < MAX_SIZE - i - 1; n++) {
            if (arr[n] > arr[n + 1]) {
                temp = arr[n];
                arr[n] = arr[n + 1];
                arr[n + 1] = temp;
            }
        }
    }

    end_time = clock();
    count = end_time - start_time;
    printf("Sorted array using bubble sort:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("Time taken for sorting: %lf seconds\n", count / CLOCKS_PER_SEC);

    return 0;
}