//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 50

typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

int add_record(Database *db, Record record) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Max rows exceeded\n");
        return -1;
    }

    if (db->num_cols == 0) {
        db->num_cols = strlen(record.name);
    } else if (strlen(record.name)!= db->num_cols) {
        printf("Error: Columns must be of equal length\n");
        return -1;
    }

    strcpy(db->data[db->num_rows][0].name, record.name);
    db->data[db->num_rows][0].age = record.age;
    db->data[db->num_rows][0].salary = record.salary;

    db->num_rows++;

    return 0;
}

int search_record(Database *db, char *name) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->data[i][0].name, name) == 0) {
            printf("Name: %s\nAge: %d\nSalary: %.2f\n", db->data[i][0].name, db->data[i][0].age, db->data[i][0].salary);
            return 0;
        }
    }

    printf("Record not found\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    Record record1 = {"John Doe", 25, 50000};
    Record record2 = {"Jane Doe", 30, 60000};

    add_record(&db, record1);
    add_record(&db, record2);

    search_record(&db, "John Doe");
    search_record(&db, "Jane Doe");
    search_record(&db, "Bob Smith");

    return 0;
}