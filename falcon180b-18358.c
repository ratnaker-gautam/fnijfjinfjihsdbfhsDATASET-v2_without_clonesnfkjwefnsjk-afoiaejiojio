//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 100

// Structure for a database record
typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

// Function to add a record to the database
void addRecord(Record* database, int index, char* name, int age, float salary) {
    strcpy(database[index].name, name);
    database[index].age = age;
    database[index].salary = salary;
}

// Function to print all records in the database
void printRecords(Record* database, int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %s\nAge: %d\nSalary: %.2f\n\n", database[i].name, database[i].age, database[i].salary);
    }
}

// Function to search for a record by name
int searchRecord(Record* database, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Record database[MAX_DATABASE_SIZE];
    int size = 0;

    // Add some records to the database
    addRecord(database, size, "John Doe", 30, 50000);
    addRecord(database, size, "Jane Smith", 28, 60000);
    addRecord(database, size, "Bob Johnson", 25, 40000);

    // Print all records in the database
    printRecords(database, size);

    // Search for a record by name
    int index = searchRecord(database, size, "Jane Smith");
    if (index!= -1) {
        printf("Found record for %s\n", database[index].name);
    } else {
        printf("Record not found\n");
    }

    return 0;
}