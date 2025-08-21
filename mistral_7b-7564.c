//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define NUM_ELEMENTS 5

typedef struct {
    char name[MAX_LINE_LENGTH];
    int age;
} Person;

int main() {
    Person *people;
    Person *new_people;
    int i;

    // Allocate memory for an array of Person structs using calloc()
    people = (Person *) calloc(NUM_ELEMENTS, sizeof(Person));
    if (people == NULL) {
        fprintf(stderr, "Error allocating memory for people!\n");
        return 1;
    }

    // Fill the structs with data
    for (i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(people[i].name, "Person #");
        people[i].age = i * 10;
    }

    // Allocate memory for a new array of Person structs using malloc()
    // and copy the data from the old array
    new_people = (Person *) malloc(NUM_ELEMENTS * sizeof(Person));
    if (new_people == NULL) {
        fprintf(stderr, "Error allocating memory for new_people!\n");
        free(people);
        return 1;
    }

    for (i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(new_people[i].name, people[i].name);
        new_people[i].age = people[i].age;
    }

    // Free the memory previously allocated for the 'people' array
    free(people);

    // Reallocate memory for the 'new_people' array, doubling its size
    new_people = (Person *) realloc(new_people, (NUM_ELEMENTS * 2) * sizeof(Person));
    if (new_people == NULL) {
        fprintf(stderr, "Error reallocating memory for new_people!\n");
        free(new_people);
        return 1;
    }

    // Add two new elements to the array
    for (i = NUM_ELEMENTS; i < NUM_ELEMENTS * 2; i++) {
        strcpy(new_people[i].name, "New Person #");
        new_people[i].age = i * 15;
    }

    // Print out the data from the new array
    for (i = 0; i < NUM_ELEMENTS * 2; i++) {
        printf("Name: %s, Age: %d\n", new_people[i].name, new_people[i].age);
    }

    // Free the memory allocated for the 'new_people' array
    free(new_people);

    return 0;
}