//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure for each element in the array
typedef struct {
    char *name;
    int age;
} Person;

// Function to compare two Person structures
int compare(const void *a, const void *b) {
    Person *personA = (Person *)a;
    Person *personB = (Person *)b;

    if (personA->age > personB->age) {
        return 1;
    } else if (personA->age < personB->age) {
        return -1;
    }

    return 0;
}

// Function to print the array
void printArray(Person *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s %d\n", array[i].name, array[i].age);
    }
}

// Function to search for a specific element in the array
int search(Person *array, int size, char *name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(array[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    // Initialize the array with some data
    Person array[MAX_SIZE] = {{"John", 25}, {"Jane", 30}, {"Bob", 20}, {"Alice", 28}};
    int size = 4;

    // Print the array
    printf("Initial array:\n");
    printArray(array, size);

    // Search for a specific element
    int index = search(array, size, "Alice");
    if (index!= -1) {
        printf("Found element at index %d\n", index);
    } else {
        printf("Element not found\n");
    }

    // Sort the array
    qsort(array, size, sizeof(Person), compare);

    // Print the sorted array
    printf("\nSorted array:\n");
    printArray(array, size);

    return 0;
}