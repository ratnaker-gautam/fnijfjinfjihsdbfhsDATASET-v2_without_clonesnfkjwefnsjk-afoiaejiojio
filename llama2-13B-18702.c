//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// Structure to hold the data to be sorted
typedef struct {
    int id;
    double value;
} data_t;

// Function to generate random data
void generate_random_data(data_t *array, int size) {
    int i;
    for (i = 0; i < size; i++) {
        array[i].id = i + 1;
        array[i].value = (double)rand() / RAND_MAX;
    }
}

// Function to sort the data using quicksort
void sort_data(data_t *array, int left, int right) {
    int i, j, pivot, temp;

    // Partition the array into three parts:
    //   - Small elements less than the pivot
    //   - Medium elements equal to the pivot
    //   - Large elements greater than the pivot

    pivot = partition(array, left, right);

    // Recursively sort the left and right parts
    if (left < pivot) {
        sort_data(array, left, pivot - 1);
    }

    if (pivot < right) {
        sort_data(array, pivot + 1, right);
    }
}

// Partition function to divide the array into three parts
int partition(data_t *array, int left, int right) {
    int pivot = array[right].value;
    int i = left - 1;

    for (int j = left; j <= right - 1; j++) {
        if (array[j].value < pivot) {
            i++;
            swap(array, i, j);
        }
    }

    swap(array, i + 1, right);
    return i + 1;
}

// Swap function to exchange two elements in the array
void swap(data_t *array, int i, int j) {
    data_t temp = array[i];
    array[i] = array[j];
    array[j] = temp;
}

int main() {
    srand(time(NULL));

    // Create an array of 100 elements
    data_t array[MAX_ARRAY_SIZE];

    // Generate random data
    generate_random_data(array, MAX_ARRAY_SIZE);

    // Sort the data using quicksort
    sort_data(array, 0, MAX_ARRAY_SIZE - 1);

    // Print the sorted array
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d: %f\n", array[i].id, array[i].value);
    }

    return 0;
}