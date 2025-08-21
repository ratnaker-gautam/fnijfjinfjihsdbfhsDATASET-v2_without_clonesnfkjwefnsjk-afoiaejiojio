//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to hold the data to be searched
typedef struct {
    char name[50];
    int age;
} person;

// Function to search for a person in an array of structures
person* searchPerson(person* arr, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            return &arr[i];
        }
    }
    return NULL;
}

// Function to search for a person based on age
person* searchPersonByAge(person* arr, int size, int age) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i].age == age) {
            return &arr[i];
        }
    }
    return NULL;
}

// Function to search for a person based on name and age
person* searchPersonByNameAndAge(person* arr, int size, char* name, int age) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].name, name) == 0 && arr[i].age == age) {
            return &arr[i];
        }
    }
    return NULL;
}

int main() {
    // Create an array of structures to hold the data
    person arr[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 40}
    };

    // Search for a person by name
    person* alice = searchPerson(arr, 5, "Alice");
    if (alice != NULL) {
        printf("Found Alice at index %d\n", alice - arr);
    } else {
        printf("Alice not found\n");
    }

    // Search for a person by age
    person* bob = searchPersonByAge(arr, 5, 30);
    if (bob != NULL) {
        printf("Found Bob at index %d\n", bob - arr);
    } else {
        printf("Bob not found\n");
    }

    // Search for a person by name and age
    person* charlie = searchPersonByNameAndAge(arr, 5, "Charlie", 35);
    if (charlie != NULL) {
        printf("Found Charlie at index %d\n", charlie - arr);
    } else {
        printf("Charlie not found\n");
    }

    return 0;
}