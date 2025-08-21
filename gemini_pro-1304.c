//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    char name[50];
    int age;
    char address[100];
} person;

// Create the database
person database[100];

// Initialize the database
void init_database() {
    for (int i = 0; i < 100; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
        strcpy(database[i].address, "");
    }
}

// Insert a person into the database
void insert_person(char *name, int age, char *address) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(database[i].name, "") == 0) {
            strcpy(database[i].name, name);
            database[i].age = age;
            strcpy(database[i].address, address);
            break;
        }
    }
}

// Delete a person from the database
void delete_person(char *name) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(database[i].name, name) == 0) {
            strcpy(database[i].name, "");
            database[i].age = 0;
            strcpy(database[i].address, "");
            break;
        }
    }
}

// Search for a person in the database
person search_person(char *name) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return database[i];
        }
    }
    
    person empty_person;
    strcpy(empty_person.name, "");
    empty_person.age = 0;
    strcpy(empty_person.address, "");
    return empty_person;
}

// Print the database
void print_database() {
    for (int i = 0; i < 100; i++) {
        if (strcmp(database[i].name, "") != 0) {
            printf("%s, %d, %s\n", database[i].name, database[i].age, database[i].address);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some people into the database
    insert_person("John", 30, "123 Main Street");
    insert_person("Jane", 25, "456 Elm Street");
    insert_person("Bob", 40, "789 Oak Street");

    // Print the database
    print_database();

    // Search for a person in the database
    person p = search_person("John");
    printf("Found %s, %d, %s\n", p.name, p.age, p.address);

    // Delete a person from the database
    delete_person("John");

    // Print the database
    print_database();

    return 0;
}