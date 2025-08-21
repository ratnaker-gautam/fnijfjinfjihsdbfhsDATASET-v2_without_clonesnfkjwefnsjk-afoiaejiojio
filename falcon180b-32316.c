//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Define the structure of our database
typedef struct {
    char name[50];
    int age;
    char address[100];
} Person;

// Function to add a new person to the database
void addPerson(Person *db, int numPeople, char name[], int age, char address[]) {
    if (numPeople == MAX_SIZE) {
        printf("Database is full. Cannot add more people.\n");
        return;
    }
    strcpy(db[numPeople].name, name);
    db[numPeople].age = age;
    strcpy(db[numPeople].address, address);
    numPeople++;
}

// Function to print the entire database
void printDatabase(Person *db, int numPeople) {
    for (int i = 0; i < numPeople; i++) {
        printf("Name: %s\nAge: %d\nAddress: %s\n", db[i].name, db[i].age, db[i].address);
    }
}

// Function to search for a person by name
int searchByName(Person *db, int numPeople, char name[]) {
    for (int i = 0; i < numPeople; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Person not found
}

int main() {
    Person db[MAX_SIZE];
    int numPeople = 0;

    // Add some people to the database
    addPerson(db, numPeople, "John Doe", 25, "123 Main St");
    addPerson(db, numPeople, "Jane Smith", 30, "456 Elm St");

    // Print the entire database
    printDatabase(db, numPeople);

    // Search for a person by name
    int index = searchByName(db, numPeople, "Jane Smith");
    if (index!= -1) {
        printf("Found person with name '%s'\n", db[index].name);
    } else {
        printf("Person not found.\n");
    }

    return 0;
}