//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Define the maximum number of elements in the array
#define MAX_ELEMENTS 1000000

// Define the structure of each element in the array
typedef struct {
    int id;
    char name[50];
    float value;
} Element;

// Define the function to compare two elements
int compare_elements(const void *a, const void *b) {
    const Element *elem_a = (const Element *)a;
    const Element *elem_b = (const Element *)b;

    if (elem_a->id < elem_b->id) {
        return -1;
    } else if (elem_a->id > elem_b->id) {
        return 1;
    } else {
        return 0;
    }
}

// Define the function to print an element
void print_element(const Element *elem) {
    printf("ID: %d, Name: %s, Value: %.2f\n", elem->id, elem->name, elem->value);
}

// Define the function to sort the array
void sort_array(Element *array, int size) {
    qsort(array, size, sizeof(Element), compare_elements);
}

// Define the function to search for an element in the array
int search_array(Element *array, int size, int id) {
    int i;

    for (i = 0; i < size; i++) {
        if (array[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Define the main function
int main() {
    int i;
    Element array[MAX_ELEMENTS];
    int size = 0;

    // Generate some random data
    for (i = 0; i < MAX_ELEMENTS; i++) {
        array[i].id = rand() % MAX_ELEMENTS;
        strcpy(array[i].name, "Element ");
        sprintf(array[i].name + 7, "%d", array[i].id);
        array[i].value = rand() % 100;

        if (size < MAX_ELEMENTS) {
            size++;
        }
    }

    // Sort the array
    sort_array(array, size);

    // Print the sorted array
    printf("Sorted Array:\n");
    for (i = 0; i < size; i++) {
        print_element(&array[i]);
    }

    // Search for an element in the array
    int index = search_array(array, size, 42);

    if (index!= -1) {
        print_element(&array[index]);
    } else {
        printf("Element not found.\n");
    }

    return 0;
}