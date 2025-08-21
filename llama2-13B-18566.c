//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SWAP_INT(a, b) { int temp = a; a = b; b = temp; }

void sort_array(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low > high) {
        return;
    }
    if (arr[mid] > arr[low]) {
        SWAP_INT(arr[mid], arr[low]);
        sort_array(arr, low + 1, high);
    }
    sort_array(arr, low + 1, high);
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {0};
    int i, j, random_index;
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    random_index = rand() % MAX_ARRAY_SIZE;
    arr[random_index] = -1;

    printf("Original array: ");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort_array(arr, 0, MAX_ARRAY_SIZE - 1);

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed_time = (end.tv_sec - start.tv_sec) +
                           (end.tv_nsec - start.tv_nsec) / 1000000000;
    printf("Sorting took %lf seconds\n", elapsed_time);

    printf("Sorted array: ");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}