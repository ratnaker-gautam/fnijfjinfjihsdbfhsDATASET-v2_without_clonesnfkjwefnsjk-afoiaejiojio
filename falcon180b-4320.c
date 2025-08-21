//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a database record
typedef struct {
    char name[50];
    int age;
    char address[100];
} Record;

// Define the structure of a database table
typedef struct {
    int numRecords;
    Record records[100];
} Table;

// Function to create a new database table
void createTable(Table *table) {
    table->numRecords = 0;
}

// Function to add a new record to the database table
void addRecord(Table *table, char *name, int age, char *address) {
    Record record;
    strcpy(record.name, name);
    record.age = age;
    strcpy(record.address, address);
    table->records[table->numRecords++] = record;
}

// Function to delete a record from the database table
void deleteRecord(Table *table, int index) {
    if (index >= 0 && index < table->numRecords) {
        table->numRecords--;
        for (int i = index; i < table->numRecords; i++) {
            table->records[i] = table->records[i+1];
        }
    }
}

// Function to search for a record in the database table
int searchRecord(Table *table, char *name) {
    for (int i = 0; i < table->numRecords; i++) {
        if (strcmp(table->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print all records in the database table
void printTable(Table *table) {
    for (int i = 0; i < table->numRecords; i++) {
        printf("Name: %s, Age: %d, Address: %s\n", table->records[i].name, table->records[i].age, table->records[i].address);
    }
}

int main() {
    // Create a new database table
    Table table;
    createTable(&table);

    // Add some records to the table
    addRecord(&table, "John Smith", 25, "123 Main St.");
    addRecord(&table, "Jane Doe", 30, "456 Elm St.");

    // Print the table to verify the records were added
    printTable(&table);

    // Delete a record from the table
    deleteRecord(&table, 0);

    // Print the table again to verify the record was deleted
    printTable(&table);

    // Search for a record in the table
    int index = searchRecord(&table, "Jane Doe");
    if (index!= -1) {
        printf("Found record at index %d\n", index);
    } else {
        printf("Record not found\n");
    }

    return 0;
}