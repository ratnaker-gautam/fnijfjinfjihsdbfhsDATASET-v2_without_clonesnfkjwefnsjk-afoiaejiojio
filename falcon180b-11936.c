//Falcon-180B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define RANDOM_SEED 42

// Function to generate random numbers
void generateRandomNumbers(int arr[], int n) {
    srand(RANDOM_SEED);
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to swap elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Function to perform quicksort
void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// Function to perform counting sort
void countingSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int count[max + 1];
    for (int i = 0; i <= max; i++) {
        count[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    int j = 0;
    for (int i = 0; i <= max; i++) {
        while (count[i] > 0) {
            arr[j] = i;
            count[i]--;
            j++;
        }
    }
}

// Function to perform radix sort
void radixSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int exp = 1;
    while (max / exp > 0) {
        countingSort(arr, n);
        exp *= 10;
    }
}

int main() {
    int arr[SIZE];
    generateRandomNumbers(arr, SIZE);

    printf("Original array:\n");
    printArray(arr, SIZE);

    printf("Sorted array using quicksort:\n");
    quicksort(arr, 0, SIZE - 1);
    printArray(arr, SIZE);

    printf("Sorted array using counting sort:\n");
    countingSort(arr, SIZE);
    printArray(arr, SIZE);

    printf("Sorted array using radix sort:\n");
    radixSort(arr, SIZE);
    printArray(arr, SIZE);

    return 0;
}