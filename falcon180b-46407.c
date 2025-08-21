//Falcon-180B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements that can be sorted
#define MAX_ELEMENTS 1000

// Define the size of each element
#define ELEMENT_SIZE 10

// Define the data type for each element
typedef struct {
    char name[ELEMENT_SIZE];
    int age;
} element_t;

// Define the function for comparing two elements
int compare_elements(const void *a, const void *b) {
    element_t *elem_a = (element_t *) a;
    element_t *elem_b = (element_t *) b;

    if (elem_a->age < elem_b->age) {
        return -1;
    } else if (elem_a->age > elem_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Define the function for printing an element
void print_element(element_t *elem) {
    printf("%s (%d)\n", elem->name, elem->age);
}

// Define the main function
int main() {
    srand(time(NULL));

    // Initialize an array of elements
    element_t *elements = malloc(MAX_ELEMENTS * sizeof(element_t));
    if (elements == NULL) {
        printf("Error: Failed to allocate memory for elements.\n");
        return 1;
    }

    int num_elements = rand() % MAX_ELEMENTS + 1;
    for (int i = 0; i < num_elements; i++) {
        sprintf(elements[i].name, "Person %d", i + 1);
        elements[i].age = rand() % 100 + 1;
    }

    // Sort the array of elements
    qsort(elements, num_elements, sizeof(element_t), compare_elements);

    // Print the sorted array of elements
    printf("Sorted elements:\n");
    for (int i = 0; i < num_elements; i++) {
        print_element(&elements[i]);
    }

    // Free the memory used by the array of elements
    free(elements);

    return 0;
}