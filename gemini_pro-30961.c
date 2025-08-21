//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Custom data type to represent a sortable element
typedef struct Element {
    int value;
    char *name;
    double weight;
} Element;

// Function to compare two elements
int compareElements(const void *a, const void *b) {
    const Element *elementA = (const Element *)a;
    const Element *elementB = (const Element *)b;

    // Sort by value in ascending order as the primary criterion
    if (elementA->value != elementB->value) {
        return elementA->value - elementB->value;
    }

    // If values are equal, sort by weight in descending order as the secondary criterion
    if (elementA->weight != elementB->weight) {
        return elementB->weight - elementA->weight;
    }

    // If both value and weight are equal, sort by name in lexicographical order as the tertiary criterion
    return strcmp(elementA->name, elementB->name);
}

int main() {
    // Initialize an array of elements
    Element elements[] = {
        {10, "Apple", 1.5},
        {5, "Banana", 2.0},
        {15, "Cherry", 1.0},
        {7, "Date", 1.2},
        {12, "Fig", 1.8},
        {20, "Grape", 2.5},
        {3, "Honeydew", 3.0},
        {18, "Kiwi", 1.6},
        {6, "Lemon", 1.3},
        {11, "Mango", 1.7},
        {4, "Nectarine", 2.2},
        {14, "Orange", 1.9},
        {8, "Pear", 1.4},
        {1, "Pineapple", 2.1},
        {16, "Raspberry", 1.1},
        {9, "Strawberry", 2.3},
        {2, "Watermelon", 2.4},
    };

    // Calculate the number of elements in the array
    int numElements = sizeof(elements) / sizeof(elements[0]);

    // Sort the array of elements using the custom comparison function
    qsort(elements, numElements, sizeof(Element), compareElements);

    // Print the sorted array of elements
    printf("Sorted Elements:\n");
    for (int i = 0; i < numElements; i++) {
        printf("{%d, %s, %.1f}\n", elements[i].value, elements[i].name, elements[i].weight);
    }

    return 0;
}