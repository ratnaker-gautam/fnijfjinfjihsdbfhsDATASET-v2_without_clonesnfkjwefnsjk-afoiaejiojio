//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Declare the array
int arr[MAX_SIZE];

// Declare the comparison function
int cmp(const void* a, const void* b) {
    return *(int*)a - *(int*)b;
}

// Generate a random array
void generate_array() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Print the array
void print_array() {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Sort the array
void sort_array() {
    qsort(arr, MAX_SIZE, sizeof(int), cmp);
}

// Main function
int main() {
    // Generate a random array
    generate_array();

    // Print the unsorted array
    printf("Unsorted array: ");
    print_array();

    // Sort the array
    sort_array();

    // Print the sorted array
    printf("Sorted array: ");
    print_array();

    return 0;
}