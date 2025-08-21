//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define RANDOM_RANGE 1000

void displayArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);
void insertionSort(int arr[], int size);
void generateRandomNumbers(int arr[], int size);
void copyArray(int source[], int dest[], int size);

enum SortType { BUBBLE, SELECTION, INSERTION };

void performSorting(int arr[], int size, enum SortType sortType) {
    switch (sortType) {
        case BUBBLE:
            bubbleSort(arr, size);
            break;
        case SELECTION:
            selectionSort(arr, size);
            break;
        case INSERTION:
            insertionSort(arr, size);
            break;
        default:
            printf("Invalid sorting type!\n");
            break;
    }
}

int main() {
    int originalArray[MAX_NUMBERS];
    int arrayToSort[MAX_NUMBERS];
    int size = sizeof(originalArray) / sizeof(originalArray[0]);
    
    // Generate random numbers
    generateRandomNumbers(originalArray, size);
    
    // Display the original array
    printf("Original Array:\n");
    displayArray(originalArray, size);
    
    // Bubble Sort
    copyArray(originalArray, arrayToSort, size);
    printf("\nSorting using Bubble Sort:\n");
    performSorting(arrayToSort, size, BUBBLE);
    displayArray(arrayToSort, size);
    
    // Selection Sort
    copyArray(originalArray, arrayToSort, size);
    printf("\nSorting using Selection Sort:\n");
    performSorting(arrayToSort, size, SELECTION);
    displayArray(arrayToSort, size);
    
    // Insertion Sort
    copyArray(originalArray, arrayToSort, size);
    printf("\nSorting using Insertion Sort:\n");
    performSorting(arrayToSort, size, INSERTION);
    displayArray(arrayToSort, size);
    
    return 0;
}

void generateRandomNumbers(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % RANDOM_RANGE;
    }
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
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

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        // Swap arr[i] and arr[minIndex]
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void copyArray(int source[], int dest[], int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = source[i];
    }
}