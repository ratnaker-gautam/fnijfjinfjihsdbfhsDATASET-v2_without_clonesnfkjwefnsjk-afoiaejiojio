//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Cell;

typedef struct {
    int num_rows;
    int num_cols;
    Cell cells[MAX_ROWS][MAX_COLS];
} Database;

Database* create_database() {
    Database* db = (Database*)malloc(sizeof(Database));
    if (db == NULL) {
        printf("Error: Out of memory.\n");
        exit(1);
    }
    db->num_rows = 0;
    db->num_cols = 0;
    return db;
}

void destroy_database(Database* db) {
    free(db);
}

void set_cell_value(Cell* cell, char* value) {
    strncpy(cell->value, value, MAX_VALUE_LEN);
}

void set_cell_name(Cell* cell, char* name) {
    strncpy(cell->name, name, MAX_NAME_LEN);
}

void add_column(Database* db, char* name) {
    db->num_cols++;
    for (int i = 0; i < db->num_rows; i++) {
        set_cell_name(&db->cells[i][db->num_cols-1], name);
    }
}

void add_row(Database* db) {
    db->num_rows++;
    for (int j = 0; j < db->num_cols; j++) {
        set_cell_value(&db->cells[db->num_rows-1][j], "");
    }
}

void print_database(Database* db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("%s\t", db->cells[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    Database* db = create_database();
    add_column(db, "Name");
    add_column(db, "Age");
    add_row(db);
    add_row(db);

    set_cell_value(&db->cells[0][0], "John");
    set_cell_value(&db->cells[0][1], "25");

    set_cell_value(&db->cells[1][0], "Jane");
    set_cell_value(&db->cells[1][1], "30");

    print_database(db);
    destroy_database(db);
    return 0;
}