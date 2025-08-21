//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the size of the array
#define SIZE 10

// Function to initialize the array
void initArray(int arr[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        arr[i] = i;
    }
}

// Function to print the array
void printArray(int arr[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using selection sort
void selectionSort(int arr[SIZE]) {
    int i, j, minIndex;
    for (i = 0; i < SIZE - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < SIZE; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[minIndex], &arr[i]);
    }
}

int main() {
    int arr[SIZE];
    initArray(arr);
    printf("Original array: ");
    printArray(arr);
    selectionSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    return 0;
}