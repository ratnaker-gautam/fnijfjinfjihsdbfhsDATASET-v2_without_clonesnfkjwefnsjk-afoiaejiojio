//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 30
#define MAX_COLUMN_LENGTH 100
#define MAX_ROW_COUNT 100

// Structure to store a single row of data
typedef struct {
    char name[MAX_NAME_LENGTH];
    char column1[MAX_COLUMN_LENGTH];
    char column2[MAX_COLUMN_LENGTH];
} Row;

// Structure to store a single column of data
typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_COLUMN_LENGTH];
} Column;

// Structure to store a single table
typedef struct {
    char name[MAX_NAME_LENGTH];
    int rowCount;
    Row rows[MAX_ROW_COUNT];
    Column columns[MAX_COLUMN_LENGTH];
} Table;

// Function to create a new table
Table* createTable(const char* name, int rowCount) {
    Table* newTable = (Table*)malloc(sizeof(Table));
    if (newTable == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    strcpy(newTable->name, name);
    newTable->rowCount = rowCount;
    for (int i = 0; i < rowCount; i++) {
        strcpy(newTable->rows[i].name, "Row ");
        sprintf(newTable->rows[i].column1, "%d", i + 1);
        sprintf(newTable->rows[i].column2, "%d", i + 1);
    }
    for (int i = 0; i < MAX_COLUMN_LENGTH; i++) {
        strcpy(newTable->columns[i].name, "Column ");
        sprintf(newTable->columns[i].value, "%d", i + 1);
    }

    return newTable;
}

// Function to add a new row to a table
void addRow(Table* table, const char* name) {
    Row* newRow = (Row*)malloc(sizeof(Row));
    if (newRow == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    strcpy(newRow->name, name);
    for (int i = 0; i < table->rowCount; i++) {
        strcpy(newRow->column1, "Row ");
        strcpy(newRow->column2, "Row ");
    }

    table->rows[table->rowCount] = *newRow;
    table->rowCount++;
}

// Function to print a table
void printTable(const Table* table) {
    printf("%s\n", table->name);
    printf("Number of rows: %d\n", table->rowCount);
    for (int i = 0; i < table->rowCount; i++) {
        printf("Row %d:\n", i + 1);
        printf("Name: %s\n", table->rows[i].name);
        printf("Column 1: %s\n", table->rows[i].column1);
        printf("Column 2: %s\n", table->rows[i].column2);
        printf("\n");
    }
    for (int i = 0; i < MAX_COLUMN_LENGTH; i++) {
        printf("Column %d: %s\n", i + 1, table->columns[i].value);
    }
}

// Main function
int main() {
    Table* table = createTable("Customers", 5);
    addRow(table, "John Doe");
    addRow(table, "Jane Smith");
    addRow(table, "Bob Johnson");
    addRow(table, "Alice Davis");
    addRow(table, "Charlie Brown");

    printTable(table);

    free(table);

    return 0;
}