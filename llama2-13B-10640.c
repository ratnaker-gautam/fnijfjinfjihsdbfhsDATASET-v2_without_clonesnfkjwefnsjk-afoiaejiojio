//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent our sortable items
struct sortable {
    int value;
    char name[20];
};

// Define a function to compare two sortable items
int compare(const void *a, const void *b) {
    struct sortable *aa = a;
    struct sortable *bb = b;

    if (aa->value < bb->value) {
        return -1;
    } else if (aa->value > bb->value) {
        return 1;
    } else {
        // If the values are equal, compare the names
        return strcmp(aa->name, bb->name);
    }
}

// Define the sorting function
void sort(struct sortable *array, int numElements) {
    // Use the quicksort algorithm to sort the array
    quicksort(array, 0, numElements - 1);
}

// Define the quicksort function
void quicksort(struct sortable *array, int low, int high) {
    // If the array has only one element, return
    if (low >= high) return;

    // Partition the array around the middle element
    int pivot = partition(array, low, high);

    // Recursively sort the left and right parts of the array
    quicksort(array, low, pivot - 1);
    quicksort(array, pivot + 1, high);
}

// Define the partition function
int partition(struct sortable *array, int low, int high) {
    // Choose a random element from the array as the pivot
    int pivot = array[low].value;

    // Move elements less than the pivot to the left, and elements greater than the pivot to the right
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (array[j].value < pivot) {
            i++;
            swap(array, i, j);
        }
    }

    // Move the pivot to its final position
    swap(array, low, i - 1);

    return i - 1;
}

// Define the swap function
void swap(struct sortable *array, int i, int j) {
    struct sortable temp = array[i];
    array[i] = array[j];
    array[j] = temp;
}

int main() {
    // Define an array of sortable items
    struct sortable array[5] = {
        {10, "apple"},
        {3, "banana"},
        {2, "cherry"},
        {5, "date"},
        {8, "orange"}
    };

    // Sort the array
    sort(array, sizeof(array) / sizeof(array[0]));

    // Print the sorted array
    for (int i = 0; i < sizeof(array) / sizeof(array[0]); i++) {
        printf("%d %s\n", array[i].value, array[i].name);
    }

    return 0;
}