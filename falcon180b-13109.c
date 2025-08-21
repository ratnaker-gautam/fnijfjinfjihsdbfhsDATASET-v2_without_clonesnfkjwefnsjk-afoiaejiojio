//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char *name;
    int age;
} Record;

typedef struct {
    Record data[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        db->data[i].name = NULL;
        db->data[i].age = 0;
    }
}

void add_record(Database *db, char *name, int age) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }

    db->data[db->num_rows].name = strdup(name);
    db->data[db->num_rows].age = age;
    db->num_rows++;
}

void print_database(Database *db) {
    printf("Name\tAge\n");
    for (int i = 0; i < db->num_rows; i++) {
        printf("%s\t%d\n", db->data[i].name, db->data[i].age);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "Alice", 25);
    add_record(&db, "Bob", 30);
    add_record(&db, "Charlie", 35);

    print_database(&db);

    return 0;
}