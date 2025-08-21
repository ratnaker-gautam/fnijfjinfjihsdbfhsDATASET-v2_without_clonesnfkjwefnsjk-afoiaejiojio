//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: interoperable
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

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

// Function to initialize the database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database* db, char* name, int age, float salary) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Database is full. Cannot add more records.\n");
        return;
    }

    strcpy(db->records[db->numRecords].name, name);
    db->records[db->numRecords].age = age;
    db->records[db->numRecords].salary = salary;

    db->numRecords++;
}

// Function to search for a record in the database by name
int searchRecordByName(Database* db, char* name) {
    for (int i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to display all records in the database
void displayRecords(Database* db) {
    printf("Name\tAge\tSalary\n");

    for (int i = 0; i < db->numRecords; i++) {
        printf("%s\t%d\t%.2f\n", db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

// Main function
int main() {
    Database db;
    initDatabase(&db);

    addRecord(&db, "John Doe", 25, 50000.00);
    addRecord(&db, "Jane Smith", 30, 60000.00);

    displayRecords(&db);

    int index = searchRecordByName(&db, "John Doe");
    if (index!= -1) {
        printf("Record found at index %d:\n", index);
        printf("Name: %s\n", db.records[index].name);
        printf("Age: %d\n", db.records[index].age);
        printf("Salary: $.2f\n", db.records[index].salary);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}