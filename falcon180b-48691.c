//Falcon-180B DATASET v1.0 Category: Sorting ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements that can be sorted
#define MAX_ELEMENTS 1000

// Define the structure of an element
typedef struct element {
    int value;
    int index;
} Element;

// Function to swap two elements
void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array around a pivot element
int partition(Element *array, int low, int high, int pivot) {
    Element temp = array[pivot];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (array[j].value < temp.value) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return i + 1;
}

// Function to perform quicksort on the array
void quicksort(Element *array, int low, int high) {
    if (low < high) {
        int pivot = partition(array, low, high, (low + high) / 2);
        quicksort(array, low, pivot - 1);
        quicksort(array, pivot + 1, high);
    }
}

// Function to print the sorted array
void print_array(Element *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].value);
    }
    printf("\n");
}

// Main function to generate a random array and sort it using quicksort
int main() {
    srand(time(0));
    Element array[MAX_ELEMENTS];
    int size = rand() % MAX_ELEMENTS + 1;
    for (int i = 0; i < size; i++) {
        array[i].value = rand() % 100;
        array[i].index = i;
    }
    quicksort(array, 0, size - 1);
    printf("Unsorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].value);
    }
    printf("\n");
    printf("Sorted array:\n");
    print_array(array, size);
    return 0;
}