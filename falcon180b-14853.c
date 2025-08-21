//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the array
#define MAX_ELEMENTS 1000

// Define the maximum size of each element in the array
#define MAX_ELEMENT_SIZE 100

// Define a structure to represent an element in the array
typedef struct {
    char *data;
    int size;
} Element;

// Define the array of elements
Element array[MAX_ELEMENTS];

// Define the number of elements in the array
int num_elements = 0;

void add_element(char *data, int size) {
    // Check if there is enough space in the array for the new element
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Array is full\n");
        return;
    }

    // Add the new element to the array
    array[num_elements].data = data;
    array[num_elements].size = size;
    num_elements++;
}

void search_element(char *query) {
    // Search for the query in each element of the array
    for (int i = 0; i < num_elements; i++) {
        if (strstr(array[i].data, query)!= NULL) {
            // Print the size and content of the matching element
            printf("Element %d (size %d): %s\n", i, array[i].size, array[i].data);
        }
    }
}

int main() {
    // Add some elements to the array
    add_element("apple", 5);
    add_element("banana", 6);
    add_element("cherry", 7);
    add_element("date", 4);
    add_element("elderberry", 10);

    // Search for a query in the array
    search_element("ban");

    // Clean up the array
    for (int i = 0; i < num_elements; i++) {
        free(array[i].data);
    }
    return 0;
}