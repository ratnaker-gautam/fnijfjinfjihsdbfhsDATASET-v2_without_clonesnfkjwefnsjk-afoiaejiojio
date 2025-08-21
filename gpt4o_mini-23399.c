//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void initializeArray(int *array, int size);
void printArray(int *array, int size);
void bubbleSort(int *array, int size);
void mergeSort(int *array, int left, int right);
void merge(int *array, int left, int mid, int right);
void quickSort(int *array, int low, int high);
int partition(int *array, int low, int high);

#define ARRAY_SIZE 100

int main() {
    int array[ARRAY_SIZE];

    // Seed the random number generator
    srand(time(NULL));

    // Step into the realm of initialization
    initializeArray(array, ARRAY_SIZE);
    
    printf("Unsorted array:\n");
    printArray(array, ARRAY_SIZE);

    // Let us witness the sorting saga
    printf("\nSorting using Bubble Sort:\n");
    bubbleSort(array, ARRAY_SIZE);
    printArray(array, ARRAY_SIZE);
    printf("\n");

    // Re-initialize array with random values
    initializeArray(array, ARRAY_SIZE);
    printf("Unsorted array:\n");
    printArray(array, ARRAY_SIZE);

    // Merge Sort spectacle
    printf("\nSorting using Merge Sort:\n");
    mergeSort(array, 0, ARRAY_SIZE - 1);
    printArray(array, ARRAY_SIZE);
    printf("\n");

    // Re-initialize array for Quick Sort
    initializeArray(array, ARRAY_SIZE);
    printf("Unsorted array:\n");
    printArray(array, ARRAY_SIZE);

    // Quick Sort performance
    printf("\nSorting using Quick Sort:\n");
    quickSort(array, 0, ARRAY_SIZE - 1);
    printArray(array, ARRAY_SIZE);
    printf("\n");

    return 0;
}

// Function to initialize the array with random numbers
void initializeArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 1000;  // Random numbers between 0 and 999
    }
}

// Function to print the array
void printArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Function for Bubble Sort
void bubbleSort(int *array, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function for Merge Sort
void mergeSort(int *array, int left, int right) {
    if(left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(array, left, mid);
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

// Function to merge two halves
void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temporary arrays
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    // Copy data to temp arrays
    for(i = 0; i < n1; i++)
        L[i] = array[left + i];
    for(j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];

    // Merge the temp arrays
    i = 0; 
    j = 0; 
    k = left; 
    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements of L[] if any
    while(i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }

    // Copy remaining elements of R[] if any
    while(j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }

    // Free memory
    free(L);
    free(R);
}

// Function for Quick Sort
void quickSort(int *array, int low, int high) {
    if(low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

// Function to do partition
int partition(int *array, int low, int high) {
    int pivot = array[high];  
    int i = (low - 1); 
    for(int j = low; j < high; j++) {
        if(array[j] < pivot) {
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