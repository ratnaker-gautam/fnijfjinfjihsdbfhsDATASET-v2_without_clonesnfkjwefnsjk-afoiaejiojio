//Falcon-180B DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for(i=0; i<size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Function to perform bubble sort
void bubbleSort(int arr[], int size) {
    int i, j;
    for(i=0; i<size-1; i++) {
        for(j=0; j<size-i-1; j++) {
            if(arr[j] > arr[j+1])
                swap(&arr[j], &arr[j+1]);
        }
    }
}

int main() {
    int arr[SIZE];
    int i;

    // Fill the array with random numbers
    srand(time(NULL));
    for(i=0; i<SIZE; i++)
        arr[i] = rand() % 100;

    // Print the unsorted array
    printf("Unsorted Array:\n");
    printArray(arr, SIZE);

    // Sort the array using bubble sort
    bubbleSort(arr, SIZE);

    // Print the sorted array
    printf("Sorted Array:\n");
    printArray(arr, SIZE);

    return 0;
}