//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[MAX_NAME_LEN];
} Person;

typedef struct {
    Person data[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;
} Database;

void createDatabase(Database* db) {
    db->rows = 0;
    db->cols = 0;
}

int addRow(Database* db) {
    if (db->rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return -1;
    }
    db->rows++;
    return 0;
}

int addCol(Database* db) {
    if (db->cols >= MAX_COLS) {
        printf("Error: Maximum number of columns reached.\n");
        return -1;
    }
    db->cols++;
    return 0;
}

int addData(Database* db, int row, int col, const char* name, int age, const char* address) {
    if (row >= db->rows || col >= db->cols) {
        printf("Error: Invalid row or column.\n");
        return -1;
    }
    strcpy(db->data[row][col].name, name);
    db->data[row][col].age = age;
    strcpy(db->data[row][col].address, address);
    return 0;
}

int displayData(Database* db) {
    for (int i = 0; i < db->rows; i++) {
        for (int j = 0; j < db->cols; j++) {
            printf("Name: %s\n", db->data[i][j].name);
            printf("Age: %d\n", db->data[i][j].age);
            printf("Address: %s\n", db->data[i][j].address);
            printf("\n");
        }
    }
    return 0;
}

int main() {
    Database db;
    createDatabase(&db);
    addRow(&db);
    addCol(&db);
    addData(&db, 0, 0, "John Doe", 25, "123 Main St.");
    addData(&db, 0, 1, "Jane Smith", 30, "456 Elm St.");
    displayData(&db);
    return 0;
}