//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define NUM_RUNS 10

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to sort an array using quicksort
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int tmp;
    int pivot = arr[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    // Recursion
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

// Function to measure execution time
double get_time() {
    struct timespec start, end;
    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    // Code to be timed
    if (clock_gettime(CLOCK_MONOTONIC, &end) == -1) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) * 1e-9;
}

int main() {
    int arr[MAX_SIZE];

    // Fill array with random numbers
    fill_array(arr, MAX_SIZE);

    // Sort array
    for (int i = 0; i < NUM_RUNS; i++) {
        double start_time = get_time();
        quicksort(arr, 0, MAX_SIZE - 1);
        double end_time = get_time();

        printf("Run %d took %.9f seconds\n", i + 1, end_time - start_time);
    }

    return 0;
}