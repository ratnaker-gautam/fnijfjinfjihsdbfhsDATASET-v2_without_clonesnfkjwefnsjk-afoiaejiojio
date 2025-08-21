//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int *arr, int n) {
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

void selectionSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

void insertionSort(int *arr, int n) {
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

void generateRandomArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;  // Random numbers between 0 and 9999
    }
}

void benchmarkSortingAlgorithm(void (*sortFunc)(int *, int), int *arr, int n, const char *name) {
    int *tempArray = malloc(n * sizeof(int));
    if (tempArray == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < n; i++) {
        tempArray[i] = arr[i];
    }

    clock_t start = clock();
    sortFunc(tempArray, n);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s took %f seconds\n", name, time_taken);

    free(tempArray);
}

int main() {
    int n = 1000;  // Size of the array to sort
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        perror("Failed to allocate memory for array");
        return EXIT_FAILURE;
    }

    srand(time(NULL));
    generateRandomArray(arr, n);

    printf("Benchmarking sorting algorithms with %d elements...\n", n);
    
    benchmarkSortingAlgorithm(bubbleSort, arr, n, "Bubble Sort");
    benchmarkSortingAlgorithm(selectionSort, arr, n, "Selection Sort");
    benchmarkSortingAlgorithm(insertionSort, arr, n, "Insertion Sort");
    
    free(arr);
    return EXIT_SUCCESS;
}