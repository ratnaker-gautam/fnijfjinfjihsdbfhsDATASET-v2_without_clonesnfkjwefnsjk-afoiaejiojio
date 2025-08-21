//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_DATA_LENGTH 500
#define MAX_NUM_ROWS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
} row;

typedef struct {
    row rows[MAX_NUM_ROWS];
    int num_rows;
} database;

void init_database(database *db) {
    db->num_rows = 0;
}

int add_row(database *db, char *key, char *data) {
    if (db->num_rows >= MAX_NUM_ROWS) {
        printf("Error: database is full.\n");
        return -1;
    }

    strncpy(db->rows[db->num_rows].key, key, MAX_KEY_LENGTH);
    strncpy(db->rows[db->num_rows].data, data, MAX_DATA_LENGTH);
    db->num_rows++;

    return 0;
}

int search_row(database *db, char *key) {
    int i;

    for (i = 0; i < db->num_rows; i++) {
        if (strcmp(db->rows[i].key, key) == 0) {
            printf("Key: %s\nData: %s\n", db->rows[i].key, db->rows[i].data);
            return 0;
        }
    }

    printf("Key not found.\n");
    return -1;
}

int main() {
    database db;
    init_database(&db);

    add_row(&db, "John", "Doe");
    add_row(&db, "Jane", "Doe");
    add_row(&db, "Bob", "Smith");

    search_row(&db, "John");
    search_row(&db, "Jane");
    search_row(&db, "Bob");

    return 0;
}