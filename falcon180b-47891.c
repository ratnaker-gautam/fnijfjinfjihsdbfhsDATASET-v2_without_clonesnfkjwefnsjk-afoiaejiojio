//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int numRows;
    int numCols;
} Database;

void initDatabase(Database* db) {
    db->numRows = 0;
    db->numCols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j].name[0] = '\0';
            db->data[i][j].value[0] = '\0';
        }
    }
}

void addRecord(Database* db, const char* name, const char* value) {
    int numRows = db->numRows;
    int numCols = db->numCols;
    if (numRows == MAX_ROWS || numCols == MAX_COLS) {
        printf("Error: database is full.\n");
        return;
    }
    strcpy(db->data[numRows][numCols].name, name);
    strcpy(db->data[numRows][numCols].value, value);
    db->numRows++;
    db->numCols++;
}

void printDatabase(const Database* db) {
    for (int i = 0; i < db->numRows; i++) {
        for (int j = 0; j < db->numCols; j++) {
            printf("%s\t%s\n", db->data[i][j].name, db->data[i][j].value);
        }
    }
}

int main() {
    Database db;
    initDatabase(&db);
    addRecord(&db, "John", "25");
    addRecord(&db, "Jane", "30");
    addRecord(&db, "Bob", "20");
    printDatabase(&db);
    return 0;
}