//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000

int main(int argc, char *argv[]) {
    int *arr;
    int size;
    double start_time, end_time;

    srand(time(NULL));

    // initialize array with random integers between 0 and 9999
    arr = (int *)malloc(MAX_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Error: failed to allocate memory\n");
        return 1;
    }

    size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000;
    }

    // perform insertion sort on array
    start_time = clock();
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    end_time = clock();

    // print sorted array and time taken to sort
    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to sort: %.6f seconds\n", time_taken);

    free(arr);
    return 0;
}