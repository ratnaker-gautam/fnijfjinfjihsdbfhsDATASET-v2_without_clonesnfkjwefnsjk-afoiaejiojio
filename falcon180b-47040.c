//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} Record;

// Define the structure of a table in the database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Table;

// Function to initialize a table
void initTable(Table* table) {
    table->numRecords = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(table->records[i].name, "");
        table->records[i].age = 0;
        strcpy(table->records[i].address, "");
    }
}

// Function to add a record to the table
void addRecord(Table* table, char* name, int age, char* address) {
    if (table->numRecords >= MAX_RECORDS) {
        printf("Error: Table is full.\n");
        return;
    }
    strcpy(table->records[table->numRecords].name, name);
    table->records[table->numRecords].age = age;
    strcpy(table->records[table->numRecords].address, address);
    table->numRecords++;
}

// Function to search for a record in the table
int searchRecord(Table* table, char* name) {
    for (int i = 0; i < table->numRecords; i++) {
        if (strcmp(table->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print a record from the table
void printRecord(Record* record) {
    printf("Name: %s\n", record->name);
    printf("Age: %d\n", record->age);
    printf("Address: %s\n", record->address);
}

// Function to print all records in the table
void printTable(Table* table) {
    for (int i = 0; i < table->numRecords; i++) {
        printRecord(&table->records[i]);
    }
}

// Function to delete a record from the table
void deleteRecord(Table* table, char* name) {
    int index = searchRecord(table, name);
    if (index == -1) {
        printf("Error: Record not found.\n");
        return;
    }
    for (int i = index; i < table->numRecords - 1; i++) {
        strcpy(table->records[i].name, table->records[i+1].name);
        table->records[i].age = table->records[i+1].age;
        strcpy(table->records[i].address, table->records[i+1].address);
    }
    table->numRecords--;
}

int main() {
    Table myTable;
    initTable(&myTable);

    addRecord(&myTable, "John Doe", 25, "123 Main St.");
    addRecord(&myTable, "Jane Smith", 30, "456 Maple Ave.");

    printTable(&myTable);

    deleteRecord(&myTable, "John Doe");

    printTable(&myTable);

    return 0;
}