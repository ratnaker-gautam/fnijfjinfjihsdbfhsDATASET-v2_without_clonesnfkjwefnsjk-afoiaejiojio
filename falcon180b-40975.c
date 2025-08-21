//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the database
#define MAX_ELEMENTS 100

// Define the structure of a single element in the database
typedef struct {
    int id;
    char name[50];
    int age;
} Element;

// Define the structure of the database
typedef struct {
    Element elements[MAX_ELEMENTS];
    int num_elements;
} Database;

// Function to initialize the database
void init_database(Database* db) {
    db->num_elements = 0;
}

// Function to add an element to the database
void add_element(Database* db, int id, char* name, int age) {
    if (db->num_elements >= MAX_ELEMENTS) {
        printf("Error: database is full\n");
        return;
    }

    Element* new_element = &db->elements[db->num_elements];
    new_element->id = id;
    strcpy(new_element->name, name);
    new_element->age = age;

    db->num_elements++;
}

// Function to search for an element in the database by ID
Element* search_by_id(Database* db, int id) {
    for (int i = 0; i < db->num_elements; i++) {
        if (db->elements[i].id == id) {
            return &db->elements[i];
        }
    }

    return NULL;
}

// Function to search for an element in the database by name
Element* search_by_name(Database* db, char* name) {
    for (int i = 0; i < db->num_elements; i++) {
        if (strcmp(db->elements[i].name, name) == 0) {
            return &db->elements[i];
        }
    }

    return NULL;
}

// Function to print all elements in the database
void print_elements(Database* db) {
    for (int i = 0; i < db->num_elements; i++) {
        printf("ID: %d, Name: %s, Age: %d\n", db->elements[i].id, db->elements[i].name, db->elements[i].age);
    }
}

// Main function
int main() {
    Database db;
    init_database(&db);

    add_element(&db, 1, "John", 25);
    add_element(&db, 2, "Jane", 30);
    add_element(&db, 3, "Bob", 40);

    print_elements(&db);

    Element* elem1 = search_by_id(&db, 1);
    if (elem1!= NULL) {
        printf("Found element with ID 1: %s, %d\n", elem1->name, elem1->age);
    }

    Element* elem2 = search_by_name(&db, "Jane");
    if (elem2!= NULL) {
        printf("Found element with name Jane: %s, %d\n", elem2->name, elem2->age);
    }

    return 0;
}