//Falcon-180B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements that can be sorted
#define MAX_ELEMENTS 1000

// Define the structure of an element
typedef struct {
    int value;
    char name[50];
} Element;

// Function to compare two elements
int compare_elements(const void *a, const void *b) {
    Element *element_a = (Element *) a;
    Element *element_b = (Element *) b;

    if (element_a->value < element_b->value) {
        return -1;
    } else if (element_a->value > element_b->value) {
        return 1;
    } else {
        return 0;
    }
}

// Function to generate random elements
void generate_elements(Element *elements, int num_elements) {
    srand(time(NULL));

    for (int i = 0; i < num_elements; i++) {
        elements[i].value = rand() % 1000;
        sprintf(elements[i].name, "Element %d", i + 1);
    }
}

// Function to print the elements
void print_elements(Element *elements, int num_elements) {
    for (int i = 0; i < num_elements; i++) {
        printf("%d: %s\n", elements[i].value, elements[i].name);
    }
}

// Function to sort the elements using qsort
void sort_elements(Element *elements, int num_elements) {
    qsort(elements, num_elements, sizeof(Element), compare_elements);
}

int main() {
    // Declare the array of elements
    Element elements[MAX_ELEMENTS];

    // Generate random elements
    generate_elements(elements, MAX_ELEMENTS);

    // Print the unsorted elements
    printf("Unsorted elements:\n");
    print_elements(elements, MAX_ELEMENTS);

    // Sort the elements
    sort_elements(elements, MAX_ELEMENTS);

    // Print the sorted elements
    printf("\nSorted elements:\n");
    print_elements(elements, MAX_ELEMENTS);

    return 0;
}