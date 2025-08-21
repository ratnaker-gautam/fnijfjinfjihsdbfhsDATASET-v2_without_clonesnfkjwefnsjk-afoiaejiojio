//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Structure to hold a single element of the array
typedef struct {
    int value;
    char name[20];
} element_t;

// Function to sort the array using quicksort
void quicksort(element_t arr[], int low, int high) {
    // Base case: if the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two parts: elements less than and greater than the pivot
    int pivot = partition(arr, low, high);

    // Recursively sort the two parts of the array
    quicksort(arr, low, pivot-1);
    quicksort(arr, pivot+1, high);
}

// Function to partition the array around a given element
int partition(element_t arr[], int low, int high) {
    int pivot = arr[low].value;
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j].value < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[low], &arr[i - 1]);
    return i - 1;
}

// Function to swap two elements in the array
void swap(element_t *a, element_t *b) {
    element_t temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    // Initialize an array of 100 element_t structures
    element_t arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].value = i % 10;
        strcpy(arr[i].name, "Element #");
        strcat(arr[i].name, (i % 10) + 1);
    }

    // Sort the array using quicksort
    clock_t start = clock();
    quicksort(arr, 0, ARRAY_SIZE - 1);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Sorting took %f seconds\n", time_taken);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d: %s\n", arr[i].value, arr[i].name);
    }

    return 0;
}