//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000
#define NUM_TRIALS 10

void initialize_array(int *arr, int size);
void calculate_average(int *arr, int size);
void calculate_variance(int *arr, int size);
void bubble_sort(int *arr, int size);
void quick_sort(int *arr, int low, int high);
int partition(int *arr, int low, int high);
void measure_execution_time(void (*sort_function)(int*, int), int *arr, int size);

int main() {
    int *data = (int*) malloc(ARRAY_SIZE * sizeof(int));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    initialize_array(data, ARRAY_SIZE);

    // Calculate and print average and variance.
    calculate_average(data, ARRAY_SIZE);
    calculate_variance(data, ARRAY_SIZE);

    // Measure execution times for sorting the array.
    printf("Measuring execution time for Bubble Sort:\n");
    measure_execution_time(bubble_sort, data, ARRAY_SIZE);

    initialize_array(data, ARRAY_SIZE); // Reset the array for a fair test

    printf("Measuring execution time for Quick Sort:\n");
    measure_execution_time(quick_sort, data, ARRAY_SIZE);

    free(data);
    return 0;
}

void initialize_array(int *arr, int size) {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Fill array with numbers between 0 and 999
    }
}

void calculate_average(int *arr, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    double average = sum / size;
    printf("Average: %.2f\n", average);
}

void calculate_variance(int *arr, int size) {
    double average = 0.0;
    double variance = 0.0;
    
    // First calculate the average
    for (int i = 0; i < size; i++) {
        average += arr[i];
    }
    average /= size;

    // Now calculate the variance
    for (int i = 0; i < size; i++) {
        variance += (arr[i] - average) * (arr[i] - average);
    }
    variance /= size;

    printf("Variance: %.2f\n", variance);
}

void bubble_sort(int *arr, int size) {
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

void quick_sort(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1); // Index of smaller element
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void measure_execution_time(void (*sort_function)(int*, int), int *arr, int size) {
    clock_t start, end;
    start = clock();
    sort_function(arr, size);
    end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %.5f seconds\n", time_taken);
}