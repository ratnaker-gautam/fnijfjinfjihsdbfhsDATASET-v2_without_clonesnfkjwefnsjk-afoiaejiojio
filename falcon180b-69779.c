//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

// Define a struct for each entry in the database
typedef struct {
    char name[50];
    int age;
    char city[50];
} Entry;

// Define the database as an array of structs
Entry database[MAX_ENTRIES];

// Define the number of entries in the database
int numEntries = 0;

// Function to add a new entry to the database
void addEntry(char* name, int age, char* city) {
    strcpy(database[numEntries].name, name);
    database[numEntries].age = age;
    strcpy(database[numEntries].city, city);
    numEntries++;
}

// Function to print all entries in the database
void printEntries() {
    for (int i = 0; i < numEntries; i++) {
        printf("Name: %s\nAge: %d\nCity: %s\n", database[i].name, database[i].age, database[i].city);
    }
}

// Function to search for an entry by name
int searchByName(char* name) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for an entry by city
int searchByCity(char* city) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(database[i].city, city) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for an entry by age
int searchByAge(int age) {
    for (int i = 0; i < numEntries; i++) {
        if (database[i].age == age) {
            return i;
        }
    }
    return -1;
}

int main() {
    addEntry("John Smith", 25, "New York");
    addEntry("Jane Doe", 30, "Los Angeles");
    addEntry("Bob Johnson", 45, "Chicago");

    printEntries();

    int index = searchByName("Jane Doe");
    if (index!= -1) {
        printf("Found entry by name: %s\n", database[index].name);
    }

    index = searchByCity("Chicago");
    if (index!= -1) {
        printf("Found entry by city: %s\n", database[index].city);
    }

    index = searchByAge(30);
    if (index!= -1) {
        printf("Found entry by age: %d\n", database[index].age);
    }

    return 0;
}