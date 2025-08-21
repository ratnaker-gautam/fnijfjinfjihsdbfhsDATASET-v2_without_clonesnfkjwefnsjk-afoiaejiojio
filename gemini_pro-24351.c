//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Statistical functions
double mean(int *arr, int n);
double standard_deviation(int *arr, int n);

// Memory management functions
void allocate_arr(int **arr, int n);
void reallocate_arr(int **arr, int n, int new_size);
void free_arr(int **arr);

int main() {
    // Initialize an array of size 10
    int *arr;
    allocate_arr(&arr, 10);

    // Fill the array with random values
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
    }

    // Calculate the mean and standard deviation
    double mean_value = mean(arr, 10);
    double std_dev = standard_deviation(arr, 10);

    // Print the statistics
    printf("Mean: %.2f\n", mean_value);
    printf("Standard deviation: %.2f\n", std_dev);

    // Reallocate the array to size 20
    reallocate_arr(&arr, 10, 20);

    // Fill the new elements with random values
    for (int i = 10; i < 20; i++) {
        arr[i] = rand() % 100;
    }

    // Recalculate the mean and standard deviation
    mean_value = mean(arr, 20);
    std_dev = standard_deviation(arr, 20);

    // Print the new statistics
    printf("Mean: %.2f\n", mean_value);
    printf("Standard deviation: %.2f\n", std_dev);

    // Free the allocated memory
    free_arr(&arr);

    return 0;
}

// Statistical functions
double mean(int *arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double standard_deviation(int *arr, int n) {
    double mean_value = mean(arr, n);
    double sum_of_squares = 0;
    for (int i = 0; i < n; i++) {
        sum_of_squares += (arr[i] - mean_value) * (arr[i] - mean_value);
    }
    return sqrt(sum_of_squares / (n - 1));
}

// Memory management functions
void allocate_arr(int **arr, int n) {
    *arr = (int *)malloc(n * sizeof(int));
    if (*arr == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
}

void reallocate_arr(int **arr, int n, int new_size) {
    *arr = (int *)realloc(*arr, new_size * sizeof(int));
    if (*arr == NULL) {
        printf("Memory reallocation failed!\n");
        exit(1);
    }
}

void free_arr(int **arr) {
    if (*arr != NULL) {
        free(*arr);
        *arr = NULL;
    }
}