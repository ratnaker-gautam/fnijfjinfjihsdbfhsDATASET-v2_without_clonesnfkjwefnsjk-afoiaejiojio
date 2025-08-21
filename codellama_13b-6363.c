//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: automated
/*
 * Unique C Sorting Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 10

// Structure to hold data for each element
typedef struct {
    char name[20];
    int age;
} Element;

// Function to sort the array in ascending order
void sort(Element array[], int n) {
    // Bubble sort algorithm
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (array[j].age > array[j + 1].age) {
                // Swap the elements
                Element temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to print the sorted array
void printArray(Element array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s, %d\n", array[i].name, array[i].age);
    }
}

// Driver function to test the program
int main() {
    // Declare an array of Elements
    Element array[MAX_ELEMENTS] = {
        {"John", 25},
        {"Jane", 30},
        {"Bob", 35},
        {"Alice", 20},
        {"David", 40},
        {"Eve", 25},
        {"Adam", 20},
        {"Harry", 35},
        {"Mary", 45},
        {"Samantha", 30}
    };

    // Print the original array
    printf("Original array:\n");
    printArray(array, MAX_ELEMENTS);

    // Sort the array
    sort(array, MAX_ELEMENTS);

    // Print the sorted array
    printf("\nSorted array:\n");
    printArray(array, MAX_ELEMENTS);

    return 0;
}