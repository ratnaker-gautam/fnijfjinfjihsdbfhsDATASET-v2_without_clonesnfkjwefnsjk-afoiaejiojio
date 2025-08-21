//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: innovative
// Innovative C Searching Algorithm Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define MAX_STRING_SIZE 20

// Struct for storing the data
typedef struct {
    char name[MAX_STRING_SIZE];
    int age;
} Person;

// Function to search for a person in the array
Person* search(Person arr[], int n, char* name) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            return &arr[i];
        }
    }
    return NULL;
}

int main() {
    Person arr[MAX_ARRAY_SIZE];
    int n;

    // Initialize the array with random data
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i].age = rand() % 100;
        snprintf(arr[i].name, MAX_STRING_SIZE, "Person %d", i);
    }

    // Prompt the user for the name to search for
    printf("Enter the name to search for: ");
    char name[MAX_STRING_SIZE];
    scanf("%s", name);

    // Search for the person in the array
    Person* person = search(arr, MAX_ARRAY_SIZE, name);

    // Print the result
    if (person == NULL) {
        printf("Person not found\n");
    } else {
        printf("Found person: %s (age: %d)\n", person->name, person->age);
    }

    return 0;
}