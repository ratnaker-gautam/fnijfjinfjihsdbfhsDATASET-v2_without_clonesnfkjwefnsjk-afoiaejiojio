//Falcon-180B DATASET v1.0 Category: Sorting ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000 // Maximum number of elements in the array

// Function to swap two elements in an array
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array and return the pivot index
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

// Function to perform quick sort on the array
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Function to generate a random integer between min and max (inclusive)
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random array of integers with size n
void generateArray(int arr[], int n) {
    srand(time(NULL)); // Seed the random number generator with the current time

    for (int i = 0; i < n; i++) {
        arr[i] = randInt(1, 100); // Generate a random integer between 1 and 100 (inclusive)
    }
}

// Function to print the array elements
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE]; // Declare an array of maximum size 1000

    int n = randInt(1, SIZE); // Generate a random array size between 1 and 1000 (inclusive)

    generateArray(arr, n); // Fill the array with random integers

    printf("Original array:\n");
    printArray(arr, n);

    quickSort(arr, 0, n - 1); // Sort the array using quick sort

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}