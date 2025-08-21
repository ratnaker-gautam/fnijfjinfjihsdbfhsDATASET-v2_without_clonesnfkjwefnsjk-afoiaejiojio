//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Function Declarations */
void generateRandomArray(int *array, int size);
void printArray(int *array, int size);
void bubbleSort(int *array, int size);
void selectionSort(int *array, int size);
void insertionSort(int *array, int size);
void quickSort(int *array, int low, int high);
int partition(int *array, int low, int high);
void mergeSort(int *array, int left, int right);
void merge(int *array, int left, int mid, int right);
void compareSortingAlgorithms(int *array, int size);

/* Main Driver Function */
int main() {
    int size = 100;  
    int *array = (int *)malloc(size * sizeof(int));
    
    if (array == NULL) {
        printf("Memory allocation failed!\n");
        return -1;
    }

    // Generate a random array
    generateRandomArray(array, size);
    
    // Print original array
    printf("Original Array:\n");
    printArray(array, size);
    
    // Compare Sorting Algorithms
    compareSortingAlgorithms(array, size);
    
    free(array); // Free allocated memory
    return 0;
}

/* Function to generate an array with random integers */
void generateRandomArray(int *array, int size) {
    srand(time(0));  
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Random numbers from 0 to 999
    }
}

/* Function to print the array */
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

/* Bubble Sort Algorithm */
void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

/* Selection Sort Algorithm */
void selectionSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        // Swap
        int temp = array[i];
        array[i] = array[minIndex];
        array[minIndex] = temp;
    }
}

/* Insertion Sort Algorithm */
void insertionSort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

/* Quick Sort Algorithm */
void quickSort(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int partition(int *array, int low, int high) {
    int pivot = array[high];  
    int i = (low - 1);  
    for (int j = low; j < high; j++) {
        if (array[j] < pivot) {
            i++;  
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;
    return (i + 1);
}

/* Merge Sort Algorithm */
void mergeSort(int *array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(array, left, mid);
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];

    i = 0; j = 0; k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }

    free(L); 
    free(R);
}

/* Function to compare sorting algorithms */
void compareSortingAlgorithms(int *array, int size) {
    int *copyArray;
    clock_t start, end;
    double duration;

    // Bubble Sort
    copyArray = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) copyArray[i] = array[i];
    start = clock();
    bubbleSort(copyArray, size);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Bubble Sort Duration: %f seconds\n", duration);
    free(copyArray);

    // Selection Sort
    copyArray = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) copyArray[i] = array[i];
    start = clock();
    selectionSort(copyArray, size);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Selection Sort Duration: %f seconds\n", duration);
    free(copyArray);

    // Insertion Sort
    copyArray = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) copyArray[i] = array[i];
    start = clock();
    insertionSort(copyArray, size);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Insertion Sort Duration: %f seconds\n", duration);
    free(copyArray);

    // Quick Sort
    copyArray = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) copyArray[i] = array[i];
    start = clock();
    quickSort(copyArray, 0, size - 1);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Quick Sort Duration: %f seconds\n", duration);
    free(copyArray);

    // Merge Sort
    copyArray = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) copyArray[i] = array[i];
    start = clock();
    mergeSort(copyArray, 0, size - 1);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Merge Sort Duration: %f seconds\n", duration);
    free(copyArray);
}