//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define a custom data type for the elements to be sorted.
typedef struct {
    int value;
    char *key;
} element_t;

// Define a custom comparison function for the elements to be sorted.
int compare_elements(const void *a, const void *b) {
    element_t *ea = (element_t *)a;
    element_t *eb = (element_t *)b;

    // Sort by the value of the element.
    if (ea->value < eb->value) {
        return -1;
    } else if (ea->value > eb->value) {
        return 1;
    }

    // If the values are equal, sort by the key of the element.
    return strcmp(ea->key, eb->key);
}

// Define a custom function to print the sorted elements.
void print_sorted_elements(element_t *elements, int num_elements) {
    for (int i = 0; i < num_elements; i++) {
        printf("%s: %d\n", elements[i].key, elements[i].value);
    }
}

// Main function.
int main() {
    // Create an array of elements to be sorted.
    element_t elements[] = {
        { 5, "apple" },
        { 1, "banana" },
        { 3, "cherry" },
        { 2, "dog" },
        { 4, "elephant" }
    };

    // Get the number of elements in the array.
    int num_elements = sizeof(elements) / sizeof(elements[0]);

    // Sort the array of elements using the custom comparison function.
    qsort(elements, num_elements, sizeof(element_t), compare_elements);

    // Print the sorted elements.
    print_sorted_elements(elements, num_elements);

    return 0;
}