//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Define database structure
typedef struct {
    char *name;
    int age;
    float weight;
} person_t;

// Define database array
person_t database[10] = {
    {"Alice", 25, 50.5},
    {"Bob", 30, 70.2},
    {"Charlie", 20, 45.1},
    {"David", 35, 65.4},
    {"Eve", 22, 48.9},
    {"Frank", 40, 78.2},
    {"Grace", 28, 58.1},
    {"Helen", 32, 62.4},
    {"Ivan", 25, 42.5},
    {"Jane", 20, 40.3}
};

// Define function to add new person to database
void add_person(person_t *database, int size, char *name, int age, float weight) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Person already exists in database\n");
            return;
        }
    }
    database[size].name = name;
    database[size].age = age;
    database[size].weight = weight;
    size++;
}

// Define function to retrieve person from database
person_t *retrieve_person(person_t *database, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

// Define function to update person in database
void update_person(person_t *database, int size, char *name, int age, float weight) {
    person_t *person = retrieve_person(database, size, name);
    if (person != NULL) {
        person->age = age;
        person->weight = weight;
    } else {
        printf("Person not found in database\n");
    }
}

// Define function to delete person from database
void delete_person(person_t *database, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Remove person from database
            memmove(&database[i], &database[i+1], (size - i - 1) * sizeof(person_t));
            size--;
            break;
        }
    }
}

int main() {
    // Add person to database
    add_person(database, 10, "Alice", 25, 50.5);

    // Retrieve person from database
    person_t *alice = retrieve_person(database, 10, "Alice");
    if (alice != NULL) {
        printf("Person found: %s (%d, %f)\n", alice->name, alice->age, alice->weight);
    } else {
        printf("Person not found\n");
    }

    // Update person in database
    update_person(database, 10, "Alice", 30, 60.2);

    // Retrieve person from database again
    alice = retrieve_person(database, 10, "Alice");
    if (alice != NULL) {
        printf("Person found: %s (%d, %f)\n", alice->name, alice->age, alice->weight);
    } else {
        printf("Person not found\n");
    }

    // Delete person from database
    delete_person(database, 10, "Alice");

    return 0;
}