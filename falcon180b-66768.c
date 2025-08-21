//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_LEN 100
#define MAX_DB_NAME_LEN 50

typedef struct {
    char name[MAX_DB_NAME_LEN];
    int num_rows;
    int num_cols;
    char data[MAX_ROWS][MAX_COLS][MAX_DATA_LEN];
} Database;

void create_database(Database *db, char *name, int num_rows, int num_cols) {
    strcpy(db->name, name);
    db->num_rows = num_rows;
    db->num_cols = num_cols;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            db->data[i][j][0] = '\0';
        }
    }
}

void add_data(Database *db, int row, int col, char *data) {
    strncat(db->data[row][col], data, MAX_DATA_LEN - strlen(db->data[row][col]));
}

void display_data(Database *db) {
    printf("Database name: %s\n", db->name);
    printf("Number of rows: %d\n", db->num_rows);
    printf("Number of columns: %d\n", db->num_cols);
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("%s\t", db->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    char name[MAX_DB_NAME_LEN] = "example_db";
    int num_rows = 5;
    int num_cols = 3;
    create_database(&db, name, num_rows, num_cols);
    add_data(&db, 0, 0, "John");
    add_data(&db, 0, 1, "Doe");
    add_data(&db, 0, 2, "25");
    add_data(&db, 1, 0, "Jane");
    add_data(&db, 1, 1, "Smith");
    add_data(&db, 1, 2, "30");
    add_data(&db, 2, 0, "Bob");
    add_data(&db, 2, 1, "Johnson");
    add_data(&db, 2, 2, "35");
    display_data(&db);
    return 0;
}