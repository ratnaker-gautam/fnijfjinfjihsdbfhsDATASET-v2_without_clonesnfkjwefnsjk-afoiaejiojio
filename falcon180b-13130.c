//Falcon-180B DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

// Function to swap two elements
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// Function to partition the array
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Function to perform quicksort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Function to generate a random number
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    int arr[MAX];
    int i;

    // Populate the array with random numbers
    for (i = 0; i < MAX; i++) {
        arr[i] = randInt(1, 1000);
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Perform quicksort
    quickSort(arr, 0, MAX - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}