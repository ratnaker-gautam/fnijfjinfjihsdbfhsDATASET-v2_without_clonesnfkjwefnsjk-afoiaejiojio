//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];  
    int i = (low - 1); 

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;    
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (arr[j] > arr[j+1])
                swap(&arr[j], &arr[j+1]);
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100; 
}

int main() {
    srand(time(0)); 
    int n = 20; 
    int arr[n];
    
    generateRandomArray(arr, n);
    
    printf("Original array:\n");
    printArray(arr, n);
    
    int choice;
    
    printf("Choose sorting algorithm:\n1. Quick Sort\n2. Bubble Sort\n3. Selection Sort\n4. Insertion Sort\n");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            quickSort(arr, 0, n-1);
            printf("Sorted array using Quick Sort:\n");
            break;
        case 2:
            bubbleSort(arr, n);
            printf("Sorted array using Bubble Sort:\n");
            break;
        case 3:
            selectionSort(arr, n);
            printf("Sorted array using Selection Sort:\n");
            break;
        case 4:
            insertionSort(arr, n);
            printf("Sorted array using Insertion Sort:\n");
            break;
        default:
            printf("Invalid choice!\n");
            return 1;
    }
    
    printArray(arr, n);
    return 0;
}