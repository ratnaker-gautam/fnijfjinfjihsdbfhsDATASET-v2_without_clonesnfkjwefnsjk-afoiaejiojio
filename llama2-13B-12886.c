//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define database structure
typedef struct {
    char name[50];
    int age;
} person;

// Define database array
person database[10] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 35},
    {"David", 20},
    {"Eve", 28},
    {"Frank", 40},
    {"George", 32},
    {"Helen", 22},
    {"Ivan", 37}
};

// Function to add person to database
void add_person(person *new_person) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, new_person->name) == 0) {
            // Person already exists, update age
            database[i].age = new_person->age;
            break;
        }
    }
    // Person does not exist, add to end of array
    if (i == 10) {
        printf("Warning: Database is full, cannot add more people.\n");
        return;
    }
    database[i] = *new_person;
}

// Function to retrieve person from database
person *retrieve_person(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

int main() {
    person new_person = {"Sarah", 24};
    add_person(&new_person);
    person *sarah = retrieve_person("Sarah");
    if (sarah != NULL) {
        printf("Sarah is %d years old.\n", sarah->age);
    } else {
        printf("Sarah does not exist in the database.\n");
    }
    return 0;
}