//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 1000

// Define the structure of the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Database;

// Function to add an entry to the database
void addEntry(Database* database, int index, char* name, int age, float salary) {
    strcpy(database[index].name, name);
    database[index].age = age;
    database[index].salary = salary;
}

// Function to search for an entry in the database
int searchEntry(Database* database, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the database
void printDatabase(Database* database, int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %s\nAge: %d\nSalary: %.2f\n", database[i].name, database[i].age, database[i].salary);
    }
}

int main() {
    Database database[MAX_DATABASE_SIZE];
    int size = 0;

    // Add entries to the database
    addEntry(database, size, "John Doe", 25, 50000);
    addEntry(database, size, "Jane Smith", 30, 60000);
    addEntry(database, size, "Bob Johnson", 40, 70000);
    size += 3;

    // Search for an entry in the database
    int index = searchEntry(database, size, "Jane Smith");
    if (index!= -1) {
        printf("Found entry for %s at index %d\n", "Jane Smith", index);
    } else {
        printf("Entry not found\n");
    }

    // Print the database
    printDatabase(database, size);

    return 0;
}