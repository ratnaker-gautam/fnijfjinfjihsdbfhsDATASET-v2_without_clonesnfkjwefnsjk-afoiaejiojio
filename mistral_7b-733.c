//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

void bubbleSort(int arr[], int n);
void selectionSort(int arr[], int n);
void insertionSort(int arr[], int n);

int main() {
    int arr[SIZE], i;
    int sortingAlgorithms[3] = {1, 2, 3}; // 0: bubble, 1: selection, 2: insertion

    printf("Array elements before sorting:\n");
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");

    clock_t start, end;
    double time_spent;

    for (i = 0; i < 3; i++) {
        start = clock();
        switch (sortingAlgorithms[i]) {
            case 0:
                bubbleSort(arr, SIZE);
                break;
            case 1:
                selectionSort(arr, SIZE);
                break;
            case 2:
                insertionSort(arr, SIZE);
                break;
        }
        end = clock();
        time_spent = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Time taken by sorting algorithm %d: %.10fs\n", i + 1, time_spent);
    }

    printf("Array elements after sorting:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int arr[], int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}