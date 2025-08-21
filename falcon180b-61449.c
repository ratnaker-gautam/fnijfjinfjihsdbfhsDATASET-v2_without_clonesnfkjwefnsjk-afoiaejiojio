//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of each record in the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

// Initialize the database with empty records
void initDatabase(Record db[]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        strcpy(db[i].name, "");
        db[i].age = 0;
        db[i].salary = 0.0;
    }
}

// Function to add a new record to the database
void addRecord(Record db[], char name[], int age, float salary) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(db[i].name, "") == 0) {
            strcpy(db[i].name, name);
            db[i].age = age;
            db[i].salary = salary;
            return;
        }
    }
    printf("Database is full. Cannot add new record.\n");
}

// Function to search for a record in the database by name
int searchRecord(Record db[], char name[]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all records in the database
void displayRecords(Record db[]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(db[i].name, "")!= 0) {
            printf("Name: %s\nAge: %d\nSalary: %.2f\n", db[i].name, db[i].age, db[i].salary);
        }
    }
}

// Main function to simulate the database operations
int main() {
    Record db[MAX_RECORDS];
    initDatabase(db);

    addRecord(db, "John Doe", 30, 50000.00);
    addRecord(db, "Jane Smith", 28, 60000.00);

    displayRecords(db);

    int index = searchRecord(db, "John Doe");
    if (index!= -1) {
        printf("Found record at index %d\n", index);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}