//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: lively
// Sherlock's Watson's Detective Agency

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Data structures, constants and prototypes

typedef struct {
    int age;
    char *name;
    char *occupation;
    char *location;
    int wanted;
} Person;

const int MAX_PERSONS = 100;

int comparePersons(const void *a, const void *b);
Person *findPerson(Person *persons, int numPersons, char *name);

// Main program

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of persons
    Person persons[MAX_PERSONS];

    // Fill the array with random data
    for (int i = 0; i < MAX_PERSONS; i++) {
        persons[i].age = rand() % 100;
        persons[i].name = malloc(20);
        sprintf(persons[i].name, "Person %d", i);
        persons[i].occupation = malloc(20);
        sprintf(persons[i].occupation, "Occupation %d", i);
        persons[i].location = malloc(20);
        sprintf(persons[i].location, "Location %d", i);
        persons[i].wanted = rand() % 2;
    }

    // Sort the array of persons by name
    qsort(persons, MAX_PERSONS, sizeof(Person), comparePersons);

    // Print the array of persons
    for (int i = 0; i < MAX_PERSONS; i++) {
        printf("Person %d: %s, %d, %s, %s, %d\n",
            i, persons[i].name, persons[i].age, persons[i].occupation,
            persons[i].location, persons[i].wanted);
    }

    // Search for a person by name
    char *name = "Person 42";
    Person *person = findPerson(persons, MAX_PERSONS, name);

    if (person != NULL) {
        printf("Found person %s: %d, %s, %s, %d\n",
            person->name, person->age, person->occupation,
            person->location, person->wanted);
    } else {
        printf("Person %s not found\n", name);
    }

    // Free the memory allocated for the persons
    for (int i = 0; i < MAX_PERSONS; i++) {
        free(persons[i].name);
        free(persons[i].occupation);
        free(persons[i].location);
    }

    return 0;
}

// Compare two persons by name
int comparePersons(const void *a, const void *b) {
    Person *person1 = (Person *)a;
    Person *person2 = (Person *)b;
    return strcmp(person1->name, person2->name);
}

// Find a person by name
Person *findPerson(Person *persons, int numPersons, char *name) {
    for (int i = 0; i < numPersons; i++) {
        if (strcmp(persons[i].name, name) == 0) {
            return &persons[i];
        }
    }
    return NULL;
}