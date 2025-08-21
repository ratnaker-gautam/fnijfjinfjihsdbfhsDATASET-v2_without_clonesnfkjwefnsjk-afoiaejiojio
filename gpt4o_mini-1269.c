//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0; 
    j = 0; 
    k = left; 
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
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

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void benchmarkSortingAlgorithms() {
    int arr[ARRAY_SIZE];
    
    // Bubble Sort Benchmark
    generateRandomArray(arr, ARRAY_SIZE);
    clock_t start = clock();
    bubbleSort(arr, ARRAY_SIZE);
    clock_t end = clock();
    printf("Bubble Sort Time: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Merge Sort Benchmark
    generateRandomArray(arr, ARRAY_SIZE);
    start = clock();
    mergeSort(arr, 0, ARRAY_SIZE - 1);
    end = clock();
    printf("Merge Sort Time: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Quick Sort Benchmark
    generateRandomArray(arr, ARRAY_SIZE);
    start = clock();
    quickSort(arr, 0, ARRAY_SIZE - 1);
    end = clock();
    printf("Quick Sort Time: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
}

int main() {
    srand(time(0)); // Seed random number generator
    benchmarkSortingAlgorithms();
    return 0;
}