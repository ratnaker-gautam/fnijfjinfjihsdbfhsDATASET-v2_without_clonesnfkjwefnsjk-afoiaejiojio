//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    int num_rows;
    int num_cols;
    Record data[MAX_ROWS][MAX_COLS];
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j].name[0] = '\0';
            db->data[i][j].value[0] = '\0';
        }
    }
}

int add_record(Database *db, char *name, char *value) {
    if (db->num_rows >= MAX_ROWS || db->num_cols >= MAX_COLS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    int row = db->num_rows;
    int col = db->num_cols;

    strncpy(db->data[row][col].name, name, MAX_NAME_LEN - 1);
    strncpy(db->data[row][col].value, value, MAX_VALUE_LEN - 1);

    db->num_rows++;
    db->num_cols++;

    return 0;
}

int search_record(Database *db, char *name) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            if (strcmp(db->data[i][j].name, name) == 0) {
                printf("Record found:\n");
                printf("Name: %s\n", db->data[i][j].name);
                printf("Value: %s\n", db->data[i][j].value);
                return 0;
            }
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "John", "I love you, Mary!");
    add_record(&db, "Mary", "I love you too, John!");

    search_record(&db, "John");
    search_record(&db, "Mary");

    return 0;
}