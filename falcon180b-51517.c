//Falcon-180B DATASET v1.0 Category: Sorting ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements that can be stored in the array
#define MAX_ELEMENTS 100

// Define the structure of each element in the array
typedef struct {
    int data;
    int priority;
} Element;

// Define the function for swapping two elements in the array
void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

// Define the function for comparing two elements based on their priority
int compare(const void *a, const void *b) {
    Element *e1 = (Element *) a;
    Element *e2 = (Element *) b;
    return e1->priority - e2->priority;
}

// Define the function for generating a random priority for each element in the array
void generateRandomPriority(Element *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i].priority = rand() % 100;
    }
}

int main() {
    // Initialize the array with random elements
    Element array[MAX_ELEMENTS];
    generateRandomPriority(array, MAX_ELEMENTS);

    // Sort the array based on the priority of each element
    qsort(array, MAX_ELEMENTS, sizeof(Element), compare);

    // Print the sorted array
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d %d\n", array[i].data, array[i].priority);
    }

    return 0;
}