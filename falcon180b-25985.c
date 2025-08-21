//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for a record
typedef struct Record {
    int id;
    char name[50];
    int age;
} Record;

// Struct for a table
typedef struct Table {
    int numRecords;
    Record records[100];
} Table;

// Function to initialize a table
void initTable(Table* table) {
    table->numRecords = 0;
}

// Function to add a record to a table
void addRecord(Table* table, Record record) {
    table->records[table->numRecords++] = record;
}

// Function to search for a record by ID
Record* searchById(Table* table, int id) {
    for (int i = 0; i < table->numRecords; i++) {
        if (table->records[i].id == id) {
            return &table->records[i];
        }
    }
    return NULL;
}

// Function to print a record
void printRecord(Record* record) {
    printf("ID: %d, Name: %s, Age: %d\n", record->id, record->name, record->age);
}

// Main function
int main() {
    // Initialize a table
    Table table;
    initTable(&table);

    // Add some records
    Record record1 = {1, "John Doe", 30};
    Record record2 = {2, "Jane Doe", 28};
    addRecord(&table, record1);
    addRecord(&table, record2);

    // Search for a record by ID
    Record* foundRecord = searchById(&table, 1);
    if (foundRecord!= NULL) {
        printRecord(foundRecord);
    } else {
        printf("Record not found.\n");
    }

    // Print all records
    for (int i = 0; i < table.numRecords; i++) {
        printRecord(&table.records[i]);
    }

    return 0;
}