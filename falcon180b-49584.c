//Falcon-180B DATASET v1.0 Category: Database querying ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ROWS 1000
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} Person;

typedef struct {
    int num_rows;
    int num_cols;
    Person data[MAX_ROWS][MAX_COLS];
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j].id = -1;
        }
    }
}

void add_person(Database *db, char *name, int id) {
    Person p;
    strcpy(p.name, name);
    p.id = id;
    db->data[db->num_rows][db->num_cols++] = p;
    db->num_rows++;
}

void print_database(Database db) {
    for (int i = 0; i < db.num_rows; i++) {
        for (int j = 0; j < db.num_cols; j++) {
            printf("%s %d\n", db.data[i][j].name, db.data[i][j].id);
        }
    }
}

void search_database(Database db, char *name) {
    for (int i = 0; i < db.num_rows; i++) {
        for (int j = 0; j < db.num_cols; j++) {
            if (strcmp(db.data[i][j].name, name) == 0) {
                printf("ID: %d\n", db.data[i][j].id);
            }
        }
    }
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John", 1);
    add_person(&db, "Jane", 2);
    add_person(&db, "Bob", 3);
    add_person(&db, "Alice", 4);

    print_database(db);

    search_database(db, "Jane");

    return 0;
}