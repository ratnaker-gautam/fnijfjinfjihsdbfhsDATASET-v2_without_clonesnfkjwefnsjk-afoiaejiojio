//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the sum of an array of integers
int sum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the product of an array of integers
int product(int arr[], int size) {
    int product = 1;
    for (int i = 0; i < size; i++) {
        product *= arr[i];
    }
    return product;
}

// Function to calculate the average of an array of integers
double average(int arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

// Function to calculate the standard deviation of an array of integers
double standard_deviation(int arr[], int size) {
    double sum = 0;
    double mean = average(arr, size);
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sqrt(sum / size);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Sum: %d\n", sum(arr, size));
    printf("Product: %d\n", product(arr, size));
    printf("Average: %.2f\n", average(arr, size));
    printf("Standard Deviation: %.2f\n", standard_deviation(arr, size));

    return 0;
}