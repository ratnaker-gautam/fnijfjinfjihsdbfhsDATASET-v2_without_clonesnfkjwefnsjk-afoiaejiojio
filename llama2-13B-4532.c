//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the database structure
typedef struct {
    char name[50];
    int age;
} person;

// Define the database
person database[10] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 35},
    {"David", 40},
    {"Eve", 20},
    {"Frank", 45},
    {"Grace", 30},
    {"Helen", 25},
    {"Ivy", 35}
};

// Define the functions
void addPerson(person *newPerson);
void displayAllPersons();
void searchByName(char *name);
void deletePerson(int index);

// Main function
int main() {
    // Add some persons
    addPerson(&database[0]);
    addPerson(&database[1]);
    addPerson(&database[2]);

    // Display all persons
    displayAllPersons();

    // Search by name
    searchByName("Alice");

    // Delete a person
    deletePerson(1);

    // Display all persons again
    displayAllPersons();

    return 0;
}

// Function to add a person
void addPerson(person *newPerson) {
    int i;

    // Find an empty slot in the database
    for (i = 0; i < 10; i++) {
        if (database[i].name[0] == '\0') {
            break;
        }
    }

    // If an empty slot is found, copy the new person's details
    if (i != 10) {
        strcpy(database[i].name, newPerson->name);
        database[i].age = newPerson->age;
    } else {
        printf("Error: Database is full, cannot add any more persons\n");
    }
}

// Function to display all persons
void displayAllPersons() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("%d. %s (%d years old)\n", i + 1, database[i].name, database[i].age);
    }
}

// Function to search by name
void searchByName(char *name) {
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("%d. %s (%d years old)\n", i + 1, database[i].name, database[i].age);
            break;
        }
    }
}

// Function to delete a person
void deletePerson(int index) {
    int i;

    // Find the person to be deleted
    for (i = 0; i < 10; i++) {
        if (i == index) {
            break;
        }
    }

    // If found, copy the last person's details into the deleted slot
    if (i != 10) {
        strcpy(database[index].name, database[i].name);
        database[index].age = database[i].age;
    } else {
        printf("Error: Person not found\n");
    }
}