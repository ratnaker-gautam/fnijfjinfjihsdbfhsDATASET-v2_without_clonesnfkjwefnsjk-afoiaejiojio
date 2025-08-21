//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    char *data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j] = NULL;
        }
    }
}

void add_row(Database *db, char *row_data[], int num_cols) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return;
    }
    for (int j = 0; j < num_cols; j++) {
        db->data[db->num_rows][j] = row_data[j];
    }
    db->num_rows++;
    db->num_cols = num_cols;
}

void add_col(Database *db, char *col_data[]) {
    if (db->num_cols >= MAX_COLS) {
        printf("Error: Maximum number of columns reached.\n");
        return;
    }
    for (int i = 0; i < db->num_rows; i++) {
        db->data[i][db->num_cols] = col_data[i];
    }
    db->num_cols++;
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("%s ", db->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    init_database(&db);

    char *row1_data[] = {"John", "Doe", "25"};
    add_row(&db, row1_data, 3);

    char *row2_data[] = {"Jane", "Doe", "30"};
    add_row(&db, row2_data, 3);

    char *col_data[] = {"Smith", "Doe", "Johnson"};
    add_col(&db, col_data);

    print_database(&db);

    return 0;
}