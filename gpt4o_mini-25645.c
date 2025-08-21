//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1])
                swap(&arr[j], &arr[j + 1]);
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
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
            j--;
        }
        arr[j + 1] = key;
    }
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
}

void copyArray(int dest[], int src[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

double benchmarkSorting(void (*sortFunc)(int *, int), int arr[], int n) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int arr[ARRAY_SIZE];
    generateRandomArray(arr, ARRAY_SIZE);

    int arrCopy[ARRAY_SIZE];

    // Benchmark Bubble Sort
    copyArray(arrCopy, arr, ARRAY_SIZE);
    double bubbleTime = benchmarkSorting(bubbleSort, arrCopy, ARRAY_SIZE);
    printf("Bubble Sort time: %.6f seconds\n", bubbleTime);

    // Benchmark Selection Sort
    copyArray(arrCopy, arr, ARRAY_SIZE);
    double selectionTime = benchmarkSorting(selectionSort, arrCopy, ARRAY_SIZE);
    printf("Selection Sort time: %.6f seconds\n", selectionTime);

    // Benchmark Insertion Sort
    copyArray(arrCopy, arr, ARRAY_SIZE);
    double insertionTime = benchmarkSorting(insertionSort, arrCopy, ARRAY_SIZE);
    printf("Insertion Sort time: %.6f seconds\n", insertionTime);

    return 0;
}