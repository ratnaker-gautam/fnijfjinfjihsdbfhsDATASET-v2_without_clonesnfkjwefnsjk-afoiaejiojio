//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100

// Define a struct to represent a data point
struct data {
    int x;
    int y;
};

// Function to generate random data points
void generate_data(struct data *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        arr[i].x = rand() % 100;
        arr[i].y = rand() % 100;
    }
}

// Function to sort the data points using quicksort
void sort_data(struct data *arr, int n) {
    int i, j, pivot;
    for (i = 0; i < n - 1; i++) {
        // Find the pivot element
        pivot = arr[i].x;
        // Partition the array
        for (j = i + 1; j < n; j++) {
            if (arr[j].x < pivot) {
                // Swap the element with the pivot
                swap(&arr[i], &arr[j]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = N;
    struct data arr[N];
    generate_data(arr, n);
    sort_data(arr, n);
    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d, %d\n", arr[i].x, arr[i].y);
    }
    return 0;
}

// Utility function to swap two elements
void swap(struct data *a, struct data *b) {
    struct data temp = *a;
    *a = *b;
    *b = temp;
}