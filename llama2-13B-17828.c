//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers using bubble sort
void bubbleSort(int arr[], int n) {
    int i, j, flag = 1;

    // loop until flag is 0
    while (flag) {
        flag = 0;

        // loop through the array
        for (i = 0; i < n - 1; i++) {
            // compare adjacent elements
            if (arr[i] > arr[i + 1]) {
                // swap the elements
                swap(&arr[i], &arr[i + 1]);
                flag = 1;
            }
        }
    }
}

// Main function
int main() {
    int arr[5] = { 80, 56, 27, 19, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // print the unsorted array
    printf("Unsorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // sort the array using bubble sort
    bubbleSort(arr, n);

    // print the sorted array
    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}