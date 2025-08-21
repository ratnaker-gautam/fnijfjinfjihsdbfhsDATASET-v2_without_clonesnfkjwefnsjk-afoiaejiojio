//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bubble sort
void bubble_sort(int arr[], int size) {
    int swapped;
    do {
        swapped = 0;
        for (int i = 0; i < size - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                swapped = 1;
            }
        }
    } while (swapped);
}

int main() {
    srand(time(NULL));

    // Initialize an array with random values
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print the unsorted array
    printf("Unsorted Array:\n");
    print_array(arr, MAX_SIZE);

    // Sort the array using bubble sort
    bubble_sort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted Array:\n");
    print_array(arr, MAX_SIZE);

    return 0;
}