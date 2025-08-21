//Falcon-180B DATASET v1.0 Category: Database querying ; Style: relaxed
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

// Open the database file for reading
FILE *openDatabase(char *filename) {
    FILE *database = fopen(filename, "rb");
    if (database == NULL) {
        printf("Error: Could not open database file.\n");
        exit(1);
    }
    return database;
}

// Read a record from the database file
Record readRecord(FILE *database) {
    Record record;
    fread(&record, sizeof(Record), 1, database);
    return record;
}

// Close the database file
void closeDatabase(FILE *database) {
    fclose(database);
}

// Print the contents of a record
void printRecord(Record record) {
    printf("Name: %s\n", record.name);
    printf("Age: %d\n", record.age);
    printf("Salary: $%.2f\n\n", record.salary);
}

// Query the database for records that match certain criteria
void queryDatabase(FILE *database, char *name, int age, float salary) {
    Record record;
    while (fread(&record, sizeof(Record), 1, database) == 1) {
        if (strcmp(record.name, name) == 0 && record.age == age && record.salary == salary) {
            printRecord(record);
        }
    }
}

int main() {
    // Open the database file for reading
    FILE *database = openDatabase("database.bin");

    // Query the database for records that match certain criteria
    queryDatabase(database, "John Doe", 30, 50000);

    // Close the database file
    closeDatabase(database);

    return 0;
}