//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_ITERATIONS 1000

// Function to fill an array with random integers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to sort an array using quicksort
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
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

// Function to measure the time taken by a function
double measure_time(void (*func)(void)) {
    clock_t start = clock();
    func();
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

int main() {
    int arr[MAX_SIZE];

    // Fill the array with random integers
    fill_array(arr, MAX_SIZE);

    // Measure the time taken by quicksort
    double time_taken = 0;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        time_taken += measure_time(quicksort);
    }

    // Print the average time taken by quicksort
    printf("Average time taken by quicksort: %.6f seconds\n", time_taken / MAX_ITERATIONS);

    return 0;
}