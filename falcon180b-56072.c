//Falcon-180B DATASET v1.0 Category: Database querying ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of each record in the database
typedef struct {
    char name[50];
    int age;
    char gender[10];
    float salary;
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

// Function to initialize the database
void initDatabase(Database *db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database *db, char *name, int age, char *gender, float salary) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->records[db->numRecords].name, name);
    db->records[db->numRecords].age = age;
    strcpy(db->records[db->numRecords].gender, gender);
    db->records[db->numRecords].salary = salary;
    db->numRecords++;
}

// Function to query the database based on a given condition
void queryDatabase(Database *db, char *condition) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].name, condition) == 0) {
            printf("Name: %s\nAge: %d\nGender: %s\nSalary: $%.2f\n\n", db->records[i].name, db->records[i].age, db->records[i].gender, db->records[i].salary);
        }
    }
}

int main() {
    Database db;
    initDatabase(&db);

    // Add some records to the database
    addRecord(&db, "John Doe", 25, "Male", 50000.00);
    addRecord(&db, "Jane Doe", 30, "Female", 60000.00);
    addRecord(&db, "Bob Smith", 40, "Male", 70000.00);

    // Query the database for records with name "John Doe"
    printf("Querying database for records with name 'John Doe':\n");
    queryDatabase(&db, "John Doe");

    // Query the database for records with age 30
    printf("\nQuerying database for records with age 30:\n");
    queryDatabase(&db, "30");

    return 0;
}