//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_ROWS 1000

// Struct for a row in the database
typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Row;

// Struct for the database
typedef struct {
    int numRows;
    Row rows[MAX_ROWS];
} Database;

// Function to initialize an empty database
void initDatabase(Database* db) {
    db->numRows = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        strcpy(db->rows[i].name, "");
        strcpy(db->rows[i].value, "");
    }
}

// Function to add a row to the database
void addRow(Database* db, char* name, char* value) {
    if (db->numRows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->rows[db->numRows].name, name);
    strcpy(db->rows[db->numRows].value, value);
    db->numRows++;
}

// Function to search for a row by name and return its value
char* searchByName(Database* db, char* name) {
    for (int i = 0; i < db->numRows; i++) {
        if (strcmp(db->rows[i].name, name) == 0) {
            return db->rows[i].value;
        }
    }
    return NULL;
}

// Function to print the entire database
void printDatabase(Database* db) {
    for (int i = 0; i < db->numRows; i++) {
        printf("%s: %s\n", db->rows[i].name, db->rows[i].value);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    addRow(&db, "John", "25");
    addRow(&db, "Jane", "30");
    addRow(&db, "Bob", "40");

    char* value = searchByName(&db, "Jane");
    if (value!= NULL) {
        printf("Jane's age: %s\n", value);
    } else {
        printf("Jane not found.\n");
    }

    printDatabase(&db);

    return 0;
}