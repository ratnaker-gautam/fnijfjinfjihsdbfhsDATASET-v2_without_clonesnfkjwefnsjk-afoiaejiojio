//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

void printArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);
void insertionSort(int arr[], int size);

int main() {
    int array[SIZE];
    int choice;
    srand(time(0));

    // Filling the array with random integers
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100; // Values between 0 and 99
    }

    printf("Original Array:\n");
    printArray(array, SIZE);

    printf("\nChoose a sorting algorithm:\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("Enter your choice (1/2/3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("\nSorting using Bubble Sort...\n");
            bubbleSort(array, SIZE);
            break;
        case 2:
            printf("\nSorting using Selection Sort...\n");
            selectionSort(array, SIZE);
            break;
        case 3:
            printf("\nSorting using Insertion Sort...\n");
            insertionSort(array, SIZE);
            break;
        default:
            printf("\nInvalid choice! Exiting program...\n");
            return 1;
    }

    printf("\nSorted Array:\n");
    printArray(array, SIZE);
    return 0;
}

void printArray(int arr[], int size) {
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
        // Swap arr[minIndex] and arr[i]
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