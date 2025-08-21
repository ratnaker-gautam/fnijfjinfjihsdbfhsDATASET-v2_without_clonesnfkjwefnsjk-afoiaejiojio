//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

// Function to calculate the sum of all elements in an array
long long sum(int arr[], int size) {
    long long result = 0;
    for (int i = 0; i < size; i++) {
        result += arr[i];
    }
    return result;
}

// Function to fill an array with random integers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int arr1[SIZE], arr2[SIZE];
    int i;

    // Fill both arrays with random integers
    fill_array(arr1, SIZE);
    fill_array(arr2, SIZE);

    // Calculate the sum of both arrays
    long long sum1 = sum(arr1, SIZE);
    long long sum2 = sum(arr2, SIZE);

    // Merge the two arrays and calculate the sum
    int merged_arr[2 * SIZE];
    int j = 0;
    for (i = 0; i < SIZE; i++) {
        if (arr1[i] <= arr2[i]) {
            merged_arr[j++] = arr1[i];
        } else {
            merged_arr[j++] = arr2[i];
        }
    }
    long long merged_sum = sum(merged_arr, 2 * SIZE);

    // Print the results
    printf("Sum of arr1: %lld\n", sum1);
    printf("Sum of arr2: %lld\n", sum2);
    printf("Sum of merged array: %lld\n", merged_sum);

    return 0;
}