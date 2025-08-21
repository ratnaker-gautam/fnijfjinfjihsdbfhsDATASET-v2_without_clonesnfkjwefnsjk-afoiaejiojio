//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Bubble Sort Algorithm
void bubbleSort(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Merge Function
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));
    
    for(i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for(j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0; 
    j = 0; 
    k = l; 
    
    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Merge Sort Algorithm
void mergeSort(int arr[], int l, int r) {
    if(l < r) {
        int m = l + (r - l) / 2;

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

// Quick Sort Function
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Function to generate random numbers
void generateRandomNumbers(int arr[], int size) {
    srand(time(0));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

int main() {
    int arr[SIZE];
    generateRandomNumbers(arr, SIZE);

    printf("Original array:\n");
    printArray(arr, SIZE);

    // Bubble Sort
    int arrBubble[SIZE];
    for(int i = 0; i < SIZE; i++) arrBubble[i] = arr[i]; // Copy original array
    bubbleSort(arrBubble, SIZE);
    printf("Sorted array using Bubble Sort:\n");
    printArray(arrBubble, SIZE);

    // Merge Sort
    int arrMerge[SIZE];
    for(int i = 0; i < SIZE; i++) arrMerge[i] = arr[i]; // Copy original array
    mergeSort(arrMerge, 0, SIZE - 1);
    printf("Sorted array using Merge Sort:\n");
    printArray(arrMerge, SIZE);

    // Quick Sort
    int arrQuick[SIZE];
    for(int i = 0; i < SIZE; i++) arrQuick[i] = arr[i]; // Copy original array
    quickSort(arrQuick, 0, SIZE - 1);
    printf("Sorted array using Quick Sort:\n");
    printArray(arrQuick, SIZE);

    return 0;
}