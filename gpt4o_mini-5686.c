//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000

// Function prototypes
void bubbleSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
void mergeSort(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);
void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
double benchmarkSorting(void (*sortFunc)(int[], int), int arr[], int size);
void copyArray(int source[], int destination[], int size);

int main() {
    srand(time(NULL)); // Initialize random seed

    int arr[MAX_SIZE];
    int arraysToSort[] = {100, 500, 1000, 5000, 10000};
    int numSizes = sizeof(arraysToSort) / sizeof(arraysToSort[0]);

    printf("Benchmarking sorting algorithms:\n");
    printf("Size\tBubble Sort (s)\tQuick Sort (s)\tMerge Sort (s)\n");

    for (int i = 0; i < numSizes; i++) {
        int size = arraysToSort[i];
        generateRandomArray(arr, size);

        // Benchmark Bubble Sort
        int bubbleArray[MAX_SIZE];
        copyArray(arr, bubbleArray, size);
        double bubbleTime = benchmarkSorting(bubbleSort, bubbleArray, size);

        // Benchmark Quick Sort
        int quickArray[MAX_SIZE];
        copyArray(arr, quickArray, size);
        double quickTime = benchmarkSorting(quickSort, quickArray, size);

        // Benchmark Merge Sort
        int mergeArray[MAX_SIZE];
        copyArray(arr, mergeArray, size);
        double mergeTime = benchmarkSorting(mergeSort, mergeArray, size);

        printf("%d\t%.6f\t%.6f\t%.6f\n", size, bubbleTime, quickTime, mergeTime);
    }

    return 0;
}

// Bubble Sort implementation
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

// Quick Sort implementation
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pivotIndex = i + 1;

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

// Merge Sort implementation
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];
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
}

// Function to generate an array of random integers
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Function to copy arrays
void copyArray(int source[], int destination[], int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

// Function to benchmark sorting functions
double benchmarkSorting(void (*sortFunc)(int[], int), int arr[], int size) {
    clock_t start, end;
    start = clock();
    sortFunc(arr, size);
    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}