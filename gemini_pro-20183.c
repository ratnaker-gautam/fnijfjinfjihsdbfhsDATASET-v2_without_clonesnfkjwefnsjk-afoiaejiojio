//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 100

// Define the data structure for each element in the array
typedef struct {
    int value;
    int key;
} Element;

// Function to compare two elements based on their keys
int compare(const void *a, const void *b) {
    Element *element1 = (Element *)a;
    Element *element2 = (Element *)b;
    return element1->key - element2->key;
}

// Function to search for an element in the array using binary search
int binary_search(Element *array, int size, int key) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        Element *element = &array[mid];

        if (element->key == key) {
            return mid;
        } else if (element->key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

// Function to print the array
void print_array(Element *array, int size) {
    for (int i = 0; i < size; i++) {
        Element *element = &array[i];
        printf("(%d, %d) ", element->key, element->value);
    }
    printf("\n");
}

// Main function
int main() {
    // Create an array of elements
    Element array[MAX_SIZE];

    // Initialize the array with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        array[i].key = rand() % 100;
        array[i].value = rand() % 100;
    }

    // Sort the array based on the keys
    qsort(array, MAX_SIZE, sizeof(Element), compare);

    // Print the sorted array
    printf("Sorted array:\n");
    print_array(array, MAX_SIZE);

    // Get the key to search for
    int key;
    printf("Enter the key to search for: ");
    scanf("%d", &key);

    // Search for the key in the array
    int index = binary_search(array, MAX_SIZE, key);

    // Print the result
    if (index != -1) {
        printf("Key found at index %d\n", index);
    } else {
        printf("Key not found\n");
    }

    return 0;
}