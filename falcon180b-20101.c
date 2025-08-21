//Falcon-180B DATASET v1.0 Category: Sorting ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void printArray(int arr[], int size) {
    int i;
    for(i=0; i<size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void insertionSort(int arr[], int size) {
    int i, j, key;
    for(i=1; i<size; i++) {
        key = arr[i];
        j = i-1;
        while(j>=0 && arr[j]>key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int main() {
    int arr[SIZE];
    int i;

    // Fill array with random numbers
    srand(time(NULL));
    for(i=0; i<SIZE; i++)
        arr[i] = rand()%100;

    // Print unsorted array
    printf("Unsorted array:\n");
    printArray(arr, SIZE);

    // Sort array using insertion sort
    insertionSort(arr, SIZE);

    // Print sorted array
    printf("Sorted array:\n");
    printArray(arr, SIZE);

    return 0;
}