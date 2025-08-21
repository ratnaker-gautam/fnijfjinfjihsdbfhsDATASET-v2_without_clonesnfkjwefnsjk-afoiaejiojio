//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of the element to be searched
typedef struct {
    int value;
    bool found;
} Element;

// Function to initialize the array with random values
void init_array(Element* arr, int size) {
    for(int i=0; i<size; i++) {
        arr[i].value = rand() % MAX_SIZE;
        arr[i].found = false;
    }
}

// Function to search for an element in the array
void search_element(Element* arr, int size, int search_value) {
    for(int i=0; i<size; i++) {
        if(arr[i].value == search_value) {
            arr[i].found = true;
        }
    }
}

// Function to print the array
void print_array(Element* arr, int size) {
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i].value);
        if(arr[i].found) {
            printf("(Found)\n");
        } else {
            printf("\n");
        }
    }
}

// Main function
int main() {
    Element arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    // Initialize the array with random values
    init_array(arr, size);

    // Search for a random element
    int search_value = rand() % MAX_SIZE;
    search_element(arr, size, search_value);

    // Print the array
    printf("Original Array:\n");
    print_array(arr, size);

    // Shuffle the array
    for(int i=0; i<size; i++) {
        int j = rand() % size;
        Element temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Print the shuffled array
    printf("\nShuffled Array:\n");
    print_array(arr, size);

    // Search for the same element again
    search_element(arr, size, search_value);

    // Print the array with the found element highlighted
    printf("\nArray with Found Element Highlighted:\n");
    print_array(arr, size);

    return 0;
}