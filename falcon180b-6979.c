//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

// Function to initialize the array with random integers
void init_array(int arr[], int n) {
    srand(time(0)); // Seed the random number generator with current time
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 2000 - 1000; // Generate random numbers in range [-1000, 1000]
    }
}

// Function to print the array
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort
void bucket_sort(int arr[], int n) {
    int max_val = arr[0]; // Initialize max_val with first element of array
    int min_val = arr[0]; // Initialize min_val with first element of array

    // Find the maximum and minimum values in the array
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }

    // Calculate the bucket size
    int bucket_size = (max_val - min_val) / n + 1;

    // Create n empty buckets
    int buckets[n];

    // Fill the buckets with elements from the array
    for (int i = 0; i < n; i++) {
        buckets[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        int bucket_index = (arr[i] - min_val) / bucket_size;
        buckets[bucket_index]++;
    }

    // Fill the array with elements from the buckets
    int j = 0;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < buckets[i]; k++) {
            arr[j++] = i * bucket_size + min_val;
        }
    }
}

// Main function
int main() {
    int arr[SIZE];
    int n = SIZE;

    // Initialize the array with random integers
    init_array(arr, n);

    // Print the unsorted array
    printf("Unsorted array:\n");
    print_array(arr, n);

    // Perform bucket sort
    bucket_sort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    print_array(arr, n);

    return 0;
}