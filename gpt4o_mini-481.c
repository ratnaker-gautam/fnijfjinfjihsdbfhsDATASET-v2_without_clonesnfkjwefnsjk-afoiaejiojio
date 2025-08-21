//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define INITIAL_CAPACITY 2
#define GROWTH_FACTOR 2

// Structure to hold person data
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

// Structure to manage an array of persons dynamically
typedef struct {
    Person *data;
    size_t size;
    size_t capacity;
} PersonArray;

// Function to initialize the PersonArray
void initPersonArray(PersonArray *arr) {
    arr->data = malloc(INITIAL_CAPACITY * sizeof(Person));
    if (arr->data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    arr->size = 0;
    arr->capacity = INITIAL_CAPACITY;
}

// Function to add a person to the array
void addPerson(PersonArray *arr, const char *name, int age) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= GROWTH_FACTOR; // Increase capacity
        arr->data = realloc(arr->data, arr->capacity * sizeof(Person));
        if (arr->data == NULL) {
            fprintf(stderr, "Reallocation failed!\n");
            exit(EXIT_FAILURE);
        }
    }
    strncpy(arr->data[arr->size].name, name, MAX_NAME_LENGTH - 1);
    arr->data[arr->size].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
    arr->data[arr->size].age = age;
    arr->size++;
}

// Function to free the allocated memory
void freePersonArray(PersonArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

// Function to display all persons in the array
void displayPersons(const PersonArray *arr) {
    printf("List of persons:\n");
    for (size_t i = 0; i < arr->size; i++) {
        printf("Name: %s, Age: %d\n", arr->data[i].name, arr->data[i].age);
    }
}

// A simple main function that demonstrates memory management
int main() {
    PersonArray persons;
    initPersonArray(&persons);

    // Simulating adding persons
    addPerson(&persons, "Alice", 30);
    addPerson(&persons, "Bob", 24);
    addPerson(&persons, "Charlie", 29);
    addPerson(&persons, "David", 35);
    
    // Display persons
    displayPersons(&persons);
   
    // Modify the persons
    addPerson(&persons, "Eve", 22);
    addPerson(&persons, "Frank", 40);
    
    // Display persons again
    printf("\nAfter adding more persons:\n");
    displayPersons(&persons);
    
    // Freeing the allocated memory
    freePersonArray(&persons);
    printf("\nMemory successfully freed.\n");

    return 0;
}