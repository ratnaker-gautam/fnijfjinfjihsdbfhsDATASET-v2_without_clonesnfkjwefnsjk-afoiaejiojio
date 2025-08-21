//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Function to perform linear search
int linear_search(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;  // Target found, return its index
        }
    }
    return -1;  // Target not found
}

// Function to perform binary search
int binary_search(int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;  // Target found, return its index
        }
        if (arr[mid] < target) {
            low = mid + 1;  // Search in the right half
        } else {
            high = mid - 1;  // Search in the left half
        }
    }
    return -1;  // Target not found
}

// Function to generate random numbers
void generate_random_numbers(int arr[], int size) {
    srand(time(NULL));  // Seed the random number generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000;  // Generate numbers between 0 and 9999
    }
}

// Function to sort the array (Bubble Sort for demonstration)
void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Main function
int main() {
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    // Generate random numbers
    generate_random_numbers(arr, size);

    // Sort the array for binary search
    bubble_sort(arr, size);

    // Analysis of the search algorithms
    int target;
    printf("Enter a number to search for (0 to 9999): ");
    scanf("%d", &target);

    // Perform Linear Search
    clock_t start_time = clock();
    int linear_result = linear_search(arr, size, target);
    clock_t end_time = clock();
    double linear_duration = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Perform Binary Search
    start_time = clock();
    int binary_result = binary_search(arr, size, target);
    end_time = clock();
    double binary_duration = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Reporting Results
    if (linear_result != -1) {
        printf("Linear Search: Element found at index %d\n", linear_result);
    } else {
        printf("Linear Search: Element not found\n");
    }
    printf("Linear Search Duration: %.6f seconds\n", linear_duration);

    if (binary_result != -1) {
        printf("Binary Search: Element found at index %d\n", binary_result);
    } else {
        printf("Binary Search: Element not found\n");
    }
    printf("Binary Search Duration: %.6f seconds\n", binary_duration);

    // Statistical Reporting
    printf("\n--- Search Algorithm Performance Analysis ---\n");
    printf("Search Target: %d\n", target);
    printf("Array Size: %d\n", size);
    printf("Linear Search Time: %.6f seconds\n", linear_duration);
    printf("Binary Search Time: %.6f seconds\n", binary_duration);

    return 0;
}