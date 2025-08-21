//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_NUM_ROWS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} row_t;

typedef struct {
    row_t rows[MAX_NUM_ROWS];
    int num_rows;
} database_t;

void init_database(database_t *db) {
    db->num_rows = 0;
}

void add_row(database_t *db, char *key, char *value) {
    if (db->num_rows >= MAX_NUM_ROWS) {
        printf("Error: Cannot add more rows to the database.\n");
        return;
    }
    row_t row;
    strcpy(row.key, key);
    strcpy(row.value, value);
    db->rows[db->num_rows++] = row;
}

void search_row(database_t *db, char *key) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->rows[i].key, key) == 0) {
            printf("Found row with key '%s'\n", key);
            printf("Value: %s\n", db->rows[i].value);
            return;
        }
    }
    printf("Row not found.\n");
}

void delete_row(database_t *db, char *key) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->rows[i].key, key) == 0) {
            db->num_rows--;
            for (int j = i; j < db->num_rows; j++) {
                db->rows[j] = db->rows[j + 1];
            }
            printf("Row with key '%s' deleted.\n", key);
            return;
        }
    }
    printf("Row not found.\n");
}

int main() {
    database_t db;
    init_database(&db);
    add_row(&db, "name", "John");
    add_row(&db, "age", "30");
    add_row(&db, "city", "New York");
    search_row(&db, "name");
    delete_row(&db, "age");
    return 0;
}