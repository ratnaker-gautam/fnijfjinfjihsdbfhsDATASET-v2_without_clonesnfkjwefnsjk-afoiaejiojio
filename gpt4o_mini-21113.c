//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index])
                min_index = j;
        }
        swap(&arr[min_index], &arr[i]);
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

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    int arr[MAX_SIZE];
    int size = 20; // Define the size of the array
    
    generateRandomArray(arr, size);
    
    printf("Original array:\n");
    printArray(arr, size);
    
    // Bubble Sort
    int bubbleArr[MAX_SIZE];
    for (int i = 0; i < size; i++)
        bubbleArr[i] = arr[i];
    
    bubbleSort(bubbleArr, size);
    printf("Sorted array using Bubble Sort:\n");
    printArray(bubbleArr, size);
    
    // Selection Sort
    int selectionArr[MAX_SIZE];
    for (int i = 0; i < size; i++)
        selectionArr[i] = arr[i];
    
    selectionSort(selectionArr, size);
    printf("Sorted array using Selection Sort:\n");
    printArray(selectionArr, size);
    
    // Insertion Sort
    int insertionArr[MAX_SIZE];
    for (int i = 0; i < size; i++)
        insertionArr[i] = arr[i];
    
    insertionSort(insertionArr, size);
    printf("Sorted array using Insertion Sort:\n");
    printArray(insertionArr, size);
    
    return 0;
}