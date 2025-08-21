//Falcon-180B DATASET v1.0 Category: Database querying ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a person
typedef struct {
    char name[50];
    int age;
    char occupation[50];
} Person;

// Define the structure of a database
typedef struct {
    int num_people;
    Person people[100];
} Database;

// Function to initialize database with default values
void init_database(Database* db) {
    db->num_people = 0;
}

// Function to add a person to the database
void add_person(Database* db, char* name, int age, char* occupation) {
    Person* new_person = (Person*)malloc(sizeof(Person));
    strcpy(new_person->name, name);
    new_person->age = age;
    strcpy(new_person->occupation, occupation);
    db->people[db->num_people++] = *new_person;
    free(new_person);
}

// Function to search for a person in the database
Person* search_person(Database* db, char* name) {
    for (int i = 0; i < db->num_people; i++) {
        if (strcmp(db->people[i].name, name) == 0) {
            return &db->people[i];
        }
    }
    return NULL;
}

// Function to print the details of a person
void print_person(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Occupation: %s\n", person->occupation);
}

// Main function
int main() {
    Database db;
    init_database(&db);

    // Add some people to the database
    add_person(&db, "John", 25, "Survivor");
    add_person(&db, "Sarah", 30, "Scavenger");
    add_person(&db, "Jake", 45, "Leader");

    // Search for a person and print their details
    Person* person = search_person(&db, "Jake");
    if (person!= NULL) {
        print_person(person);
    } else {
        printf("Person not found.\n");
    }

    return 0;
}