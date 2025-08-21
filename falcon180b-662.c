//Falcon-180B DATASET v1.0 Category: Database querying ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

// Open the database file
FILE *openDatabase(char *filename) {
    FILE *database = fopen(filename, "rb+");

    if (database == NULL) {
        printf("Error: could not open database file.\n");
        exit(1);
    }

    return database;
}

// Close the database file
void closeDatabase(FILE *database) {
    fclose(database);
}

// Read a record from the database
Record readRecord(FILE *database, int recordNumber) {
    Record record;
    fseek(database, recordNumber * sizeof(Record), SEEK_SET);
    fread(&record, sizeof(Record), 1, database);

    return record;
}

// Write a record to the database
void writeRecord(FILE *database, int recordNumber, Record record) {
    fseek(database, recordNumber * sizeof(Record), SEEK_SET);
    fwrite(&record, sizeof(Record), 1, database);
}

// Query the database for records that match a certain criteria
int queryDatabase(FILE *database, char *criteria, Record *results, int maxResults) {
    int count = 0;
    Record record;

    // Read each record from the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        // Check if the record matches the criteria
        record = readRecord(database, i);
        if (strcmp(record.name, criteria) == 0) {
            // Store the matching record in the results array
            results[count] = record;
            count++;

            // Check if we have reached the maximum number of results
            if (count >= maxResults) {
                break;
            }
        }
    }

    return count;
}

int main() {
    // Open the database file
    FILE *database = openDatabase("database.dat");

    // Query the database for records that match a certain criteria
    char criteria[50] = "John";
    Record results[MAX_RECORDS];
    int numResults = queryDatabase(database, criteria, results, MAX_RECORDS);

    // Print the results
    printf("Query results:\n");
    for (int i = 0; i < numResults; i++) {
        printf("Name: %s\n", results[i].name);
        printf("Age: %d\n", results[i].age);
        printf("Salary: $%.2f\n\n", results[i].salary);
    }

    // Close the database file
    closeDatabase(database);

    return 0;
}