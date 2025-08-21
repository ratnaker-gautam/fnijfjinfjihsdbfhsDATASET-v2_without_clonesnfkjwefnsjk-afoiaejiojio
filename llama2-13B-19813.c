//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the database structure
typedef struct {
    char *name;
    int age;
} person;

// Define the database
person database[10] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 35},
    {"David", 20},
    {"Eve", 28},
    {"Frank", 38},
    {"Gina", 22},
    {"Helen", 31},
    {"Ivy", 29}
};

// Function to add a new person to the database
void add_person(person *new_person) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, new_person->name) == 0) {
            printf("Shock! There is already a person with the same name in the database! Aborting...\n");
            return;
        }
    }
    database[i] = *new_person;
    printf("New person added to the database: %s (%d)\n", new_person->name, new_person->age);
}

// Function to retrieve a person from the database
person *get_person(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    printf("Shock! No such person found in the database! Aborting...\n");
    return NULL;
}

// Function to update a person's age in the database
void update_age(char *name, int new_age) {
    person *person = get_person(name);
    if (person == NULL) {
        printf("Shock! No such person found in the database! Aborting...\n");
        return;
    }
    person->age = new_age;
    printf("Age updated successfully for %s (%d)\n", person->name, person->age);
}

// Function to delete a person from the database
void delete_person(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Shock! Deleting person %s (%d) from the database...\n", name, database[i].age);
            memmove(&database[i], &database[i+1], (10-i)*sizeof(person));
            break;
        }
    }
    if (i == 10) {
        printf("Shock! No such person found in the database! Aborting...\n");
    }
}

int main() {
    char name[20];
    int age;

    // Add some people to the database
    add_person(&(person) { "Alice", 25 });
    add_person(&(person) { "Bob", 30 });
    add_person(&(person) { "Charlie", 35 });

    // Retrieve a person from the database
    person *person = get_person("Alice");
    if (person != NULL) {
        printf("Retrieved person: %s (%d)\n", person->name, person->age);
    } else {
        printf("Shock! No such person found in the database! Aborting...\n");
    }

    // Update a person's age in the database
    update_age("Bob", 31);

    // Delete a person from the database
    delete_person("Charlie");

    return 0;
}