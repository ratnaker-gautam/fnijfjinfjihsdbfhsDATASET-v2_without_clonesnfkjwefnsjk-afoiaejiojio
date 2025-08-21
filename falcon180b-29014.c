//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of records allowed in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    char name[50];
    int age;
} Record;

// Define the database
Record database[MAX_RECORDS];
int numRecords = 0;

// Function to add a record to the database
void addRecord(char* name, int age) {
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(database[numRecords].name, name);
    database[numRecords].age = age;
    numRecords++;
}

// Function to display all records in the database
void displayRecords() {
    printf("Name\tAge\n");
    for (int i = 0; i < numRecords; i++) {
        printf("%s\t%d\n", database[i].name, database[i].age);
    }
}

// Function to search for a record by name
bool searchRecord(char* name) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            return true;
        }
    }
    printf("Record not found.\n");
    return false;
}

// Function to delete a record by name
void deleteRecord(char* name) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            for (int j = i; j < numRecords - 1; j++) {
                strcpy(database[j].name, database[j + 1].name);
                database[j].age = database[j + 1].age;
            }
            numRecords--;
            printf("Record deleted.\n");
            return;
        }
    }
    printf("Record not found.\n");
}

// Main function
int main() {
    addRecord("John", 25);
    addRecord("Jane", 30);
    addRecord("Mike", 20);
    displayRecords();
    searchRecord("John");
    deleteRecord("Mike");
    displayRecords();
    return 0;
}