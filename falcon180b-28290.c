//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

// Function to calculate the sum of an array
void sum_array(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    printf("Sum of array: %d\n", sum);
}

// Function to calculate the product of an array
void product_array(int arr[], int size) {
    int product = 1;
    for (int i = 0; i < size; i++) {
        product *= arr[i];
    }
    printf("Product of array: %d\n", product);
}

// Function to calculate the average of an array
void average_array(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    float avg = (float)sum / size;
    printf("Average of array: %.2f\n", avg);
}

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int arr[SIZE];

    // Fill array with random numbers
    fill_array(arr, SIZE);

    // Calculate sum, product, and average
    sum_array(arr, SIZE);
    product_array(arr, SIZE);
    average_array(arr, SIZE);

    return 0;
}