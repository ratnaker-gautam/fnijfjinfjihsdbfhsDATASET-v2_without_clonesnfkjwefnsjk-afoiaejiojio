//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

typedef struct {
    Person data[MAX_ROWS][MAX_COLS];
    int numRows;
    int numCols;
} Database;

void initDatabase(Database* db) {
    db->numRows = 0;
    db->numCols = 0;
}

int addPerson(Database* db, const char* name, int age) {
    if (db->numRows >= MAX_ROWS || db->numCols >= MAX_COLS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    int row = db->numRows;
    int col = db->numCols;

    strncpy(db->data[row][col].name, name, MAX_NAME_LEN);
    db->data[row][col].age = age;

    db->numRows++;
    db->numCols++;

    return 0;
}

int searchPerson(Database* db, const char* name) {
    for (int i = 0; i < db->numRows; i++) {
        for (int j = 0; j < db->numCols; j++) {
            if (strcmp(db->data[i][j].name, name) == 0) {
                printf("Found person: %s, age: %d\n", db->data[i][j].name, db->data[i][j].age);
                return 0;
            }
        }
    }

    printf("Person not found.\n");
    return -1;
}

int main() {
    Database db;
    initDatabase(&db);

    addPerson(&db, "John Doe", 30);
    addPerson(&db, "Jane Doe", 25);
    addPerson(&db, "Bob Smith", 40);

    searchPerson(&db, "John Doe");
    searchPerson(&db, "Alice");

    return 0;
}