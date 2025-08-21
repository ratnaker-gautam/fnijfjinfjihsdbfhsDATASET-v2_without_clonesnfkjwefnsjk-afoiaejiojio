//Falcon-180B DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to hold the data
typedef struct {
    int id;
    char name[50];
} Person;

// Function to compare two Person structs
int compare(const void* a, const void* b) {
    Person* personA = (Person*)a;
    Person* personB = (Person*)b;

    // Compare by ID
    if (personA->id < personB->id) {
        return -1;
    }
    else if (personA->id > personB->id) {
        return 1;
    }
    else {
        // If IDs are equal, compare by name
        return strcmp(personA->name, personB->name);
    }
}

// Function to print the sorted array
void printArray(Person arr[], int size) {
    printf("Sorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].id, arr[i].name);
    }
}

int main() {
    // Initialize random seed
    srand(time(0));

    // Define the size of the array
    int size = 10;

    // Create an array of Person structs
    Person arr[size];

    // Populate the array with random data
    for (int i = 0; i < size; i++) {
        arr[i].id = rand() % 1000;
        sprintf(arr[i].name, "Person %d", arr[i].id);
    }

    // Print the unsorted array
    printf("Unsorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].id, arr[i].name);
    }

    // Sort the array using qsort
    qsort(arr, size, sizeof(Person), compare);

    // Print the sorted array
    printArray(arr, size);

    return 0;
}