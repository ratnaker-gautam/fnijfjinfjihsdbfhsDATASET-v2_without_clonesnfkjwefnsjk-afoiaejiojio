//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUM_ROWS 100
#define MAX_NUM_COLUMNS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_rows;
    int num_columns;
    int **data;
} database;

void create_database(database *db, char *name, int num_rows, int num_columns) {
    strncpy(db->name, name, MAX_NAME_LENGTH);
    db->num_rows = num_rows;
    db->num_columns = num_columns;
    db->data = (int **) malloc(num_rows * sizeof(int *));
    for (int i = 0; i < num_rows; i++) {
        db->data[i] = (int *) malloc(num_columns * sizeof(int));
    }
}

void destroy_database(database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        free(db->data[i]);
    }
    free(db->data);
}

void set_cell_value(database *db, int row, int column, int value) {
    db->data[row][column] = value;
}

int get_cell_value(database *db, int row, int column) {
    return db->data[row][column];
}

int main() {
    database db;
    create_database(&db, "test_db", 3, 3);
    set_cell_value(&db, 0, 0, 1);
    set_cell_value(&db, 0, 1, 2);
    set_cell_value(&db, 0, 2, 3);
    set_cell_value(&db, 1, 0, 4);
    set_cell_value(&db, 1, 1, 5);
    set_cell_value(&db, 1, 2, 6);
    set_cell_value(&db, 2, 0, 7);
    set_cell_value(&db, 2, 1, 8);
    set_cell_value(&db, 2, 2, 9);
    int sum = 0;
    for (int i = 0; i < db.num_rows; i++) {
        for (int j = 0; j < db.num_columns; j++) {
            sum += get_cell_value(&db, i, j);
        }
    }
    printf("Sum of all values in the database: %d\n", sum);
    destroy_database(&db);
    return 0;
}