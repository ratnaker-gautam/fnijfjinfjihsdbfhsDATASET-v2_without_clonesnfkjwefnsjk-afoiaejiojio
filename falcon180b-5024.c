//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    int num_rows;
    int num_cols;
    char *data[MAX_ROWS][MAX_COLS];
} Database;

Database *db_create() {
    Database *db = (Database *) malloc(sizeof(Database));
    if (db == NULL) {
        printf("Error: Failed to allocate memory for database.\n");
        exit(1);
    }
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j] = NULL;
        }
    }
    return db;
}

void db_destroy(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            if (db->data[i][j]!= NULL) {
                free(db->data[i][j]);
            }
        }
    }
    free(db);
}

int db_add_row(Database *db) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return -1;
    }
    db->num_rows++;
    return 0;
}

int db_add_col(Database *db) {
    if (db->num_cols >= MAX_COLS) {
        printf("Error: Maximum number of columns reached.\n");
        return -1;
    }
    db->num_cols++;
    return 0;
}

int db_set_data(Database *db, int row, int col, char *data) {
    if (row >= db->num_rows || col >= db->num_cols) {
        printf("Error: Invalid row or column.\n");
        return -1;
    }
    if (db->data[row][col]!= NULL) {
        free(db->data[row][col]);
    }
    db->data[row][col] = strdup(data);
    return 0;
}

char *db_get_data(Database *db, int row, int col) {
    if (row >= db->num_rows || col >= db->num_cols) {
        printf("Error: Invalid row or column.\n");
        return NULL;
    }
    return db->data[row][col];
}

int main() {
    Database *db = db_create();
    db_add_row(db);
    db_add_col(db);
    db_set_data(db, 0, 0, "Name");
    db_set_data(db, 0, 1, "Age");
    db_set_data(db, 1, 0, "John");
    db_set_data(db, 1, 1, "25");
    char *name = db_get_data(db, 1, 0);
    char *age = db_get_data(db, 1, 1);
    printf("Name: %s, Age: %s\n", name, age);
    db_destroy(db);
    return 0;
}