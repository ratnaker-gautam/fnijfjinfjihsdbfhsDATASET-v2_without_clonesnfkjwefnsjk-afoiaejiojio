//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 1000
#define MAX_COLUMN_SIZE 100
#define MAX_ROW_SIZE 1000

typedef struct {
    char name[MAX_COLUMN_SIZE];
    int type;
    int size;
} column_t;

typedef struct {
    char name[MAX_ROW_SIZE];
    int num_cols;
    column_t columns[MAX_COLUMN_SIZE];
} row_t;

typedef struct {
    int num_rows;
    row_t rows[MAX_ROW_SIZE];
} database_t;

void create_database(database_t* db) {
    db->num_rows = 0;
}

void create_row(row_t* row, char* name, int num_cols, column_t columns[]) {
    strcpy(row->name, name);
    row->num_cols = num_cols;
    memcpy(row->columns, columns, sizeof(column_t) * num_cols);
}

void create_column(column_t* column, char* name, int type, int size) {
    strcpy(column->name, name);
    column->type = type;
    column->size = size;
}

void add_row(database_t* db, row_t* row) {
    if (db->num_rows >= MAX_DATABASE_SIZE) {
        printf("Error: database is full.\n");
        return;
    }
    db->rows[db->num_rows++] = *row;
}

void print_database(database_t* db) {
    for (int i = 0; i < db->num_rows; i++) {
        printf("Row %d:\n", i);
        for (int j = 0; j < db->rows[i].num_cols; j++) {
            printf("\tColumn %d: %s (%d)\n", j, db->rows[i].columns[j].name, db->rows[i].columns[j].size);
        }
    }
}

int main() {
    database_t db;
    create_database(&db);

    row_t row1;
    create_row(&row1, "row1", 2, (column_t[]){{"col1", 1, 10}, {"col2", 2, 20}});
    add_row(&db, &row1);

    row_t row2;
    create_row(&row2, "row2", 3, (column_t[]){{"col1", 1, 10}, {"col2", 2, 20}, {"col3", 3, 30}});
    add_row(&db, &row2);

    print_database(&db);

    return 0;
}