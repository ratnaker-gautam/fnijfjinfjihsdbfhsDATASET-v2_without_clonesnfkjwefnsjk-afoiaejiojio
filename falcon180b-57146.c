//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int age;
    char address[MAX_SIZE];
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void create_table(Database* db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

void insert_row(Database* db) {
    db->num_rows++;
}

void insert_col(Database* db) {
    db->num_cols++;
}

void delete_row(Database* db, int row) {
    if (row < db->num_rows) {
        db->num_rows--;
    }
}

void delete_col(Database* db, int col) {
    if (col < db->num_cols) {
        db->num_cols--;
    }
}

void print_table(Database* db) {
    int i, j;
    for (i = 0; i < db->num_rows; i++) {
        for (j = 0; j < db->num_cols; j++) {
            printf("%s ", db->data[i][j].name);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    create_table(&db);
    insert_row(&db);
    insert_col(&db);
    print_table(&db);
    delete_row(&db, 0);
    delete_col(&db, 0);
    print_table(&db);
    return 0;
}