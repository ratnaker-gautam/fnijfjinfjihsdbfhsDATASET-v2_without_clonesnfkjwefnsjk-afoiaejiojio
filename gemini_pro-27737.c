//GEMINI-pro DATASET v1.0 Category: Educational ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

// Function to find the maximum element in an array
int max_element(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the minimum element in an array
int min_element(int arr[], int size) {
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to find the sum of all elements in an array
int sum_of_elements(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to find the average of all elements in an array
double average_of_elements(int arr[], int size) {
    return (double)sum_of_elements(arr, size) / size;
}

// Function to find the standard deviation of all elements in an array
double standard_deviation(int arr[], int size) {
    double mean = average_of_elements(arr, size);
    double sum_of_squared_differences = 0;
    for (int i = 0; i < size; i++) {
        sum_of_squared_differences += pow(arr[i] - mean, 2);
    }
    return sqrt(sum_of_squared_differences / (size - 1));
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate a random array
void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to test the array functions
void test_array_functions() {
    int arr[MAX_SIZE];
    int size = 10;
    generate_random_array(arr, size);
    printf("Original array:\n");
    print_array(arr, size);
    printf("Maximum element: %d\n", max_element(arr, size));
    printf("Minimum element: %d\n", min_element(arr, size));
    printf("Sum of all elements: %d\n", sum_of_elements(arr, size));
    printf("Average of all elements: %.2f\n", average_of_elements(arr, size));
    printf("Standard deviation of all elements: %.2f\n", standard_deviation(arr, size));
}

int main() {
    test_array_functions();
    return 0;
}