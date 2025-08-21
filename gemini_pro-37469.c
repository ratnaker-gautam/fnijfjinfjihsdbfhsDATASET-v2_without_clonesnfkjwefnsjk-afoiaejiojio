//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    char gender;
    char occupation[50];
    char interests[100];
} Person;

typedef struct {
    int id;
    char name[50];
    char location[50];
    char description[100];
} Place;

typedef struct {
    int id;
    char name[50];
    char relationship[50];
    char notes[100];
} Relationship;

int main() {
    // Create the database
    Person database[100];
    Place places[100];
    Relationship relationships[100];

    // Load the database with some data
    strcpy(database[0].name, "John");
    database[0].age = 25;
    database[0].gender = 'M';
    strcpy(database[0].occupation, "Doctor");
    strcpy(database[0].interests, "Hiking, biking, camping");

    strcpy(database[1].name, "Jane");
    database[1].age = 23;
    database[1].gender = 'F';
    strcpy(database[1].occupation, "Teacher");
    strcpy(database[1].interests, "Reading, writing, painting");

    strcpy(places[0].name, "Central Park");
    strcpy(places[0].location, "New York City");
    strcpy(places[0].description, "A beautiful park in the heart of Manhattan");

    strcpy(places[1].name, "The Eiffel Tower");
    strcpy(places[1].location, "Paris");
    strcpy(places[1].description, "A famous landmark and one of the most visited tourist attractions in the world");

    strcpy(relationships[0].name, "John and Jane");
    strcpy(relationships[0].relationship, "Boyfriend and girlfriend");
    strcpy(relationships[0].notes, "They met in college and have been dating for two years");

    // Print the database
    printf("The database contains the following information:\n\n");

    for (int i = 0; i < 100; i++) {
        if (strlen(database[i].name) > 0) {
            printf("Person %d:\n", i + 1);
            printf("  Name: %s\n", database[i].name);
            printf("  Age: %d\n", database[i].age);
            printf("  Gender: %c\n", database[i].gender);
            printf("  Occupation: %s\n", database[i].occupation);
            printf("  Interests: %s\n\n", database[i].interests);
        }
    }

    for (int i = 0; i < 100; i++) {
        if (strlen(places[i].name) > 0) {
            printf("Place %d:\n", i + 1);
            printf("  Name: %s\n", places[i].name);
            printf("  Location: %s\n", places[i].location);
            printf("  Description: %s\n\n", places[i].description);
        }
    }

    for (int i = 0; i < 100; i++) {
        if (strlen(relationships[i].name) > 0) {
            printf("Relationship %d:\n", i + 1);
            printf("  Name: %s\n", relationships[i].name);
            printf("  Relationship: %s\n", relationships[i].relationship);
            printf("  Notes: %s\n\n", relationships[i].notes);
        }
    }

    return 0;
}