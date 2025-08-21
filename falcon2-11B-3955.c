//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array using Bubble Sort
void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

// Function to sort an array using Selection Sort
void selectionSort(int arr[], int n) {
    int i, j, min_idx;
    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(&arr[min_idx], &arr[i]);
    }
}

// Function to sort an array using Insertion Sort
void insertionSort(int arr[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i-1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
}

int main() {
    int n = 100000;
    int arr[n];
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000000;
    }

    // Bubble Sort
    clock_t start, end;
    start = clock();
    bubbleSort(arr, n);
    end = clock();
    double time_bubble_sort = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken by Bubble Sort: %f seconds\n", time_bubble_sort);

    // Selection Sort
    start = clock();
    selectionSort(arr, n);
    end = clock();
    double time_selection_sort = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken by Selection Sort: %f seconds\n", time_selection_sort);

    // Insertion Sort
    start = clock();
    insertionSort(arr, n);
    end = clock();
    double time_insertion_sort = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken by Insertion Sort: %f seconds\n", time_insertion_sort);

    return 0;
}