//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA 50

typedef struct {
    char name[MAX_DATA];
    int age;
    float salary;
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int numRows;
    int numCols;
} Database;

void createTable(Database* db, char* tableName) {
    printf("Creating table %s...\n", tableName);
    db->numRows = 0;
    db->numCols = 0;
}

void insertData(Database* db, char* tableName, Record* record) {
    printf("Inserting data into table %s...\n", tableName);
    int row = db->numRows;
    int col = db->numCols;
    db->data[row][col] = *record;
    db->numRows++;
    db->numCols++;
}

void queryData(Database* db, char* tableName, char* query) {
    printf("Querying data from table %s...\n", tableName);
    int row = 0;
    int col = 0;
    int numResults = 0;
    while (row < db->numRows && col < db->numCols) {
        if (strcmp(db->data[row][col].name, query) == 0) {
            printf("Found record:\n");
            printf("Name: %s\n", db->data[row][col].name);
            printf("Age: %d\n", db->data[row][col].age);
            printf("Salary: $%.2f\n", db->data[row][col].salary);
            numResults++;
        }
        row++;
        if (row == db->numRows) {
            row = 0;
            col++;
        }
    }
    if (numResults == 0) {
        printf("No results found.\n");
    }
}

int main() {
    Database db;
    createTable(&db, "employees");
    Record employee1 = {"John Doe", 30, 50000};
    insertData(&db, "employees", &employee1);
    Record employee2 = {"Jane Smith", 25, 45000};
    insertData(&db, "employees", &employee2);
    queryData(&db, "employees", "John Doe");
    queryData(&db, "employees", "Jane Smith");
    return 0;
}