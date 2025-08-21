//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_ENTRIES 1000
#define MAX_COLUMNS 10
#define MAX_COLUMN_NAME_LENGTH 50
#define MAX_ROW_LENGTH 1000

typedef struct {
    char name[MAX_COLUMN_NAME_LENGTH];
    int type;
} column_t;

typedef struct {
    int num_columns;
    column_t columns[MAX_COLUMNS];
    int num_rows;
    char rows[MAX_DATABASE_ENTRIES][MAX_ROW_LENGTH];
} database_t;

void create_database(database_t *db) {
    db->num_columns = 0;
    db->num_rows = 0;
}

void add_column(column_t *col, int type) {
    strcpy(col->name, "");
    col->type = type;
}

void set_column_name(column_t *col, char *name) {
    strncpy(col->name, name, MAX_COLUMN_NAME_LENGTH);
}

void add_row(database_t *db, char *row) {
    int i;
    for(i=0; i<db->num_columns; i++) {
        if(db->columns[i].type == 1) { // integer type
            int val = atoi(row);
            sprintf(db->rows[db->num_rows], "%d", val);
        } else if(db->columns[i].type == 2) { // string type
            strcpy(db->rows[db->num_rows], row);
        }
        db->num_rows++;
    }
}

void print_database(database_t *db) {
    int i, j;
    for(i=0; i<db->num_columns; i++) {
        printf("%s\t", db->columns[i].name);
    }
    printf("\n");
    for(i=0; i<db->num_rows; i++) {
        for(j=0; j<db->num_columns; j++) {
            printf("%s\t", db->rows[i]);
        }
        printf("\n");
    }
}

int main() {
    database_t db;
    create_database(&db);

    add_column(&db.columns[0], 1); // add an integer column
    set_column_name(&db.columns[0], "ID");

    add_column(&db.columns[1], 2); // add a string column
    set_column_name(&db.columns[1], "Name");

    add_row(&db, "1");
    add_row(&db, "John");

    print_database(&db);

    return 0;
}