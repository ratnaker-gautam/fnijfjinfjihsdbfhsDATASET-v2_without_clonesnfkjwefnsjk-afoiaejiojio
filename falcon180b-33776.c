//Falcon-180B DATASET v1.0 Category: Sorting ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} element;

// Function to swap two elements in the array
void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array into two halves
int partition(element* arr, int low, int high) {
    int pivot = arr[high].data;
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].data < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Function to sort the array using quicksort
void quicksort(element* arr, int low, int high) {
    if (low < high) {
        int partitionIndex = partition(arr, low, high);
        quicksort(arr, low, partitionIndex - 1);
        quicksort(arr, partitionIndex + 1, high);
    }
}

// Function to generate a random array of integers
void generateArray(element* arr) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 100;
        arr[i].index = i;
    }
}

// Function to print the array
void printArray(element* arr) {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int main() {
    element arr[MAX_SIZE];
    generateArray(arr);
    printf("Unsorted array:\n");
    printArray(arr);
    quicksort(arr, 0, MAX_SIZE - 1);
    printf("Sorted array:\n");
    printArray(arr);
    return 0;
}