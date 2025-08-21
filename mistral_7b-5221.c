//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ITERATIONS 1000000
#define ARRAY_SIZE 100000

void fillArray(int *arr) {
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        arr[i] = i;
    }
}

void printArray(const char *title, const int *arr, size_t size) {
    printf("\n%s:\n", title);
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sumArray(int *arr, size_t size) {
    int sum = 0;
    for (size_t i = 0; i < size; ++i) {
        sum += arr[i];
    }
}

void reverseArray(int *arr, size_t size) {
    for (size_t i = 0; i < size / 2; ++i) {
        int temp = arr[i];
        arr[i] = arr[size - i - 1];
        arr[size - i - 1] = temp;
    }
}

int main() {
    int *arr = malloc(ARRAY_SIZE * sizeof(int));

    if (arr == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        return 1;
    }

    clock_t start, end;
    double elapsed_time;

    fillArray(arr);

    start = clock();
    sumArray(arr, ARRAY_SIZE);
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Summing array: %f seconds\n", elapsed_time);

    start = clock();
    reverseArray(arr, ARRAY_SIZE);
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Reversing array: %f seconds\n", elapsed_time);

    printArray("Original array:", arr, ARRAY_SIZE);

    free(arr);

    return 0;
}