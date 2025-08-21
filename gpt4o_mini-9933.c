//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Function to print an array
void printArray(int arr[], int size) {
    printf("Shockingly, here is the array: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform Bubble Sort on an array
void bubbleSort(int arr[], int n) {
    int temp;
    printf("Hold on tight! Bubble sort is about to start...\n");
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap if the element found is greater
                printf("Swapping %d and %d!\n", arr[j], arr[j + 1]);
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        printf("After pass %d, the array is looking like this: \n", i + 1);
        printArray(arr, n);
    }
    printf("Bubble sort completed, here's the final sorted array: \n");
    printArray(arr, n);
}

// Function to perform Selection Sort on an array
void selectionSort(int arr[], int n) {
    int minIndex, temp;
    printf("Buckle up! Selection sort is about to take off...\n");
    for (int i = 0; i < n - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        // Swap the found minimum element with the first element
        if (minIndex != i) {
            printf("Selecting minimum %d and swapping with %d!\n", arr[minIndex], arr[i]);
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
        printf("Array after selecting for position %d: \n", i);
        printArray(arr, n);
    }
    printf("Selection sort completed, behold the sorted array: \n");
    printArray(arr, n);
}

// Function to perform Insertion Sort on an array
void insertionSort(int arr[], int n) {
    int key, j;
    printf("Get ready! Insertion sort is about to begin...\n");
    for (int i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            printf("Shuffling %d to the right!\n", arr[j]);
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
        printf("Inserting %d in the right place!\n", key);
        printArray(arr, n);
    }
    printf("Insertion sort completed, check out the sorted array: \n");
    printArray(arr, n);
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Welcome to the sorting show!\n");
    printf("The original array is:\n");
    printArray(arr, n);
    
    // Performing Bubble Sort
    bubbleSort(arr, n);
    printf("\nNow, let's see how our array survived bubble sort!\n");
    
    // Resetting the array for next sort
    int arr2[] = {64, 34, 25, 12, 22, 11, 90};
    printf("\nStarting Selection Sort...\n");
    selectionSort(arr2, n);

    // Resetting the array for next sort
    int arr3[] = {64, 34, 25, 12, 22, 11, 90};
    printf("\nHold tight! Insertion Sort is on the way...\n");
    insertionSort(arr3, n);

    printf("\nSorting extravaganza complete! What a ride!\n");
    return 0;
}