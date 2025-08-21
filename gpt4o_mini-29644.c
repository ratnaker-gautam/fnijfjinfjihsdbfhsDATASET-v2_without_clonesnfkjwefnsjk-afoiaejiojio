//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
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

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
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
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

double timeSorting(void (*sortFunc)(int[], int), int arr[], int n) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

void printResults(const char* algorithm, double time) {
    printf("%s took %.6f seconds\n", algorithm, time);
}

int main() {
    srand(time(NULL));
    
    int originalArray[ARRAY_SIZE];
    generateRandomArray(originalArray, ARRAY_SIZE);
    
    int arrayToSort[ARRAY_SIZE];

    // Bubble Sort Benchmark
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arrayToSort[i] = originalArray[i];
    }
    double bubbleTime = timeSorting(bubbleSort, arrayToSort, ARRAY_SIZE);
    printResults("Bubble Sort", bubbleTime);

    // Insertion Sort Benchmark
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arrayToSort[i] = originalArray[i];
    }
    double insertionTime = timeSorting(insertionSort, arrayToSort, ARRAY_SIZE);
    printResults("Insertion Sort", insertionTime);

    // Quick Sort Benchmark
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arrayToSort[i] = originalArray[i];
    }
    double quickTime = timeSorting(quickSort, arrayToSort, ARRAY_SIZE);
    printResults("Quick Sort", quickTime);

    return 0;
}