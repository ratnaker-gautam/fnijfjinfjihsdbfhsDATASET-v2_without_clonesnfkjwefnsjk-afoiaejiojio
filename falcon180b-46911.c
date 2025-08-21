//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the array
#define ARRAY_SIZE 10

// Define the structure for the array
typedef struct {
    char name[50];
    int age;
} Person;

// Function to print the array
void printArray(Person *array, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("Name: %s, Age: %d\n", array[i].name, array[i].age);
    }
}

// Function to sort the array by age
void sortArray(Person *array, int size) {
    int i, j;
    Person temp;
    for (i = 0; i < size - 1; i++) {
        for (j = i + 1; j < size; j++) {
            if (array[i].age > array[j].age) {
                temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}

// Function to search for a person in the array
int searchArray(Person *array, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(array[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    int i;
    Person array[ARRAY_SIZE];

    // Initialize the array with some data
    strcpy(array[0].name, "John");
    array[0].age = 25;
    strcpy(array[1].name, "Jane");
    array[1].age = 30;
    strcpy(array[2].name, "Bob");
    array[2].age = 20;
    strcpy(array[3].name, "Alice");
    array[3].age = 28;
    strcpy(array[4].name, "Charlie");
    array[4].age = 22;

    // Print the unsorted array
    printf("Unsorted Array:\n");
    printArray(array, ARRAY_SIZE);

    // Sort the array by age
    sortArray(array, ARRAY_SIZE);

    // Print the sorted array
    printf("\nSorted Array:\n");
    printArray(array, ARRAY_SIZE);

    // Search for a person in the array
    int index = searchArray(array, ARRAY_SIZE, "Alice");
    if (index!= -1) {
        printf("\nPerson found at index %d\n", index);
    } else {
        printf("\nPerson not found\n");
    }

    return 0;
}