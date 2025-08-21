//Falcon-180B DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000 // size of array to be sorted
#define MAX_VALUE 100 // maximum value of elements in array

// structure for elements in array
typedef struct {
    int value; // value of element
    char name[20]; // name of element
} element;

// function to generate random elements
void generate_elements(element* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % MAX_VALUE;
        sprintf(arr[i].name, "Element %d", i);
    }
}

// function to display elements
void display_elements(element* arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%s: %d\n", arr[i].name, arr[i].value);
    }
}

// function to swap two elements
void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

// function to perform selection sort
void selection_sort(element* arr) {
    int i, j, min_index;
    for (i = 0; i < SIZE - 1; i++) {
        min_index = i;
        for (j = i + 1; j < SIZE; j++) {
            if (arr[j].value < arr[min_index].value) {
                min_index = j;
            }
        }
        swap(&arr[i], &arr[min_index]);
    }
}

int main() {
    srand(time(NULL)); // seed random number generator
    element arr[SIZE]; // array to be sorted
    generate_elements(arr); // generate random elements
    printf("Before sorting:\n");
    display_elements(arr);
    selection_sort(arr); // perform selection sort
    printf("After sorting:\n");
    display_elements(arr);
    return 0;
}