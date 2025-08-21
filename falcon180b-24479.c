//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA 100

// Struct to represent a cell in the database
typedef struct {
    char *data;
} Cell;

// Struct to represent a row in the database
typedef struct {
    Cell cells[MAX_COLS];
} Row;

// Struct to represent the database
typedef struct {
    Row rows[MAX_ROWS];
} Database;

// Function to initialize the database
void init_database(Database *db) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            db->rows[i].cells[j].data = NULL;
        }
    }
}

// Function to add data to the database
void add_data(Database *db, int row, int col, char *data) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        db->rows[row].cells[col].data = data;
    } else {
        printf("Error: Invalid row or column\n");
    }
}

// Function to retrieve data from the database
char *get_data(Database *db, int row, int col) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        return db->rows[row].cells[col].data;
    } else {
        printf("Error: Invalid row or column\n");
        return NULL;
    }
}

// Function to display the database
void display_database(Database *db) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%s ", get_data(db, i, j));
        }
        printf("\n");
    }
}

int main() {
    Database db;
    init_database(&db);
    add_data(&db, 0, 0, "Name");
    add_data(&db, 0, 1, "Age");
    add_data(&db, 1, 0, "John");
    add_data(&db, 1, 1, "25");
    display_database(&db);
    return 0;
}