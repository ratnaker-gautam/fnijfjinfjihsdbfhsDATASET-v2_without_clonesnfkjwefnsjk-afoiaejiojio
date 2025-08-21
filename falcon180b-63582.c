//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to sort an array using bubble sort
void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to measure the time taken to execute a function
double measure_time(void (*func)(void), int iterations) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    for (int i = 0; i < iterations; i++) {
        (*func)();
    }
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    return cpu_time_used;
}

int main() {
    int arr[MAX_SIZE];

    // Fill the array with random numbers
    fill_array(arr, MAX_SIZE);

    // Measure the time taken to sort the array using bubble sort
    double time_taken = measure_time(bubble_sort, 10);

    printf("Time taken to sort the array: %lf seconds\n", time_taken);

    return 0;
}