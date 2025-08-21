//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_ROWS 1000
#define MAX_COLUMNS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    int numRows;
    int numColumns;
    Record data[MAX_ROWS][MAX_COLUMNS];
} Database;

void createDatabase(Database *db) {
    db->numRows = 0;
    db->numColumns = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLUMNS; j++) {
            db->data[i][j].name[0] = '\0';
            db->data[i][j].value[0] = '\0';
        }
    }
}

void addRecord(Database *db, char *name, char *value) {
    if (db->numRows >= MAX_ROWS || db->numColumns >= MAX_COLUMNS) {
        printf("Error: database is full.\n");
        return;
    }
    int row = db->numRows;
    int col = db->numColumns;
    strcpy(db->data[row][col].name, name);
    strcpy(db->data[row][col].value, value);
    db->numRows++;
    db->numColumns++;
}

void printRecord(Record *rec) {
    printf("Name: %s\nValue: %s\n", rec->name, rec->value);
}

void printDatabase(Database *db) {
    for (int i = 0; i < db->numRows; i++) {
        for (int j = 0; j < db->numColumns; j++) {
            printRecord(&db->data[i][j]);
        }
    }
}

int main() {
    Database db;
    createDatabase(&db);
    addRecord(&db, "John", "25");
    addRecord(&db, "Jane", "30");
    addRecord(&db, "Bob", "40");
    printDatabase(&db);
    return 0;
}