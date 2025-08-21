//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

// Define the database
Record database[MAX_RECORDS];

// Define the number of records currently stored in the database
int numRecords = 0;

// Function to initialize the database
void initDatabase() {
    numRecords = 0;
}

// Function to add a record to the database
void addRecord(char* name, int age, float salary) {
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }

    strcpy(database[numRecords].name, name);
    database[numRecords].age = age;
    database[numRecords].salary = salary;

    numRecords++;
}

// Function to delete a record from the database
void deleteRecord(int index) {
    if (index < 0 || index >= numRecords) {
        printf("Error: Invalid record index.\n");
        return;
    }

    numRecords--;

    for (int i = index; i < numRecords; i++) {
        strcpy(database[i].name, database[i+1].name);
        database[i].age = database[i+1].age;
        database[i].salary = database[i+1].salary;
    }
}

// Function to search for a record in the database
int searchRecord(char* name) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print all records in the database
void printRecords() {
    printf("Name\tAge\tSalary\n");

    for (int i = 0; i < numRecords; i++) {
        printf("%s\t%d\t%.2f\n", database[i].name, database[i].age, database[i].salary);
    }
}

int main() {
    initDatabase();

    addRecord("John Doe", 25, 50000);
    addRecord("Jane Doe", 30, 60000);
    addRecord("Bob Smith", 40, 70000);

    printRecords();

    deleteRecord(1);

    printRecords();

    return 0;
}