//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define REPEAT 10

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

// Function to measure the execution time of a function
double measure_time(void (*func)(void)) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    func();
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

int main() {
    int arr[SIZE];
    double time_taken;

    // Fill the array with random numbers
    fill_array(arr, SIZE);

    // Measure the time taken to sort the array using quicksort
    time_taken = measure_time(quicksort);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Measure the time taken to sort the array using quicksort (repeat REPEAT times)
    for (int i = 0; i < REPEAT; i++) {
        time_taken = measure_time(quicksort);
    }

    // Print the average time taken to sort the array using quicksort
    printf("\nAverage time taken: %.2lf seconds\n", time_taken / REPEAT);

    return 0;
}