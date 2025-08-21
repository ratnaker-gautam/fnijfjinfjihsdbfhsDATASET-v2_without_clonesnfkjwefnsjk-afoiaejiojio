//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to hold the database information
typedef struct {
    int id;
    char name[50];
    char email[50];
} person_t;

// Define an array to hold the database information
person_t database[10];

// Function to insert a new person into the database
void insert_person(person_t *new_person) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, "") == 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Error: Database is full, cannot insert new person\n");
        return;
    }
    strcpy(database[i].name, new_person->name);
    strcpy(database[i].email, new_person->email);
    database[i].id = i + 1;
}

// Function to search for a person in the database
person_t *search_person(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to print all the people in the database
void print_database() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s (%s)\n", database[i].id, database[i].name, database[i].email);
    }
}

int main() {
    srand(time(NULL));

    // Insert some people into the database
    person_t new_person = {"Alice", "alice@example.com", 1};
    insert_person(&new_person);

    person_t new_person2 = {"Bob", "bob@example.com", 2};
    insert_person(&new_person2);

    person_t new_person3 = {"Charlie", "charlie@example.com", 3};
    insert_person(&new_person3);

    // Search for a person in the database
    person_t *found_person = search_person("Alice");
    if (found_person != NULL) {
        printf("Found Alice with ID %d and email %s\n", found_person->id, found_person->email);
    } else {
        printf("No Alice found in the database\n");
    }

    // Print the entire database
    print_database();

    return 0;
}