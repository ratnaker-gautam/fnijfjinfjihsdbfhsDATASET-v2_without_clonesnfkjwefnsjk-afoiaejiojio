//Falcon-180B DATASET v1.0 Category: Database querying ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLUMNS 3
#define MAX_FIELD_SIZE 50

typedef struct {
    char field1[MAX_FIELD_SIZE];
    char field2[MAX_FIELD_SIZE];
    char field3[MAX_FIELD_SIZE];
} Record;

typedef struct {
    Record records[MAX_ROWS];
    int numRows;
    int numColumns;
} Database;

void createDatabase(Database* db) {
    db->numRows = 0;
    db->numColumns = 3;
}

void addRecord(Database* db, char* field1, char* field2, char* field3) {
    Record* newRecord = &db->records[db->numRows];
    strcpy(newRecord->field1, field1);
    strcpy(newRecord->field2, field2);
    strcpy(newRecord->field3, field3);
    db->numRows++;
}

void printRecord(Record* record) {
    printf("| %s | %s | %s |\n", record->field1, record->field2, record->field3);
}

void printTableHeader(int numColumns) {
    for (int i = 0; i < numColumns; i++) {
        printf("+----+");
    }
    printf("\n");
}

void printTable(Database* db) {
    printTableHeader(db->numColumns);
    for (int i = 0; i < db->numRows; i++) {
        printRecord(&db->records[i]);
        printf("+----+\n");
    }
}

int main() {
    Database db;
    createDatabase(&db);

    addRecord(&db, "John", "Doe", "25");
    addRecord(&db, "Jane", "Doe", "30");
    addRecord(&db, "Bob", "Smith", "40");

    printf("Initial table:\n");
    printTable(&db);

    int numRows = db.numRows;
    int numColumns = db.numColumns;

    printf("\nNumber of rows: %d\n", numRows);
    printf("Number of columns: %d\n", numColumns);

    return 0;
}