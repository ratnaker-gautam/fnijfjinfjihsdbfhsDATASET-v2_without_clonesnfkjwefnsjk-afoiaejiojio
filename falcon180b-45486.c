//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_LEN 100

typedef struct {
    char name[MAX_DATA_LEN];
    int age;
} Data;

typedef struct {
    int num_rows;
    int num_cols;
    Data data[MAX_ROWS][MAX_COLS];
} Database;

Database* createDatabase() {
    Database* db = malloc(sizeof(Database));
    if (db == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for database.\n");
        exit(1);
    }
    db->num_rows = 0;
    db->num_cols = 0;
    return db;
}

void destroyDatabase(Database* db) {
    free(db);
}

void addRow(Database* db) {
    db->num_rows++;
}

void addCol(Database* db, const char* colName) {
    db->num_cols++;
}

void setData(Database* db, int row, int col, const char* data) {
    if (row >= db->num_rows || col >= db->num_cols) {
        fprintf(stderr, "Error: Index out of bounds.\n");
        exit(1);
    }
    strcpy(db->data[row][col].name, data);
}

void printData(Database* db) {
    printf("Name\tAge\n");
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("%s\t%d\n", db->data[i][j].name, db->data[i][j].age);
        }
    }
}

int main() {
    Database* db = createDatabase();
    addRow(db);
    addCol(db, "Name");
    addCol(db, "Age");
    setData(db, 0, 0, "John");
    setData(db, 0, 1, "25");
    printData(db);
    destroyDatabase(db);
    return 0;
}