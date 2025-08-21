//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float grade;
} Record;

// Define the structure of a database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

// Function to initialize a database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database* db, char* name, int age, float grade) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->records[db->numRecords].name, name);
    db->records[db->numRecords].age = age;
    db->records[db->numRecords].grade = grade;
    db->numRecords++;
}

// Function to search for a record in the database
int searchRecord(Database* db, char* name) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print all records in the database
void printRecords(Database* db) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        printf("Name: %s\nAge: %d\nGrade: %.2f\n\n", db->records[i].name, db->records[i].age, db->records[i].grade);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    // Add some records
    addRecord(&db, "John Doe", 25, 90.5);
    addRecord(&db, "Jane Smith", 30, 85.3);

    // Print all records
    printRecords(&db);

    // Search for a record
    int index = searchRecord(&db, "John Doe");
    if (index!= -1) {
        printf("Found record for %s\n", db.records[index].name);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}