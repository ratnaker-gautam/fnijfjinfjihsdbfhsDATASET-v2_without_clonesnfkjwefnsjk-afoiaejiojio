//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[MAX_NAME_LEN];
} Person;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_rows;
    int num_cols;
    Person data[MAX_ROWS][MAX_COLS];
} Database;

void init_database(Database *db) {
    memset(db, 0, sizeof(Database));
}

int add_person(Database *db, char *name, int age, char *address) {
    int i, j;
    for (i = 0; i < db->num_rows; i++) {
        for (j = 0; j < db->num_cols; j++) {
            if (strcmp(db->data[i][j].name, name) == 0) {
                printf("Person with name %s already exists.\n", name);
                return -1;
            }
        }
    }
    strcpy(db->data[db->num_rows][db->num_cols - 1].name, name);
    db->data[db->num_rows][db->num_cols - 1].age = age;
    strcpy(db->data[db->num_rows][db->num_cols - 1].address, address);
    db->num_rows++;
    db->num_cols++;
    return 0;
}

int search_person(Database *db, char *name) {
    int i, j;
    for (i = 0; i < db->num_rows; i++) {
        for (j = 0; j < db->num_cols; j++) {
            if (strcmp(db->data[i][j].name, name) == 0) {
                printf("Name: %s\nAge: %d\nAddress: %s\n", db->data[i][j].name, db->data[i][j].age, db->data[i][j].address);
                return 0;
            }
        }
    }
    printf("Person not found.\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John Doe", 25, "123 Main St.");
    add_person(&db, "Jane Smith", 30, "456 Elm St.");

    search_person(&db, "John Doe");
    search_person(&db, "Jane Smith");
    search_person(&db, "Bob Johnson");

    return 0;
}