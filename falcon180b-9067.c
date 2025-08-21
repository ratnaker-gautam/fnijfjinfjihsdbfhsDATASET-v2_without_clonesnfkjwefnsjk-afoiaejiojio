//Falcon-180B DATASET v1.0 Category: Sorting ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

// Define a structure for each element in the array
typedef struct {
    int value;
    int index;
} element;

// Function to swap two elements in the array
void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array
int partition(element* array, int low, int high) {
    element pivot = array[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (array[j].value < pivot.value) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return i + 1;
}

// Function to quick sort the array
void quickSort(element* array, int low, int high) {
    if (low < high) {
        int pivotIndex = partition(array, low, high);
        quickSort(array, low, pivotIndex - 1);
        quickSort(array, pivotIndex + 1, high);
    }
}

// Function to generate random integers
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate an array of random integers
void generateArray(element* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i].value = randInt(1, MAX_VALUE);
        array[i].index = i;
    }
}

int main() {
    srand(time(NULL));
    element array[MAX_SIZE];
    int size = randInt(1, MAX_SIZE);
    generateArray(array, size);

    // Sort the array
    quickSort(array, 0, size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].value);
    }
    printf("\n");

    return 0;
}