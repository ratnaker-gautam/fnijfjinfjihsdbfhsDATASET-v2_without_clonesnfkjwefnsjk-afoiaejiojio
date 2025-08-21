//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100000

// Function to calculate the sum of all elements in an array
int sum_array(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr1[SIZE], arr2[SIZE];

    // Fill arrays with random numbers
    fill_array(arr1, SIZE);
    fill_array(arr2, SIZE);

    // Calculate sum of elements in arrays
    int sum1 = sum_array(arr1, SIZE);
    int sum2 = sum_array(arr2, SIZE);

    // Print arrays and their sums
    printf("Array 1: ");
    print_array(arr1, SIZE);
    printf("Sum: %d\n", sum1);

    printf("Array 2: ");
    print_array(arr2, SIZE);
    printf("Sum: %d\n", sum2);

    return 0;
}