//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of each element in the array
typedef struct {
    int value;
    char name[20];
} Element;

// Function to compare two elements
int compare(const void* a, const void* b) {
    Element* elem1 = (Element*)a;
    Element* elem2 = (Element*)b;

    // Compare the values of the elements
    if (elem1->value < elem2->value) {
        return -1;
    } else if (elem1->value > elem2->value) {
        return 1;
    } else {
        // If the values are equal, compare the names
        return strcmp(elem1->name, elem2->name);
    }
}

// Function to search for an element in the array
void search(Element arr[], int size, int value) {
    // Initialize the search result
    bool found = false;

    // Sort the array in ascending order
    qsort(arr, size, sizeof(Element), compare);

    // Search for the element with the given value
    for (int i = 0; i < size; i++) {
        if (arr[i].value == value) {
            found = true;
            printf("Element found at index %d:\n", i);
            printf("Value: %d\n", arr[i].value);
            printf("Name: %s\n", arr[i].name);
            break;
        }
    }

    // If the element was not found, display a message
    if (!found) {
        printf("Element not found.\n");
    }
}

int main() {
    // Initialize the array
    Element arr[MAX_SIZE];
    int size = 0;

    // Add elements to the array
    arr[size++] = (Element){.value = 5,.name = "Element 1"};
    arr[size++] = (Element){.value = 2,.name = "Element 2"};
    arr[size++] = (Element){.value = 8,.name = "Element 3"};
    arr[size++] = (Element){.value = 1,.name = "Element 4"};

    // Search for an element in the array
    int value = 5;
    search(arr, size, value);

    return 0;
}