//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 10

// Structure to represent a row in the database
typedef struct {
    char name[20];
    int age;
    char address[50];
    char email[50];
} Row;

// Structure to represent the database
typedef struct {
    Row rows[MAX_ROWS];
    int num_rows;
} Database;

Database create_database() {
    Database db;
    db.num_rows = 0;
    return db;
}

int add_row(Database* db, Row row) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Database is full\n");
        return 1;
    }
    db->rows[db->num_rows] = row;
    db->num_rows++;
    return 0;
}

int delete_row(Database* db, int index) {
    if (index >= db->num_rows || index < 0) {
        printf("Invalid row index\n");
        return 1;
    }
    for (int i = index; i < db->num_rows - 1; i++) {
        db->rows[i] = db->rows[i + 1];
    }
    db->num_rows--;
    return 0;
}

void print_database(Database db) {
    printf("Name\tAge\tAddress\tEmail\n");
    for (int i = 0; i < db.num_rows; i++) {
        printf("%s\t%d\t%s\t%s\n", db.rows[i].name, db.rows[i].age, db.rows[i].address, db.rows[i].email);
    }
}

int main() {
    Database db = create_database();
    Row row1 = {"John", 25, "123 Main St", "john@example.com"};
    Row row2 = {"Jane", 30, "456 Elm St", "jane@example.com"};

    add_row(&db, row1);
    add_row(&db, row2);

    print_database(db);

    delete_row(&db, 1);

    print_database(db);

    return 0;
}