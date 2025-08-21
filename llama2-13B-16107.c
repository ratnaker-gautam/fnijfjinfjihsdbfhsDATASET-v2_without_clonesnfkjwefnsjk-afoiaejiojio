//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Define database structure
typedef struct {
    char *name;
    int age;
} person;

// Define database array
person database[10] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 35},
    {"David", 40},
    {"Eve", 20},
    {"Frank", 45},
    {"George", 50},
    {"Helen", 30},
    {"Ivy", 25}
};

// Define function to add person to database
void addPerson(person *database, int size, char *name, int age) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(name, database[i].name) != 0) {
            break;
        }
    }
    if (i == size) {
        printf("Person already exists in database\n");
        return;
    }
    database[i].name = name;
    database[i].age = age;
}

// Define function to remove person from database
void removePerson(person *database, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(name, database[i].name) == 0) {
            break;
        }
    }
    if (i == size) {
        printf("Person not found in database\n");
        return;
    }
    memmove(database + i, database + i + 1, sizeof(person) * (size - 1));
    size--;
}

// Define function to search person in database
bool searchPerson(person *database, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(name, database[i].name) == 0) {
            return true;
        }
    }
    return false;
}

// Define function to update person's age in database
void updateAge(person *database, int size, char *name, int age) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(name, database[i].name) == 0) {
            database[i].age = age;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    // Add some people to the database
    addPerson(database, 10, "Alice", 25);
    addPerson(database, 10, "Bob", 30);
    addPerson(database, 10, "Charlie", 35);
    addPerson(database, 10, "David", 40);
    addPerson(database, 10, "Eve", 20);
    addPerson(database, 10, "Frank", 45);
    addPerson(database, 10, "George", 50);
    addPerson(database, 10, "Helen", 30);
    addPerson(database, 10, "Ivy", 25);

    // Search for a person in the database
    if (searchPerson(database, 10, "Alice")) {
        printf("Alice found in database\n");
    } else {
        printf("Alice not found in database\n");
    }

    // Update a person's age in the database
    updateAge(database, 10, "Bob", 35);

    // Remove a person from the database
    removePerson(database, 10, "Charlie");

    return 0;
}