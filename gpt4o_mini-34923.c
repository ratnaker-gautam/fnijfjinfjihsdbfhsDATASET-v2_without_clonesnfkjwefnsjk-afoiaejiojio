//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100000

void fill_array(int *arr, int size);
double calculate_mean(int *arr, int size);
double calculate_variance(int *arr, int size, double mean);
double calculate_standard_deviation(double variance);
void bubble_sort(int *arr, int size);
void quick_sort(int *arr, int low, int high);
int partition(int *arr, int low, int high);

int main() {
    int *data_array = malloc(ARRAY_SIZE * sizeof(int));
    
    if (data_array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    fill_array(data_array, ARRAY_SIZE);
    double start, end;

    // Benchmark mean calculation
    start = clock();
    double mean = calculate_mean(data_array, ARRAY_SIZE);
    end = clock();
    double time_spent_mean = (end - start) / CLOCKS_PER_SEC;
    printf("Mean: %f\n", mean);
    printf("Time taken for mean calculation: %f seconds\n", time_spent_mean);

    // Benchmark variance calculation
    start = clock();
    double variance = calculate_variance(data_array, ARRAY_SIZE, mean);
    end = clock();
    double time_spent_variance = (end - start) / CLOCKS_PER_SEC;
    printf("Variance: %f\n", variance);
    printf("Time taken for variance calculation: %f seconds\n", time_spent_variance);

    // Benchmark standard deviation calculation
    start = clock();
    double std_dev = calculate_standard_deviation(variance);
    end = clock();
    double time_spent_std_dev = (end - start) / CLOCKS_PER_SEC;
    printf("Standard Deviation: %f\n", std_dev);
    printf("Time taken for standard deviation calculation: %f seconds\n", time_spent_std_dev);

    // Benchmark sorting (Bubble Sort)
    int *bubble_array = malloc(ARRAY_SIZE * sizeof(int));
    if (bubble_array != NULL) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            bubble_array[i] = data_array[i];
        }
        
        start = clock();
        bubble_sort(bubble_array, ARRAY_SIZE);
        end = clock();
        double time_spent_bubble_sort = (end - start) / CLOCKS_PER_SEC;
        printf("Time taken for Bubble Sort: %f seconds\n", time_spent_bubble_sort);
        free(bubble_array);
    } else {
        fprintf(stderr, "Memory allocation failed for bubble array!\n");
    }

    // Benchmark sorting (Quick Sort)
    int *quick_array = malloc(ARRAY_SIZE * sizeof(int));
    if (quick_array != NULL) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            quick_array[i] = data_array[i];
        }

        start = clock();
        quick_sort(quick_array, 0, ARRAY_SIZE - 1);
        end = clock();
        double time_spent_quick_sort = (end - start) / CLOCKS_PER_SEC;
        printf("Time taken for Quick Sort: %f seconds\n", time_spent_quick_sort);
        free(quick_array);
    } else {
        fprintf(stderr, "Memory allocation failed for quick array!\n");
    }
    
    free(data_array);
    return EXIT_SUCCESS;
}

void fill_array(int *arr, int size) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Fill array with random integers
    }
}

double calculate_mean(int *arr, int size) {
    long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

double calculate_variance(int *arr, int size, double mean) {
    double sum_squared_diff = 0;
    for (int i = 0; i < size; i++) {
        sum_squared_diff += pow(arr[i] - mean, 2);
    }
    return sum_squared_diff / size;
}

double calculate_standard_deviation(double variance) {
    return sqrt(variance);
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
        int pivot_idx = partition(arr, low, high);
        quick_sort(arr, low, pivot_idx - 1);
        quick_sort(arr, pivot_idx + 1, high);
    }
}

int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}