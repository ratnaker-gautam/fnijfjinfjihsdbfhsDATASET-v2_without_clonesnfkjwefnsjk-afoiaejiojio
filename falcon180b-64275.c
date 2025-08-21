//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Person;

typedef struct {
    Person people[MAX_ENTRIES];
    int num_entries;
} Database;

// Function to initialize the database
void initDatabase(Database* db) {
    db->num_entries = 0;
}

// Function to add a person to the database
void addPerson(Database* db, char* name, int age, char gender) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strncpy(db->people[db->num_entries].name, name, MAX_NAME_LEN);
    db->people[db->num_entries].age = age;
    db->people[db->num_entries].gender = gender;
    db->num_entries++;
}

// Function to search for a person in the database
Person* searchPerson(Database* db, char* name) {
    int i;
    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->people[i].name, name) == 0) {
            return &db->people[i];
        }
    }
    return NULL;
}

// Function to print the database
void printDatabase(Database* db) {
    int i;
    for (i = 0; i < db->num_entries; i++) {
        printf("%s (%d years old, %c)\n", db->people[i].name, db->people[i].age, db->people[i].gender);
    }
}

int main() {
    Database db;
    initDatabase(&db);
    addPerson(&db, "Romeo", 25, 'M');
    addPerson(&db, "Juliet", 23, 'F');
    addPerson(&db, "Tybalt", 30, 'M');
    addPerson(&db, "Mercutio", 28, 'M');
    addPerson(&db, "Nurse", 50, 'F');
    printDatabase(&db);
    Person* romeo = searchPerson(&db, "Romeo");
    if (romeo!= NULL) {
        printf("Found Romeo!\n");
    } else {
        printf("Romeo not found.\n");
    }
    return 0;
}