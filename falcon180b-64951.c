//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define N 10

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using Bubble Sort
void bubbleSort(int arr[]) {
    int i, j;
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to print the sorted array
void printArray(int arr[]) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[N];

    // Initialize the array with random numbers
    srand(time(NULL));
    int randNum;
    for (int i = 0; i < N; i++) {
        randNum = rand() % 100;
        arr[i] = randNum;
    }

    // Print the unsorted array
    printf("Unsorted Array:\n");
    printArray(arr);

    // Sort the array using Bubble Sort
    bubbleSort(arr);

    // Print the sorted array
    printf("Sorted Array:\n");
    printArray(arr);

    return 0;
}