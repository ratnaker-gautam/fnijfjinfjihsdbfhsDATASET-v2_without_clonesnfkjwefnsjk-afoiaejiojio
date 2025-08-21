//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZES 5
#define MAX_SIZE 1000000

// Function to generate random integers for arrays
void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }
}

// Function to perform merge sort on an array
void merge_sort(int arr[], int size) {
    if (size > 1) {
        int mid = size / 2;
        int left[mid], right[size - mid];

        for (int i = 0; i < mid; i++) {
            left[i] = arr[i];
        }
        for (int i = mid; i < size; i++) {
            right[i - mid] = arr[i];
        }

        merge_sort(left, mid);
        merge_sort(right, size - mid);

        int i = 0, j = 0, k = 0;

        while (i < mid && j < size - mid) {
            if (left[i] <= right[j]) {
                arr[k++] = left[i++];
            } else {
                arr[k++] = right[j++];
            }
        }

        while (i < mid) {
            arr[k++] = left[i++];
        }

        while (j < size - mid) {
            arr[k++] = right[j++];
        }
    }
}

// Function to calculate the time taken for a function to execute
double get_time(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000;
}

// Function to perform benchmarking on merge sort
void benchmark_merge_sort(int size) {
    int arr[MAX_SIZE];
    generate_random_array(arr, size);

    double start_time = get_time();
    merge_sort(arr, size);
    double end_time = get_time();

    printf("Time taken for merge sort of size %d: %.6f seconds\n", size, end_time - start_time);
}

// Driver program to benchmark merge sort for different array sizes
int main() {
    int sizes[] = {100, 1000, 10000, 100000, 1000000};

    for (int i = 0; i < SIZES; i++) {
        benchmark_merge_sort(sizes[i]);
    }

    return 0;
}