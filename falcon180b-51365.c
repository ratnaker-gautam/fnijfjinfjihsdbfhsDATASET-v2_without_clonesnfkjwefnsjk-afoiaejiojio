//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of each element in the array
typedef struct {
    int value;
    int index;
} Element;

// Define the function to compare two elements
int compare_elements(const void* a, const void* b) {
    Element* element_a = (Element*)a;
    Element* element_b = (Element*)b;

    if (element_a->value < element_b->value) {
        return -1;
    } else if (element_a->value > element_b->value) {
        return 1;
    } else {
        return 0;
    }
}

// Define the function to search for a value in the array
int search_array(Element* array, int size, int value) {
    qsort(array, size, sizeof(Element), compare_elements);

    for (int i = 0; i < size; i++) {
        if (array[i].value == value) {
            return array[i].index;
        }
    }

    return -1;
}

int main() {
    // Initialize the array
    Element array[MAX_SIZE];

    // Populate the array with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        array[i].value = rand() % 100;
        array[i].index = i;
    }

    // Search for a value in the array
    int value_to_search = 42;
    int index_of_value = search_array(array, MAX_SIZE, value_to_search);

    // Print the result
    if (index_of_value == -1) {
        printf("Value not found in the array.\n");
    } else {
        printf("Value found at index %d.\n", index_of_value);
    }

    return 0;
}