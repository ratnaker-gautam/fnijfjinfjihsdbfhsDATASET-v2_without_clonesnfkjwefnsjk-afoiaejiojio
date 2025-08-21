//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

#ifdef __cplusplus
extern "C" {
#endif

void fill_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

double get_time() {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        return 0;
    }
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1000000000;
}

#ifdef __cplusplus
}
#endif

int main() {
    int arr1[MAX_SIZE], arr2[MAX_SIZE];

    srand(time(NULL));
    fill_array(arr1, MAX_SIZE);
    fill_array(arr2, MAX_SIZE);

    printf("Original arrays:\n");
    print_array(arr1, MAX_SIZE);
    print_array(arr2, MAX_SIZE);

    double start_time = get_time();
    for (int i = 0; i < MAX_SIZE; i++) {
        arr1[i] += arr2[i];
    }
    double end_time = get_time();

    printf("\nSummed array:\n");
    print_array(arr1, MAX_SIZE);

    printf("\nTime taken: %.6f seconds\n", end_time - start_time);

    return 0;
}