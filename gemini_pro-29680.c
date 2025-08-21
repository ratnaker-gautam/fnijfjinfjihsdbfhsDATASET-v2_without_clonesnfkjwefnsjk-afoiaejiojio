//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Define a struct for the elements
typedef struct element {
    int data;
    char *name;
} element;

//Comparator function for the elements
int compare(const void *a, const void *b) {
    const element *e1 = a;
    const element *e2 = b;
    //Compare the two elements
    if (e1->data < e2->data) {
        return -1;
    } else if (e1->data > e2->data) {
        return 1;
    } else {
        return strcmp(e1->name, e2->name);
    }
}

//Main function
int main() {
    
    // Initialize the random number generator
    srand(time(NULL));
    
    //Declare an array of elements
    element elements[10];

    //Fill the array with random numbers
    for (int i = 0; i < 10; i++) {
        elements[i].data = rand() % 100;
        elements[i].name = malloc(10);
        sprintf(elements[i].name, "Element %d", i);
    }

    //Print the array before sorting
    printf("Unsorted array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d %s\n", elements[i].data, elements[i].name);
    }

    //Sort the array using the qsort function
    qsort(elements, 10, sizeof(element), compare);

    //Print the array after sorting
    printf("\nSorted array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d %s\n", elements[i].data, elements[i].name);
    }

    // Free the memory allocated for the names
    for (int i = 0; i < 10; i++) {
        free(elements[i].name);
    }
    
    return 0;
}